<div align="center">

<img src="https://skillicons.dev/icons?i=cpp,qt,cmake,git,github,vscode" alt="C++, Qt, CMake, Git, GitHub and VS Code" />

# Bookshop Management System

**A desktop application for managing inventory, customers and orders,<br>built on a clean object-oriented architecture.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)

[Features](#features) • [Architecture](#architecture) • [Getting Started](#getting-started) • [Author](#author)

</div>

---

## Overview

Bookshop Management System is a C++ and Qt project that applies Object-Oriented Programming to a real-world problem. The business logic is kept separate from the graphical interface, which makes the code easier to test, maintain and extend.

## Features

| Feature | Description |
|---|---|
| Book management | Add, edit, delete and view books (ISBN, title, author, category, price, quantity) |
| Search and filter | By title, author, ISBN or category |
| Customers | Register and manage customers and their purchase history |
| Sales | Select books, calculate totals, update stock and generate a receipt |
| Stock alerts | Highlight low stock (3 or fewer) and block out-of-stock sales |
| Reports | Daily sales total and best-selling books |
| User roles | Admin and Cashier access |
| Persistence | Save and load data from files |

## Architecture

```mermaid
classDiagram
    User <|-- Admin
    User <|-- Cashier
    Bookshop --> Inventory
    Bookshop --> Cart
    Bookshop --> Customer
    Bookshop --> Order
    Bookshop --> StorageManager
    Inventory o-- Book
    Cart *-- OrderItem
    Order *-- OrderItem
    MainWindow --> Bookshop
    MainWindow --> User
```

| Class | Responsibility |
|---|---|
| `Book` | Book details, validated ISBN (10 or 13 with checksum) and stock |
| `Customer` | Customer data |
| `OrderItem`, `Order` | A sale and its lines; money is stored as whole cents |
| `Inventory` | Add, remove, search and sell books |
| `Cart` | The sale being built; merges repeated books and checks stock |
| `Bookshop` | All business rules: checkout, IDs, reports. Saves after every change |
| `StorageManager` | Loads and saves the data files; reports bad lines instead of skipping them |
| `User`, `Admin`, `Cashier` | Role-based access to system functions |
| `MainWindow`, `BookDialog`, `CustomerDialog` | The Qt interface; display only, no business logic |

### OOP Concepts

- **Encapsulation:** private fields with getters, setters and validation.
- **Inheritance:** `Admin` and `Cashier` derive from the abstract `User` class.
- **Polymorphism:** each role overrides the permission methods.
- **Association and composition:** an `Order` contains `OrderItem`s that reference books.
- **Exception handling:** insufficient stock, invalid ISBN, missing records and broken data files.

## Project Structure

```
bookshop-management-system/
├── src/
│   ├── main.cpp
│   ├── models/      book, customer, order, order-item, isbn, money
│   ├── roles/       user, admin, cashier
│   ├── core/        bookshop, inventory, cart, reports
│   ├── storage/     storage-manager
│   └── ui/          main-window, book-dialog, customer-dialog, format
├── resources/
│   ├── style.qss    dark theme
│   └── seed/        starting books, customers and sales
└── CMakeLists.txt
```

## Data

On first run the seed files are copied to the app data folder, and every change is saved there:

- Windows: `%APPDATA%/Bookshop`
- Linux: `~/.local/share/Bookshop`
- macOS: `~/Library/Application Support/Bookshop`

Files are written atomically, so a crash while saving never leaves a half-written file. If a file has a broken line, the app names the file and line and stops instead of dropping it.

## Keyboard

| Key | Action |
|---|---|
| `Ctrl+F` | Search books |
| `Enter` / double-click | Edit the selected book or customer |
| `Delete` | Delete the selected book or customer, or remove the selected sale item |
| `Alt` + underlined letter | Switch tabs and jump to fields |

## Getting Started

### Prerequisites

- [Qt 6](https://www.qt.io/download-qt-installer-oss) with MinGW 64-bit, CMake and Ninja
- Git

### Build and Run

```bash
git clone https://github.com/I7xiiq/bookshop-management-system.git
cd bookshop-management-system
cmake -S . -B build
cmake --build build
```

Run `build/Bookshop.exe`, then choose **Admin** or **Cashier**. The Qt and MinGW `bin` folders must be on your `PATH`, or open `CMakeLists.txt` in Qt Creator and press **Run**.

## Author

**[@I7xiiq](https://github.com/I7xiiq)**
