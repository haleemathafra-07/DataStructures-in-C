# Data Structures in C

A collection of four practical programming problems implemented in C, demonstrating the application of fundamental data structures to real-world scenarios.

## Projects

### 01. Circular Reading Buffer
**Data Structure:** Circular Queue

A reading management system that stores readings in a circular buffer. It supports recording new readings, retrieving the oldest reading, calculating the average, discarding old readings and displaying stored readings.

### 02. Undo-Redo Editor
**Data Structure:** Stack

A text editing simulation that manages editing operations through separate UNDO and REDO stacks. It supports reversing previous changes and restoring undone operations while maintaining editing history.

### 03. Round-Robin Printer Scheduling
**Data Structure:** Circular Queue

A printer scheduling simulation that manages multiple print jobs using a circular queue. Jobs are processed according to the Round-Robin scheduling approach, with each job receiving a fixed time quantum.

### 04. Cafeteria Tray Management
**Data Structures:** Stack and Queue

A cafeteria management simulation that handles clean tray distribution and customer requests. It uses a stack to manage trays and a queue to maintain the order of customers.

## Technologies Used

- C Programming
- GCC Compiler
- Visual Studio Code

## Repository Structure

```text
DataStructures-in-C/
│
├── 01-Circular-Reading-Buffer/
│   └── main.c
│
├── 02-Undo-Redo-Editor/
│   └── main.c
│
├── 03-Round-Robin-Printer/
│   └── main.c
│
├── 04-Cafeteria-Tray-Management/
│   └── main.c
│
└── README.md
```

## Compilation and Execution

Compile any program using GCC:

```bash
gcc main.c -o main
```

Run on Windows:

```bash
.\main.exe
```

## Author

Developed as part of Data Structures and Algorithms coursework and practical programming practice.
