# Bus Ticket Booking System

A **C Programming** project to manage bus ticket booking.  
It uses **multiple C files**, `struct`, **file handling**, and basic console input/output.

---



## Project Structure

- `main.c`          – Main menu and program logic
- `bus.c`           – Bus‑related functions (add/view bus)
- `booking.c`       – Ticket booking functions
- `bus.h`           – Bus function declarations
- `booking.h`       – Booking function declarations
- `data/`           – Folder for saving data files
- `program`         – Compiled executable (created after build)
- `.vscode/`        – Optional: VS Code debug config
- `README.md`

---



## Requirements

- **C Compiler(*Ubuntu / Linux:**)**  
  -`gcc` (comes with `sudo apt install build-essential`)      


- **C Compiler(in Windows)** :
    ` MinGW or any C compiler`




## How to Compile and Run
Ubuntu / Linux(On project folder):

    `gcc *.c -o program`      # Compile all C files
    `./program`              # Run the program
----
Windows (MinGW):
````
  `gcc *.c -o program.exe`      # Compile all C files
    `program.exe`              # Run the program
