import unittest
from datetime import datetime

from portal_watcher import assignment_key, parse_deadline


class PortalWatcherTests(unittest.TestCase):
    def test_parse_full_month_deadline(self):
        self.assertEqual(
            parse_deadline("25 September 2026-11:00 pm"),
            datetime(2026, 9, 25, 23, 0),
        )

    def test_parse_short_month_deadline(self):
        self.assertEqual(
            parse_deadline("4 Dec 2026-09:30 am"),
            datetime(2026, 12, 4, 9, 30),
        )

    def test_invalid_deadline_returns_none(self):
        self.assertIsNone(parse_deadline("To be announced"))

    def test_assignment_key_is_stable(self):
        item = {"course": "ICT", "title": "Lab Task 2", "deadline": "4 Dec 2026"}
        self.assertEqual(assignment_key(item), assignment_key(item))

    def test_assignment_key_changes_for_different_assignment(self):
        first = {"course": "ICT", "title": "Lab Task 2", "deadline": "4 Dec 2026"}
        second = {"course": "ICT", "title": "Lab Task 3", "deadline": "4 Dec 2026"}
        self.assertNotEqual(assignment_key(first), assignment_key(second))


if __name__ == "__main__":
    unittest.main()
