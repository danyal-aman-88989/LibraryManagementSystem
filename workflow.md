# Library System Workflow Guide

This guide explains how to use the Library Management System in simple steps.

## 1. Starting the Application
- Double-click `LibrarySystem-GUI.exe` to open the program.
- You will see the **Dashboard** with colorful cards showing total books and students.
- **Note:** If it's your first time, the system will automatically add some sample data (like books and student names).

## 2. Adding a New Book
1. Click the **"Book Catalog"** button on the main menu.
2. In the "Add New Book" section (left side), fill in the details:
   - **Book ID:** Enters a unique number (e.g., 201).
   - **Title:** Enter the book name.
   - **Author:** Enter the writer's name.
   - **ISBN:** Enter the code (optional).
   - **Quantity:** How many copies you have.
3. Click the **"Add Book"** button.
4. You will see the book appear in the table on the right.

## 3. Registering a Student
1. Click the **"Student Management"** button.
2. FIll in the form:
   - **Student ID:** Enter a unique ID (e.g., 10).
   - **Name:** Enter the student's name.
   - **Department:** Enter their class or department.
3. Click **"Register Student"**.
4. The student is now saved in the system.

## 4. Issuing a Book (Borrowing)
1. Click **"Borrow / Return"** on the main menu.
2. Look at the "Borrow Book" section.
3. Enter the **Student ID** (who wants the book).
4. Enter the **Book ID** (which book they want).
5. Click **"Issue Book"**.
   - If the book is available, it will say "Success".
   - If the book is out of stock, it will say "Added to Request Queue".

## 5. Returning a Book
1. Go to the same **"Borrow / Return"** screen.
2. Select "Return" mode or look for the Return section.
3. Enter the **Book ID** being returned.
4. Click **"Return Book"**.
5. The system will update the stock.
   - **Smart Feature:** If another student was waiting for this book (in the queue), the system will automatically assign it to them!

## 6. Checking History
1. Click **"Transaction History"**.
2. You will see a list of all actions:
   - **Orange rows** = Books Borrowed.
   - **Cyan (Blue) rows** = Books Returned.
3. You can filter by Student ID to see what one person has done.

## 7. Saving and Exiting
- When you are done, click the **"X"** button on the window or press "Exit".
- Click **"Yes, Save"** to make sure all your changes are kept for next time.
