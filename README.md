<div align="center">

<img src="https://skillicons.dev/icons?i=cpp,qt" alt="C++ and Qt" />

# Bookshop Management System

**A desktop application for managing inventory, customers and orders,<br>built on a clean object-oriented architecture.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![Status](https://img.shields.io/badge/Status-In%20Development-orange?style=for-the-badge)

[Features](#features) • [Architecture](#architecture) • [Getting Started](#getting-started) • [Author](#author)

</div>

---

## Overview

Bookshop Management System is a C++ and Qt project that applies Object-Oriented Programming to a real-world problem. The business logic is kept separate from the graphical interface, which makes the code easier to test, maintain and extend.

## Features

| Feature | Description | Status |
|---|---|---|
| Book management | Add, edit, delete and view books (ISBN, title, author, category, price, quantity) | Planned |
| Search and filter | By title, author, ISBN or category | Planned |
| Customers | Register and manage customers and their purchase history | Planned |
| Sales | Select books, calculate totals, update stock and generate a receipt | Planned |
| Stock alerts | Highlight low stock (3 or fewer) and block out-of-stock sales | Planned |
| Reports | Daily sales total and best-selling books | Planned |
| User roles | Admin and Cashier access | Planned |
| Persistence | Save and load data from files | Planned |

## Architecture

```mermaid
classDiagram
    User <|-- Admin
    User <|-- Cashier
    Inventory o-- Book
    Order *-- OrderItem
    OrderItem --> Book
    Order --> Customer
    BookshopApp --> Inventory
    BookshopApp --> Order
    BookshopApp --> User
    BookshopApp --> StorageManager
```

| Class | Responsibility |
|---|---|
| `Book` | Book details and stock quantity |
| `Customer` | Customer data and purchase history |
| `Inventory` | Add, remove, search and update stock |
| `Order` | A sale with its items and total |
| `OrderItem` | A book and the purchased quantity |
| `User`, `Admin`, `Cashier` | Role-based access to system functions |
| `StorageManager` | Saves and loads data files |
| `BookshopApp` | The Qt window that ties the system together |

### OOP Concepts

- **Encapsulation:** private fields with getters, setters and validation.
- **Inheritance:** `Admin` and `Cashier` derive from the abstract `User` class.
- **Polymorphism:** each role overrides the permission methods.
- **Association and composition:** an `Order` contains `OrderItem`s that reference books.
- **Exception handling:** insufficient stock, invalid ISBN and missing records.

## Project Structure

```
bookshop-management-system/
├── include/          # Header files
├── src/              # Business logic
├── gui/              # Qt window
├── data/             # Sample data files
├── docs/             # UML diagram, user manual and report
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Getting Started

### Prerequisites

- [Qt 6](https://www.qt.io/download-qt-installer-oss) with a C++ compiler (MinGW or MSVC)
- CMake 3.16 or newer
- Git

### Build and Run

```bash
git clone https://github.com/I7xiiq/bookshop-management-system.git
cd bookshop-management-system
```

Open `CMakeLists.txt` in **Qt Creator**, select a Qt 6 kit, then press **Run** (`Ctrl+R`).

## Author

**[@I7xiiq](https://github.com/I7xiiq)**
