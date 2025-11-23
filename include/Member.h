#ifndef MEMBER_H
#define MEMBER_H

#include "LibraryItem.h"
#include <vector>
#include <string>

class Member {
 private:
    std::string name;
    int memberID;
    int maxLoans;
    std::vector<LibraryItem*> borrowedItems;

 public:
    Member();
    Member(const std::string& name, int memberID, int maxLoans);
    Member(const Member& member);
    ~Member();
    
    Member& operator=(const Member& member);
    
    void setName(const std::string& name);
    void setMemberID(int memberID);
    void setMaxLoans(int maxLoans);
    
    std::string getName() const;
    int getMemberID() const;
    int getMaxLoans() const;
    int getCurrentLoanCount() const;
    const std::vector<LibraryItem*>& getBorrowedItems() const;

    bool borrowItem(LibraryItem* item);
    bool returnItem(LibraryItem* item);
    void printInfo() const;
};

#endif // MEMBER_H

