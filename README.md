<div align="center">

<img src="https://skillicons.dev/icons?i=cpp,qt,cmake" alt="C++, Qt and CMake" />

# Bookshop Management System

**A desktop application for managing inventory, customers and orders,<br>built on a clean object-oriented architecture.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.16+-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![Status](https://img.shields.io/badge/Status-In%20Development-orange?style=for-the-badge)

[Features](#features) • [Architecture](#architecture) • [Getting Started](#getting-started) • [Author](#author)

</div>

---

## Overview

Bookshop Management System is a C++ and Qt project that applies Object-Oriented Programming to a real-world problem. The business logic is kept separate from the graphical interface, which makes the code easier to test, maintain and extend.

## Features

| Feature | Description | Status |
|---|---|---|
| Book management | Add, edit and delete books | Planned |
| Search | Find books by title, author or ISBN | Planned |
| Inventory | Track stock quantities | Planned |
| Customers | Manage customer records | Planned |
| Orders | Create orders and calculate totals | Planned |
| Persistence | Save and load data from files | Planned |

## Architecture

```mermaid
flowchart LR
    GUI[Qt GUI] --> Inventory
    GUI --> Order
    Inventory --> Book
    Order --> Book
    Order --> Customer
```

| Class | Responsibility |
|---|---|
| `Book` | Title, author, ISBN, price and quantity |
| `Inventory` | Stores books and handles add, remove and search |
| `Customer` | Customer information |
| `Order` | Purchased books and total price |

### OOP Principles

- **Encapsulation:** data is private and accessed through methods.
- **Abstraction:** the GUI uses the classes without knowing how data is stored.
- **Inheritance and polymorphism:** applied where they fit, such as different book types.

## Project Structure

```
bookshop-management-system/
├── include/          # Header files
├── src/              # Business logic
├── gui/              # Qt windows and widgets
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
