# Bahria Portal Assignment Watcher

This optional helper monitors assignment listings in Bahria LMS and sends desktop reminders. It works alongside the C++ study planner; it does not change the C++ application.

## Portal flow

- CMS sign-in: https://cms.bahria.edu.pk/Logins/Student/Login.aspx
- LMS assignments: https://lms.bahria.edu.pk/Student/Assignments.php

The watcher opens a normal Chrome or Edge window. Sign in yourself, complete any verification, and click **Go To LMS**. Return to the terminal and press Enter. The watcher then checks the LMS assignment list for each course.

## Setup (Windows PowerShell)

Run these commands in the repository folder:

    py -m venv .venv
    .\.venv\Scripts\Activate.ps1
    py -m pip install -r portal-requirements.txt
    py portal_watcher.py

If you prefer Edge:

    py portal_watcher.py --browser edge

Check every 15 minutes instead of the default 30:

    py portal_watcher.py --interval 15

The first scan creates a local baseline and only alerts for already-upcoming deadlines. Later scans alert when new assignments appear and send at most one deadline reminder per assignment per day. Keep the watcher running and the computer awake to receive notifications. Stop it with Ctrl+C.

## Privacy and limitations

- The script never asks for, reads, or saves your CMS password.
- Login and verification are completed manually in the visible browser.
- Assignment history is stored locally in portal_assignments.json; this file is ignored by Git.
- No credentials, browser cookies, or assignment history are committed or uploaded.
- Desktop notifications depend on Windows notification settings and the installed plyer package.
- The portal may change its page structure. If it does, the assignment parser may need an update.
- This is an independent student utility, not an official Bahria University service.

## Tests

    py -m unittest discover -s tests -v
