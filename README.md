# Student Management System

A beginner-friendly Student Management System developed using **C Programming, HTML, CSS and JavaScript**.

## Project Overview

The Student Management System is designed to manage student information efficiently. It provides features to add, display, search, update and delete student records.

The project consists of two parts:
- A C-based console application.
- A web-based dashboard for managing and displaying student records.

## Features

### C Console Application
- Add new student records.
- Display all students.
- Search students by roll number.
- Update student information.
- Delete student records.
- Calculate total marks and percentage.
- Store records using file handling.
- Prevent duplicate roll numbers.

### Web Dashboard
- Modern and responsive dashboard.
- Add student records.
- View student information.
- Search students.
- Edit and delete records.
- Automatic statistics calculation.
- Browser-based data storage.

## Technologies Used

| Technology | Purpose |
|---|---|
| C | Main console application |
| HTML | Website structure |
| CSS | Website styling |
| JavaScript | Website functionality |
| GitHub | Version control and hosting |

## Project Structure

```text
Student-Management-System/
├── C-Application/
│   └── main.c
├── Website/
│   ├── index.html
│   ├── style.css
│   └── script.js
├── screenshots/
└── README.md
```

## How to Run the C Application

1. Install GCC or Clang.
2. Open the C-Application folder in VS Code.
3. Open the terminal.
4. Compile the program:

```bash
clang main.c -o student_management
```

5. Run the application:

```bash
./student_management
```

## How to Run the Website

1. Open the Website folder in VS Code.
2. Open `index.html` using Live Server.
3. The dashboard will open in your browser.

## Screenshots

### Dashboard
![Student Management Dashboard](screenshots/dashboard.png)

### Student Records
![Student Records](screenshots/student-records.png)

## Data Storage

- The C application stores records in a binary file named `students.dat`.
- The web application stores its records in browser localStorage.
- These two storage systems are currently independent.

## Future Improvements

- Connect the C application with the web dashboard.
- Add attendance management.
- Add login and authentication.
- Generate student report cards.
- Add database integration.

## Project Objective

The main objective of this project is to understand C programming concepts, functions, structures, arrays, file handling and basic web development.

## Author

**Student Management System Project**

Developed as an academic programming project.
