#ifndef LOAN_H
#define LOAN_H

#include "LibraryItem.h"
#include "Member.h"
#include <string>
#include <ctime>

class Loan {
 private:
    int loanID;
    int memberID;
    int itemID;
    std::time_t borrowDate;
    std::time_t dueDate;
    std::time_t returnDate;
    bool isReturned;
    double fineAmount;

 public:
    Loan();
    Loan(int loanID, int memberID, int itemID, int daysToReturn = 14);
    ~Loan();
    
    void returnItem();
    void calculateFine();
    
    int getLoanID() const;
    int getMemberID() const;
    int getItemID() const;
    std::time_t getBorrowDate() const;
    std::time_t getDueDate() const;
    std::time_t getReturnDate() const;
    bool getIsReturned() const;
    double getFineAmount() const;
    bool isOverdue() const;
    
    void printInfo() const;
};

#endif // LOAN_H

