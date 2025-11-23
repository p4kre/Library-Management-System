#include "include/Member.h"
#include <iostream>
#include <algorithm>

Member::Member() : name("Unknown"), memberID(0), maxLoans(0) {}

Member::Member(const std::string& name, int memberID, int maxLoans) 
    : name(name), memberID(memberID), maxLoans(maxLoans) {}

Member::Member(const Member& member) 
    : name(member.name), memberID(member.memberID), maxLoans(member.maxLoans), 
      borrowedItems(member.borrowedItems) {}

Member::~Member() {
    // Note: We don't delete the LibraryItem pointers here
    // because the Member class doesn't own them - they're managed elsewhere
}

Member& Member::operator=(const Member& member) {
    if (this != &member) {
        name = member.name;
        memberID = member.memberID;
        maxLoans = member.maxLoans;
        borrowedItems = member.borrowedItems;
    }
    return *this;
}

void Member::setName(const std::string& name) {
    this->name = name;
}

void Member::setMemberID(int memberID) {
    this->memberID = memberID;
}

void Member::setMaxLoans(int maxLoans) {
    this->maxLoans = maxLoans;
}

std::string Member::getName() const {
    return name;
}

int Member::getMemberID() const {
    return memberID;
}

int Member::getMaxLoans() const {
    return maxLoans;
}

int Member::getCurrentLoanCount() const {
    return borrowedItems.size();
}

const std::vector<LibraryItem*>& Member::getBorrowedItems() const {
    return borrowedItems;
}

bool Member::borrowItem(LibraryItem* item) {
    if (item == nullptr) {
        return false;
    }
    
    if (borrowedItems.size() < static_cast<size_t>(maxLoans)) {
        borrowedItems.push_back(item);
        return true;
    }
    return false;
}

bool Member::returnItem(LibraryItem* item) {
    if (item == nullptr) {
        return false;
    }
    
    auto it = std::find(borrowedItems.begin(), borrowedItems.end(), item);
    if (it != borrowedItems.end()) {
        borrowedItems.erase(it);
        return true;
    }
    return false;
}

void Member::printInfo() const {
    std::cout << "Name: " << name << std::endl;
    std::cout << "Member ID: " << memberID << std::endl;
    std::cout << "Max Loans: " << maxLoans << std::endl;
    std::cout << "Current Loan Count: " << borrowedItems.size() << std::endl;
    std::cout << "Borrowed Items: " << std::endl;
    for (size_t i = 0; i < borrowedItems.size(); ++i) {
        if (borrowedItems[i] != nullptr) {
            std::cout << "  [" << (i + 1) << "] ";
            borrowedItems[i]->printInfo();
        }
    }
}
