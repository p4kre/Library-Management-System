# Library Management System

A comprehensive C++ Library Management System with object-oriented design, featuring item management, member tracking, loan system, and fine calculations.

## Features

- **Item Management**: Add, remove, and search for library items (Books, Magazines, DVDs)
- **Member Management**: Register and manage library members
- **Loan System**: Track borrow/return transactions with due dates
- **Fine Calculation**: Automatic fine calculation for overdue items ($0.50/day)
- **Search Functionality**: Search items by title or author
- **Statistics**: View library statistics and reports
- **File I/O**: Save and load library data

## Project Structure

```
Library Management System/
├── include/           # Header files
│   ├── LibraryItem.h
│   ├── Book.h
│   ├── Magazine.h
│   ├── DVD.h
│   ├── Member.h
│   ├── Loan.h
│   └── Library.h
├── *.cpp             # Implementation files
└── LMS.cpp           # Main program with menu system
```

## Classes

- **LibraryItem**: Base class for all library items
- **Book**: Derived class for books (with genre and page count)
- **Magazine**: Derived class for magazines (with issue number)
- **DVD**: Derived class for DVDs (with duration)
- **Member**: Represents library members
- **Loan**: Tracks borrow/return transactions
- **Library**: Main library management class

## Compilation

```bash
g++ -std=c++11 -Wall -Wextra LibraryItem.cpp Book.cpp Magazine.cpp DVD.cpp Member.cpp Loan.cpp Library.cpp LMS.cpp -o library_system -I.
```

## Usage

Run the compiled executable:
```bash
./library_system
```

The program provides an interactive menu with the following options:
1. Add Item (Book/Magazine/DVD)
2. Remove Item
3. Add Member
4. Remove Member
5. Borrow Item
6. Return Item
7. Search Items by Title
8. Search Items by Author
9. View All Items
10. View All Members
11. View All Loans
12. View Overdue Items
13. View Member Information
14. View Item Information
15. View Available Items
16. View Statistics
17. Save to File
18. Load from File

## Design Principles

- Object-oriented design with inheritance and polymorphism
- Proper separation of header and implementation files
- Memory management with proper cleanup
- Const correctness
- Input validation and error handling

## License

This project is open source and available for educational purposes.

