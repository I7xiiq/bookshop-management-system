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
├── main.cpp              # Entry point and dark theme
├── Models.h              # Book, Customer, OrderItem, Order
├── Inventory.h           # Book collection and search
├── User.h                # User, Admin, Cashier
├── StorageManager.h      # Save and load files
├── BookshopApp.h / .cpp  # Qt interface
├── CMakeLists.txt
└── data/                 # books.txt, customers.txt, sales.txt
```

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
