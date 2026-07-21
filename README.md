# Task Management System

## Overview
The **Task Management System** is a C programming project that manages daily tasks using fundamental data structures: **Linked Lists, Stacks, and Queues**.

The system loads tasks from a text file, allows users to manage them through an interactive menu, supports undo operations, and generates a summary report.

---

## Features

- Load tasks from `tasks.txt`
- Add a new task
- Delete a task by Task ID
- Search for a task
  - By Task ID
  - By Task Name
- View all unperformed tasks
- Perform a task
- Undo the last performed task
- View performed tasks
- Generate a summary report (`Report.txt`)
- Interactive menu-driven interface

---

## Data Structures Used

### Linked List
Stores all unperformed tasks.

### Stack
Stores performed tasks to support the **Undo** feature (Last In First Out).

### Queue
Stores undone tasks and maintains their order before they are added back to the linked list.

---

## Task Information

Each task contains:

- Task ID
- Task Name
- Task Date
- Task Duration (hours)

Example:

```
10#meeting#22/3/2025#1.5
11#attend lecture#25/3/2025#3
12#shopping#21/3/2025#5.5
```

---

## Project Structure

```
.
├── main.c
├── tasks.txt
├── Report.txt
└── README.md
```

---

## Input File

The program reads tasks from:

```
tasks.txt
```

Each line follows this format:

```
TaskID#TaskName#TaskDate#TaskDuration
```

Example:

```
15#submit project#5/4/2025#0.1
```

---

## Output

The program generates:

```
Report.txt
```

The report contains:

- Unperformed Tasks
- Undone Tasks
- Performed Tasks

---

## Program Menu

```
1. Load Tasks File
2. Add a New Task
3. Delete a Task
4. Search for a Task
5. View Unperformed Tasks
6. Perform a Task
7. Undo Last Performed Task
8. View Performed Tasks
9. Generate Summary Report
10. Exit
```

---

## How to Compile

Using GCC:

```bash
gcc main.c -o TaskManagement
```

Run:

```bash
./TaskManagement
```

Windows (MinGW):

```bash
gcc main.c -o TaskManagement.exe
TaskManagement.exe
```

---

## Concepts Demonstrated

- Linked Lists
- Stacks
- Queues
- Dynamic Memory Allocation
- File Handling
- Searching
- Menu-driven Applications
- Data Structure Integration

---

## Author

**Name:** kareen kamel

**Course:** COMP2421 – Data Structures

**Language:** C

---

## License

This project was developed for educational purposes as part of the COMP2421 course.
