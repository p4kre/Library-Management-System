#include "include/Library.h"
#include "include/Book.h"
#include "include/Magazine.h"
#include "include/DVD.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

Library::Library() : nextLoanID(1), nextItemID(1), nextMemberID(1) {}

Library::~Library() {
    // Delete all items
    for (auto& pair : items) {
        delete pair.second;
    }
    
    // Delete all members
    for (auto& pair : members) {
        delete pair.second;
    }
    
    // Delete all loans
    for (Loan* loan : loans) {
        delete loan;
    }
}

// Item management
void Library::addItem(LibraryItem* item) {
    if (item != nullptr) {
        int id = item->getItemID();
        if (id == 0) {
            id = nextItemID++;
            item->setItemID(id);
        }
        items[id] = item;
        if (id >= nextItemID) {
            nextItemID = id + 1;
        }
    }
}

void Library::removeItem(int itemID) {
    auto it = items.find(itemID);
    if (it != items.end()) {
        // Check if item is currently borrowed
        bool isBorrowed = false;
        for (const Loan* loan : loans) {
            if (!loan->getIsReturned() && loan->getItemID() == itemID) {
                isBorrowed = true;
                break;
            }
        }
        
        if (!isBorrowed) {
            delete it->second;
            items.erase(it);
        }
    }
}

LibraryItem* Library::findItem(int itemID) const {
    auto it = items.find(itemID);
    return (it != items.end()) ? it->second : nullptr;
}

LibraryItem* Library::findItemByTitle(const std::string& title) const {
    for (const auto& pair : items) {
        if (pair.second->getTitle() == title) {
            return pair.second;
        }
    }
    return nullptr;
}

std::vector<LibraryItem*> Library::searchItemsByTitle(const std::string& keyword) const {
    std::vector<LibraryItem*> results;
    std::string lowerKeyword = keyword;
    std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);
    
    for (const auto& pair : items) {
        std::string title = pair.second->getTitle();
        std::transform(title.begin(), title.end(), title.begin(), ::tolower);
        if (title.find(lowerKeyword) != std::string::npos) {
            results.push_back(pair.second);
        }
    }
    return results;
}

std::vector<LibraryItem*> Library::searchItemsByAuthor(const std::string& keyword) const {
    std::vector<LibraryItem*> results;
    std::string lowerKeyword = keyword;
    std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);
    
    for (const auto& pair : items) {
        std::string author = pair.second->getAuthor();
        std::transform(author.begin(), author.end(), author.begin(), ::tolower);
        if (author.find(lowerKeyword) != std::string::npos) {
            results.push_back(pair.second);
        }
    }
    return results;
}

std::vector<LibraryItem*> Library::getAvailableItems() const {
    std::vector<LibraryItem*> available;
    std::vector<int> borrowedIDs;
    
    // Get all currently borrowed item IDs
    for (const Loan* loan : loans) {
        if (!loan->getIsReturned()) {
            borrowedIDs.push_back(loan->getItemID());
        }
    }
    
    // Find items that are not borrowed
    for (const auto& pair : items) {
        bool isBorrowed = std::find(borrowedIDs.begin(), borrowedIDs.end(), pair.first) != borrowedIDs.end();
        if (!isBorrowed) {
            available.push_back(pair.second);
        }
    }
    
    return available;
}

std::vector<LibraryItem*> Library::getBorrowedItems() const {
    std::vector<LibraryItem*> borrowed;
    std::vector<int> borrowedIDs;
    
    // Get all currently borrowed item IDs
    for (const Loan* loan : loans) {
        if (!loan->getIsReturned()) {
            borrowedIDs.push_back(loan->getItemID());
        }
    }
    
    // Find items that are borrowed
    for (const auto& pair : items) {
        bool isBorrowed = std::find(borrowedIDs.begin(), borrowedIDs.end(), pair.first) != borrowedIDs.end();
        if (isBorrowed) {
            borrowed.push_back(pair.second);
        }
    }
    
    return borrowed;
}

// Member management
void Library::addMember(Member* member) {
    if (member != nullptr) {
        int id = member->getMemberID();
        if (id == 0) {
            id = nextMemberID++;
            member->setMemberID(id);
        }
        members[id] = member;
        if (id >= nextMemberID) {
            nextMemberID = id + 1;
        }
    }
}

void Library::removeMember(int memberID) {
    auto it = members.find(memberID);
    if (it != members.end()) {
        // Check if member has active loans
        bool hasActiveLoans = false;
        for (const Loan* loan : loans) {
            if (!loan->getIsReturned() && loan->getMemberID() == memberID) {
                hasActiveLoans = true;
                break;
            }
        }
        
        if (!hasActiveLoans) {
            delete it->second;
            members.erase(it);
        }
    }
}

Member* Library::findMember(int memberID) const {
    auto it = members.find(memberID);
    return (it != members.end()) ? it->second : nullptr;
}

Member* Library::findMemberByName(const std::string& name) const {
    for (const auto& pair : members) {
        if (pair.second->getName() == name) {
            return pair.second;
        }
    }
    return nullptr;
}

// Loan management
bool Library::borrowItem(int memberID, int itemID) {
    Member* member = findMember(memberID);
    LibraryItem* item = findItem(itemID);
    
    if (member == nullptr || item == nullptr) {
        return false;
    }
    
    // Check if item is already borrowed
    for (const Loan* loan : loans) {
        if (!loan->getIsReturned() && loan->getItemID() == itemID) {
            return false; // Item already borrowed
        }
    }
    
    // Check if member can borrow more items
    if (member->getCurrentLoanCount() >= member->getMaxLoans()) {
        return false; // Member has reached max loans
    }
    
    // Create loan
    Loan* loan = new Loan(nextLoanID++, memberID, itemID);
    loans.push_back(loan);
    
    // Add to member's borrowed items
    member->borrowItem(item);
    
    return true;
}

bool Library::returnItem(int memberID, int itemID) {
    Member* member = findMember(memberID);
    if (member == nullptr) {
        return false;
    }
    
    // Find active loan
    Loan* activeLoan = nullptr;
    for (Loan* loan : loans) {
        if (!loan->getIsReturned() && loan->getMemberID() == memberID && loan->getItemID() == itemID) {
            activeLoan = loan;
            break;
        }
    }
    
    if (activeLoan == nullptr) {
        return false; // No active loan found
    }
    
    // Return the item
    activeLoan->returnItem();
    member->returnItem(findItem(itemID));
    
    return true;
}

std::vector<Loan*> Library::getMemberLoans(int memberID) const {
    std::vector<Loan*> memberLoans;
    for (Loan* loan : loans) {
        if (loan->getMemberID() == memberID) {
            memberLoans.push_back(loan);
        }
    }
    return memberLoans;
}

std::vector<Loan*> Library::getOverdueLoans() const {
    std::vector<Loan*> overdue;
    for (Loan* loan : loans) {
        if (loan->isOverdue()) {
            overdue.push_back(loan);
        }
    }
    return overdue;
}

double Library::calculateMemberFine(int memberID) const {
    double totalFine = 0.0;
    std::vector<Loan*> memberLoans = getMemberLoans(memberID);
    
    for (Loan* loan : memberLoans) {
        loan->calculateFine();
        totalFine += loan->getFineAmount();
    }
    
    return totalFine;
}

// Display methods
void Library::printAllItems() const {
    std::cout << "\n=== All Library Items ===" << std::endl;
    if (items.empty()) {
        std::cout << "No items in library." << std::endl;
        return;
    }
    
    for (const auto& pair : items) {
        std::cout << "\n--- Item ID: " << pair.first << " ---" << std::endl;
        pair.second->printInfo();
        
        // Check if borrowed
        bool isBorrowed = false;
        for (const Loan* loan : loans) {
            if (!loan->getIsReturned() && loan->getItemID() == pair.first) {
                isBorrowed = true;
                std::cout << "Status: BORROWED" << std::endl;
                break;
            }
        }
        if (!isBorrowed) {
            std::cout << "Status: AVAILABLE" << std::endl;
        }
    }
    std::cout << std::endl;
}

void Library::printAllMembers() const {
    std::cout << "\n=== All Members ===" << std::endl;
    if (members.empty()) {
        std::cout << "No members registered." << std::endl;
        return;
    }
    
    for (const auto& pair : members) {
        std::cout << "\n--- Member ID: " << pair.first << " ---" << std::endl;
        pair.second->printInfo();
    }
    std::cout << std::endl;
}

void Library::printAllLoans() const {
    std::cout << "\n=== All Loans ===" << std::endl;
    if (loans.empty()) {
        std::cout << "No loans recorded." << std::endl;
        return;
    }
    
    for (const Loan* loan : loans) {
        std::cout << "\n---" << std::endl;
        loan->printInfo();
    }
    std::cout << std::endl;
}

void Library::printOverdueItems() const {
    std::cout << "\n=== Overdue Items ===" << std::endl;
    std::vector<Loan*> overdue = getOverdueLoans();
    
    if (overdue.empty()) {
        std::cout << "No overdue items." << std::endl;
        return;
    }
    
    for (Loan* loan : overdue) {
        std::cout << "\n---" << std::endl;
        loan->printInfo();
        LibraryItem* item = findItem(loan->getItemID());
        if (item != nullptr) {
            std::cout << "Item Details:" << std::endl;
            item->printInfo();
        }
    }
    std::cout << std::endl;
}

void Library::printMemberInfo(int memberID) const {
    Member* member = findMember(memberID);
    if (member == nullptr) {
        std::cout << "Member not found." << std::endl;
        return;
    }
    
    member->printInfo();
    std::vector<Loan*> memberLoans = getMemberLoans(memberID);
    
    if (!memberLoans.empty()) {
        std::cout << "\nLoan History:" << std::endl;
        for (Loan* loan : memberLoans) {
            std::cout << "\n---" << std::endl;
            loan->printInfo();
        }
    }
    
    double fine = calculateMemberFine(memberID);
    if (fine > 0) {
        std::cout << "\nTotal Fine: $" << std::fixed << std::setprecision(2) << fine << std::endl;
    }
}

void Library::printItemInfo(int itemID) const {
    LibraryItem* item = findItem(itemID);
    if (item == nullptr) {
        std::cout << "Item not found." << std::endl;
        return;
    }
    
    item->printInfo();
    
    // Check loan status
    for (const Loan* loan : loans) {
        if (loan->getItemID() == itemID) {
            std::cout << "\nLoan Information:" << std::endl;
            loan->printInfo();
            if (!loan->getIsReturned()) {
                Member* member = findMember(loan->getMemberID());
                if (member != nullptr) {
                    std::cout << "Borrowed by: " << member->getName() << " (ID: " << member->getMemberID() << ")" << std::endl;
                }
            }
            break;
        }
    }
}

// File I/O (simplified version - saves basic info)
void Library::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing." << std::endl;
        return;
    }
    
    // Save items count
    file << "ITEMS " << items.size() << std::endl;
    for (const auto& pair : items) {
        file << "ITEM " << pair.first << " " << pair.second->getTitle() 
             << " " << pair.second->getAuthor() << std::endl;
    }
    
    // Save members count
    file << "MEMBERS " << members.size() << std::endl;
    for (const auto& pair : members) {
        file << "MEMBER " << pair.first << " " << pair.second->getName() 
             << " " << pair.second->getMaxLoans() << std::endl;
    }
    
    // Save loans count
    file << "LOANS " << loans.size() << std::endl;
    for (const Loan* loan : loans) {
        file << "LOAN " << loan->getLoanID() << " " << loan->getMemberID() 
             << " " << loan->getItemID() << " " << loan->getIsReturned() << std::endl;
    }
    
    file.close();
    std::cout << "Data saved to " << filename << std::endl;
}

void Library::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for reading." << std::endl;
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string type;
        iss >> type;
        
        if (type == "ITEM") {
            int id;
            std::string title, author;
            iss >> id;
            std::getline(iss, title);
            std::getline(iss, author);
            // Simplified - would need to determine item type in real implementation
        } else if (type == "MEMBER") {
            int id, maxLoans;
            std::string name;
            iss >> id >> name >> maxLoans;
            Member* member = new Member(name, id, maxLoans);
            addMember(member);
        }
        // Loan loading would be more complex
    }
    
    file.close();
    std::cout << "Data loaded from " << filename << std::endl;
}

// Statistics
int Library::getTotalItems() const {
    return items.size();
}

int Library::getTotalMembers() const {
    return members.size();
}

int Library::getTotalLoans() const {
    return loans.size();
}

int Library::getAvailableItemsCount() const {
    return getAvailableItems().size();
}
