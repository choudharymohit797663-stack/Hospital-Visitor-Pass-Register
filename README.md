# Hospital Visitor Pass Register Management System

**Developer:** Mohit Choudhary  
**Course:** B.Tech – Artificial Intelligence & Data Science  
**Language:** C++

## Project Overview

The Hospital Visitor Pass Register Management System is a menu-driven C++ application for maintaining hospital visitor records. It allows staff to register visitors, generate a pass, view records, search by pass ID, and delete a record.

## Features

1. Add a visitor and generate a pass with an automatically assigned ID.
2. Record visitor name, patient name, relationship, visit date, and entry timestamp.
3. View all saved visitor records.
4. Search for a visitor using the pass ID.
5. Delete a visitor record.
6. Save records in a text file using C++ file handling.

## Concepts Used

- C++ structures and functions
- Vectors and strings
- Loops and conditional statements
- File handling (`ifstream` and `ofstream`)
- Date and time (`ctime`)

## Project Files

```text
Hospital_Visitor_Pass/
├── main.cpp
├── visitors.txt
└── README.md
```

## How to Run

### On a computer

1. Open the folder in a C++ IDE or terminal.
2. Compile the program:

   ```bash
   g++ main.cpp -o hospital_visitor_pass
   ```

3. Run it:

   **Windows**
   ```bash
   hospital_visitor_pass.exe
   ```

   **Linux / macOS**
   ```bash
   ./hospital_visitor_pass
   ```

### On a mobile phone

You can paste `main.cpp` into an online C++ compiler such as [Programiz](https://www.programiz.com/cpp-programming/online-compiler/). Some online compilers may not retain files between separate runs. For reliable record storage, use a compiler or IDE that supports local files.

## Data Storage

Visitor records are stored in `visitors.txt`. The program creates this file automatically when a visitor is added. Keep the file in the program's working directory.

## Important Note

This is an educational mini-project, not a production hospital security system. It does not include real identity verification, role-based access, or a secure audit trail. Do not use real patient or visitor personal information in a public demo.

## Developer

**Mohit Choudhary**  
B.Tech – Artificial Intelligence & Data Science
