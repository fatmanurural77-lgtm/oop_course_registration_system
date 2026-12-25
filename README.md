# Course Registration and Grading System

Object-Oriented Programming I term project (2026–2027 Fall), Eskişehir Osmangazi University, Department of Computer Engineering.

A console-based C++ application where students enroll in courses, instructors define assessments and enter scores, and the system calculates averages and letter grades.

## Features

- Login for students and instructors with role-based menus
- Course enrollment and dropping with capacity and credit limit checks
- Assessment types: Exam (with a minimum score), Homework, Project (with bonus points)
- Grading policies: Letter grading (AA–FF) and Pass/Fail (YT/YZ)
- Course lifecycle: Open → Grading → Finalized
- Rule violations are reported with standard exceptions and never change any data

## Team

| Member | Classes | Responsibilities |
|---|---|---|
| Dilara Baş | `User`, `Student`, `Instructor` | Login, role-based menus, sample data |
| Esma Eylül Kayıkçı | `Department`, `Enrollment` | Enrollment and drop operations, credit limit, average calculation |
| Fatma Ural | `Course` | Course lifecycle, assessments, score entry, grade list; repository setup and integration |
| Ece Tosun | `Assessment`, `Exam`, `Homework`, `Project`, `GradingPolicy`, `LetterGrading`, `PassFailGrading` | Score validation, contributions, letter and pass/fail grading |

## Project Structure

```
CMakeLists.txt   Build configuration
main.cpp         Application entry point and sample data
src/             Class headers (.h) and implementations (.cpp)
tests/           One test program per member (e.g. test_course.cpp)
```

Every class has its own `.h` and `.cpp` file in `src/`. Each test file in `tests/` is built as a separate executable.

## Build and Run

Requires CMake 3.15+ and a C++17 compiler. Only the C++ standard library is used.

**Visual Studio:** File → Open → Folder, select the repository folder, then choose `app.exe` from the startup item list and run.

**VS Code:** Install the C/C++ Extension Pack, open the folder, select a compiler kit, then use Build and Run from the status bar.

**Command line:**

```
cmake -S . -B build
cmake --build build
./build/app
```

## Workflow

- `main` holds the working version of the project; nobody pushes to it directly.
- Each member works on their own branch:
  - `feature/users-menu`
  - `feature/enrollment`
  - `feature/course-lifecycle`
  - `feature/grading`
- Changes reach `main` only through pull requests, and every pull request needs approval from the other three members.
- Before starting work, update your branch from `main`:

```
git checkout main
git pull
git checkout <your-branch>
git merge main
```

### Commit messages

Write what the commit does, in English, starting with a verb:

- `Add Exam class declaration`
- `Fix const qualifiers in Assessment`
- `Remove unused Enrollment destructor`

Avoid repeating the same message for different changes.

### Before opening a pull request

- `CMakeLists.txt` is unchanged (Visual Studio may edit it when using "Add → Class"; use "Add → New File" instead)
- Each new file starts with its author, date and description
- The project builds without errors

## Design Patterns

- **Strategy:** `GradingPolicy` lets each course switch between letter grading and pass/fail grading without changing `Course`.
- **Command:** menus are built as objects (planned).
