# Centralised-Mess-Operations-and-Attendance-Management-System
A C++ mess management system for student authentication, attendance tracking, digital menus, and automated billing.

*Features*

1. Student
-Sign up with a username and password (no spaces or | allowed). New accounts stay pending until an admin approves them.

-Log in once approved.

-View profile: shows the logged-in username.

-View weekly menu: breakfast, lunch and dinner for every day, with prices.

-Attendance page: check in when you arrive and check out when you leave. Every action is saved with the date and time.

-Calculate bill

-Current bill: from the 1st of this month up to today.

-Past bills: every finished month since your first check-in.

2. Admin
-Admin login (default: name admin, id 1).

-View pending students: accept all, reject all, or go through them one by one.

-Users list: every registered student.

-Manage menu: view the menu, change one meal, or enter the whole week's menu.

3. How billing works
-Every day between a check-in and its check-out counts as a day present. If a student is still checked in, days up to today count.

-For each day present, the bill adds the price of breakfast, lunch and dinner for that weekday.

-Prices come from pricehistory.txt, so if the admin changes a price, earlier days are still billed at the price that applied then.

*Data files*

The program creates these text files in the folder it runs from:

users.txt:	Registered students, format:	username password status (P = pending, A = approved, R = rejected)

attendence.txt:	Check-in/check-out, format: log	username|date and time| checked in

menu.txt:	Current weekly menu, format: item|price (21 lines: 7 days × 3 meals)

pricehistory.txt:	Every price change,	format: startdate day meal price
