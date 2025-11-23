#include "include/Loan.h"
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cstring>

Loan::Loan() : loanID(0), memberID(0), itemID(0), borrowDate(0), dueDate(0), 
               returnDate(0), isReturned(false), fineAmount(0.0) {}

Loan::Loan(int loanID, int memberID, int itemID, int daysToReturn) 
    : loanID(loanID), memberID(memberID), itemID(itemID), 
      isReturned(false), fineAmount(0.0) {
    std::time_t now = std::time(nullptr);
    borrowDate = now;
    dueDate = now + (daysToReturn * 24 * 60 * 60); // Add days in seconds
    returnDate = 0;
}

Loan::~Loan() {}

void Loan::returnItem() {
    if (!isReturned) {
        returnDate = std::time(nullptr);
        isReturned = true;
        calculateFine();
    }
}

void Loan::calculateFine() {
    if (isReturned && returnDate > dueDate) {
        double daysOverdue = difftime(returnDate, dueDate) / (24.0 * 60.0 * 60.0);
        fineAmount = daysOverdue * 0.50; // $0.50 per day
    } else if (!isReturned) {
        std::time_t now = std::time(nullptr);
        if (now > dueDate) {
            double daysOverdue = difftime(now, dueDate) / (24.0 * 60.0 * 60.0);
            fineAmount = daysOverdue * 0.50;
        }
    }
}

int Loan::getLoanID() const {
    return loanID;
}

int Loan::getMemberID() const {
    return memberID;
}

int Loan::getItemID() const {
    return itemID;
}

std::time_t Loan::getBorrowDate() const {
    return borrowDate;
}

std::time_t Loan::getDueDate() const {
    return dueDate;
}

std::time_t Loan::getReturnDate() const {
    return returnDate;
}

bool Loan::getIsReturned() const {
    return isReturned;
}

double Loan::getFineAmount() const {
    return fineAmount;
}

bool Loan::isOverdue() const {
    if (isReturned) return false;
    std::time_t now = std::time(nullptr);
    return now > dueDate;
}

void Loan::printInfo() const {
    std::cout << "Loan ID: " << loanID << std::endl;
    std::cout << "Member ID: " << memberID << std::endl;
    std::cout << "Item ID: " << itemID << std::endl;
    
    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&borrowDate));
    std::cout << "Borrow Date: " << buffer << std::endl;
    
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&dueDate));
    std::cout << "Due Date: " << buffer << std::endl;
    
    if (isReturned) {
        std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&returnDate));
        std::cout << "Return Date: " << buffer << std::endl;
    }
    
    std::cout << "Status: " << (isReturned ? "Returned" : (isOverdue() ? "Overdue" : "Active")) << std::endl;
    if (fineAmount > 0) {
        std::cout << "Fine: $" << std::fixed << std::setprecision(2) << fineAmount << std::endl;
    }
}

