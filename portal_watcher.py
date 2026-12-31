import argparse
import hashlib
import json
import time
from datetime import datetime, timedelta
from pathlib import Path
from urllib.parse import urlencode

CMS_LOGIN_URL = "https://cms.bahria.edu.pk/Logins/Student/Login.aspx"
LMS_HOST = "lms.bahria.edu.pk"
LMS_ASSIGNMENTS_URL = "https://lms.bahria.edu.pk/Student/Assignments.php"
STATE_FILE = Path("portal_assignments.json")
DEFAULT_INTERVAL = 30


def parse_deadline(value):
    value = " ".join(value.replace("-", " ").split())
    formats = (
        "%d %B %Y %I:%M %p",
        "%d %b %Y %I:%M %p",
        "%d %B %Y",
        "%d %b %Y",
    )
    for date_format in formats:
        try:
            return datetime.strptime(value, date_format)
        except ValueError:
            pass
    return None


def assignment_key(assignment):
    raw = "|".join((
        assignment.get("course", ""),
        assignment.get("title", ""),
        assignment.get("deadline", ""),
    ))
    return hashlib.sha256(raw.casefold().encode("utf-8")).hexdigest()


def send_notification(title, message):
    try:
        from plyer import notification
        notification.notify(
            title=title,
            message=message[:240],
            app_name="Study Time Optimizer",
            timeout=10,
        )
    except Exception as error:
        print(f"[Notification unavailable] {title}: {message} ({error})")


def load_state():
    if not STATE_FILE.exists():
        return {}
    try:
        with STATE_FILE.open("r", encoding="utf-8") as file:
            data = json.load(file)
        return data if isinstance(data, dict) else {}
    except (OSError, json.JSONDecodeError):
        print("Could not read saved portal history. Starting a new history.")
        return {}


def save_state(state):
    temporary_file = STATE_FILE.with_suffix(".tmp")
    with temporary_file.open("w", encoding="utf-8") as file:
        json.dump(state, file, indent=2, ensure_ascii=False)
    temporary_file.replace(STATE_FILE)


def collect_assignments(driver):
    from selenium.webdriver.common.by import By
    from selenium.webdriver.support.ui import Select
    from selenium.webdriver.support.ui import WebDriverWait

    driver.get(LMS_ASSIGNMENTS_URL)
    wait = WebDriverWait(driver, 25)
    wait.until(lambda browser: browser.find_elements(By.ID, "semesterId"))
    wait.until(lambda browser: browser.find_elements(By.ID, "courseId"))

    semester = Select(driver.find_element(By.ID, "semesterId"))
    semester_id = semester.first_selected_option.get_attribute("value")
    course_select = Select(driver.find_element(By.ID, "courseId"))
    courses = [
        (option.get_attribute("value"), option.text.strip())
        for option in course_select.options
        if option.get_attribute("value") and option.text.strip()
    ]

    if not courses:
        raise RuntimeError("The LMS course list was empty. Check that your student account is active.")

    assignments = []
    for course_id, course_name in courses:
        query = urlencode({"s": semester_id, "oc": course_id})
        driver.get(f"{LMS_ASSIGNMENTS_URL}?{query}")
        wait.until(lambda browser: browser.find_elements(By.ID, "courseId"))

        rows = driver.find_elements(By.CSS_SELECTOR, "table tbody tr")
        for row in rows:
            cells = row.find_elements(By.TAG_NAME, "td")
            if len(cells) < 8:
                continue

            title = cells[1].text.strip()
            deadline = cells[7].text.strip()
            if not title or title.casefold() in {"assignment", "title"}:
                continue

            submitted = bool(cells[3].find_elements(By.TAG_NAME, "a"))
            overdue_text = cells[6].text.strip()
            due = parse_deadline(deadline)
            assignments.append({
                "course": course_name,
                "title": title,
                "deadline": deadline,
                "deadline_iso": due.isoformat(timespec="minutes") if due else "",
                "status": "Submitted" if submitted else "Not submitted",
                "overdue": "deadline exceeded" in overdue_text.casefold(),
                "url": f"{LMS_ASSIGNMENTS_URL}?{query}",
            })

    return assignments


def process_assignments(assignments, state):
    now = datetime.now()
    today = now.date().isoformat()
    first_scan = not state
    found = 0

    for assignment in assignments:
        key = assignment_key(assignment)
        previous = state.get(key)
        assignment["last_seen"] = now.isoformat(timespec="seconds")

        if previous is None:
            found += 1
            state[key] = assignment
            if not first_scan:
                send_notification(
                    "New Bahria assignment",
                    f"{assignment['course']}: {assignment['title']} | Due: {assignment['deadline'] or 'Not listed'}",
                )
                state[key]["last_reminded"] = today
            elif assignment["status"] != "Submitted":
                due = parse_deadline(assignment["deadline"])
                if due and due < now:
                    send_notification(
                        "Overdue Bahria assignment",
                        f"{assignment['course']}: {assignment['title']} was due {assignment['deadline']}.",
                    )
                    state[key]["last_reminded"] = today
                elif due and 0 <= (due - now).total_seconds() <= 3 * 24 * 60 * 60:
                    send_notification(
                        "Upcoming Bahria assignment",
                        f"{assignment['course']}: {assignment['title']} | Due: {assignment['deadline']}",
                    )
                    state[key]["last_reminded"] = today
            continue

        previous.update(assignment)
        if previous["status"] == "Submitted":
            continue

        due = parse_deadline(previous["deadline"])
        if due and previous.get("last_reminded") != today:
            if due < now:
                send_notification(
                    "Overdue Bahria assignment",
                    f"{previous['course']}: {previous['title']} was due {previous['deadline']}.",
                )
                previous["last_reminded"] = today
            elif due <= now + timedelta(days=3):
                days_left = (due.date() - now.date()).days
                label = "today" if days_left == 0 else f"in {days_left} day(s)"
                send_notification(
                    "Bahria assignment deadline",
                    f"{previous['course']}: {previous['title']} is due {label}.",
                )
                previous["last_reminded"] = today

    return found, first_scan


def create_browser(browser_name):
    from selenium import webdriver

    if browser_name == "edge":
        return webdriver.Edge()
    return webdriver.Chrome()


def run(interval, browser_name):
    print("Bahria portal assignment watcher")
    print("1. A browser will open the official CMS login page.")
    print("2. Sign in yourself and complete any verification.")
    print("3. Click 'Go To LMS' in the CMS dashboard.")
    print("4. Return here and press Enter when the LMS has opened.")
    print("Your password is never requested or saved by this script.")

    driver = create_browser(browser_name)
    try:
        driver.get(CMS_LOGIN_URL)
        input("\nPress Enter after you have opened the LMS in this browser...")
        if LMS_HOST not in driver.current_url:
            raise RuntimeError(
                "The browser is not on the Bahria LMS. Complete CMS login and use 'Go To LMS' first."
            )

        state = load_state()
        while True:
            try:
                assignments = collect_assignments(driver)
                found, first_scan = process_assignments(assignments, state)
                save_state(state)

                pending = sum(item["status"] != "Submitted" for item in assignments)
                print(
                    f"\n[{datetime.now():%Y-%m-%d %H:%M:%S}] "
                    f"Checked {len(assignments)} assignment(s); {pending} pending."
                )
                if first_scan:
                    print(f"Saved the initial baseline ({found} assignment(s)).")
                elif found:
                    print(f"Detected {found} new assignment(s).")
                else:
                    print("No new assignments.")
            except Exception as error:
                print(f"Portal check failed: {error}")
                if LMS_HOST not in driver.current_url:
                    print("Your portal session may have expired. Sign in again in the open browser.")
            print(f"Next check in {interval} minute(s). Press Ctrl+C to stop.")
            time.sleep(interval * 60)
    except KeyboardInterrupt:
        print("\nWatcher stopped.")
    finally:
        driver.quit()


def main():
    parser = argparse.ArgumentParser(description="Monitor Bahria LMS assignments and send reminders.")
    parser.add_argument("--interval", type=int, default=DEFAULT_INTERVAL,
                        help="minutes between checks (minimum 5, default 30)")
    parser.add_argument("--browser", choices=("chrome", "edge"), default="chrome")
    args = parser.parse_args()
    if args.interval < 5:
        parser.error("The check interval must be at least 5 minutes.")
    run(args.interval, args.browser)


if __name__ == "__main__":
    main()
