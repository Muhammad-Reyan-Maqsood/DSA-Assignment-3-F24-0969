# DSA Assignment 3 — Emergency Ambulance Dispatch System

**Student:** Muhammad Reyan Maqsood  
**Roll Number:** F24-0969  
**Section:** A  
**Course:** Data Structures and Algorithms

## Project Overview

This C++ console application simulates an Emergency Ambulance Dispatch System. It uses personalized values generated from the last two digits of the student's roll number:

- RR = 69
- T = 6
- U = 9
- Number of records: N = 8 + (69 mod 5) = 12
- Record IDs: 6901 to 6912
- VIP ID: 6999
- Existing Search ID: 6910
- Missing Search ID: 6900

## Implemented Data Structures and Operations

1. **Queue using a singly linked list**
   - Enqueue, dequeue, front, rear, size, display, and empty-queue handling.

2. **Priority queue using a sorted singly linked list**
   - Priority 1 is served before Priority 2, and Priority 2 before Priority 3.
   - Records with equal priority are served in arrival order.

3. **Deque using a doubly linked list**
   - Insert and delete operations are demonstrated at both the front and rear.
   - VIP record 6999 is inserted at the front.

4. **Searching**
   - Linear search with comparison count.
   - Manual bubble sort by Record ID.
   - Binary search with low, mid, high, and comparison count.

## Repository Structure

```text
DSA-Assignment-3-F24-0969/
├── README.md
├── Source_Code/
│   └── Assignment3.cpp
├── Screenshots/
└── Report/
    └── Assignment3_Report.pdf
```

## How to Compile and Run

```powershell
g++ -std=c++17 -Wall -Wextra Source_Code/Assignment3.cpp -o Assignment3.exe
.\Assignment3.exe
```

## Notes

- The program displays the assignment number, student name, roll number, system date, and system time at startup.
- Queue, priority queue, deque, sorting, and searching operations are implemented manually without ready-made STL container, sorting, or searching functions.
