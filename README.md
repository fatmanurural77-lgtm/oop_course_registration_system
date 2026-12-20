# Course Registration and Grading System

Object-Oriented Programming I term project (2026–2027 Fall), Eskişehir Osmangazi University, Department of Computer Engineering.

A console-based C++ application where students enroll in courses, instructors define assessments and enter scores, and the system calculates averages and letter grades.

## Features

- Login for students and instructors with role-based menus
- Course enrollment and dropping with capacity and credit limit checks
- Assessment types: Exam, Homework, Project (with bonus points)
- Grading policies: Letter grading (AA–FF) and Pass/Fail (YT/YZ)
- Course lifecycle: Open → Grading → Finalized
- Rule violations are reported with exceptions and never change any data

## Team

| Member | Responsibilities |
|---|---|
| Dilara Bas | `User`, `Student`, `Instructor`, menu system, sample data |
| Eylul Esma Kayikci | `Department`, enrollment and drop operations |
| Fatma Ural | `Course`, course lifecycle and score entry |
| Ece Tosun | `Assessment` hierarchy, `GradingPolicy` hierarchy, exceptions |

## Build and Run

Requires a C++17 compiler. Only the standard library is used.

```
g++ -std=c++17 *.cpp -o app
./app
```

## Workflow

- `main` holds the working version of the project; nobody pushes to it directly.
- Each member works on their own branch:
  - `feature/users-menu`
  - `feature/enrollment`
  - `feature/course-lifecycle`
  - `feature/grading`
- Changes go to `main` through pull requests, and every pull request needs approval from the other three members.

## Design Patterns

- **Strategy:** `GradingPolicy` lets each course switch between letter grading and pass/fail grading.
- **Command:** menus are built as objects (planned).
