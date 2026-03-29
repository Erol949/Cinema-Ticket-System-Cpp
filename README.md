# 🎬 Cinema Ticket Reservation System | C++

## 📝 About The Project (Proje Hakkında)
This is a terminal-based cinema ticket reservation system developed with **C++**. Designed to demonstrate solid software engineering foundations, this project heavily relies on **Object-Oriented Programming (OOP)** architectures, **Dynamic Memory Management (Pointers)**, and **File I/O** operations.

## 🚀 Features (Özellikler)
* **Dynamic Seat Allocation:** Hall capacities (matrices) are created dynamically using double pointers (`**`) and `new`/`delete` operators, preventing memory leaks with proper Destructors (`~Class`).
* **OOP Architecture:** Built with core principles including **Encapsulation**, **Inheritance**, and **Polymorphism**.
* **Polymorphic Ticketing:** Base `Ticket` class inherits into `StandardTicket` and `StudentTicket`. Price calculations are overridden using `virtual` functions to apply automatic student discounts.
* **Data Persistence (File I/O):** Seat reservations are not lost when the program closes. The system instantly saves the grid to a `.txt` file using the `<fstream>` library and reloads it upon the next startup.

## 🛠️ Built With (Kullanılan Teknolojiler)
* **Language:** C++
* **Core Concepts:** OOP, Pointers, Memory Management, File Handling
* **Compiler:** MinGW (g++)

## 💻 How to Run (Nasıl Çalıştırılır)
To compile and run this project locally on your machine:

```bash
# Clone the repository
git clone [https://github.com/Erol949/Cinema-Ticket-System-Cpp.git](https://github.com/Erol949/Cinema-Ticket-System-Cpp.git)

# Navigate into the directory
cd Cinema-Ticket-System-Cpp

# Compile the C++ code
g++ main.cpp -o program

# Run the executable (Windows)
.\program