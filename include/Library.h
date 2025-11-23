#ifndef LIBRARY_H
#define LIBRARY_H

#include "LibraryItem.h"
#include "Member.h"
#include "Loan.h"
#include <map>
#include <vector>
#include <string>

class Library {
 private: 
    std::map<int, LibraryItem*> items;
    std::map<int, Member*> members;
    std::vector<Loan*> loans;
    int nextLoanID;
    int nextItemID;
    int nextMemberID;

 public:
    Library();
    ~Library();

    // Item management
    void addItem(LibraryItem* item);
    void removeItem(int itemID);
    LibraryItem* findItem(int itemID) const;
    LibraryItem* findItemByTitle(const std::string& title) const;
    std::vector<LibraryItem*> searchItemsByTitle(const std::string& keyword) const;
    std::vector<LibraryItem*> searchItemsByAuthor(const std::string& keyword) const;
    std::vector<LibraryItem*> getAvailableItems() const;
    std::vector<LibraryItem*> getBorrowedItems() const;

    // Member management
    void addMember(Member* member);
    void removeMember(int memberID);
    Member* findMember(int memberID) const;
    Member* findMemberByName(const std::string& name) const;

    // Loan management
    bool borrowItem(int memberID, int itemID);
    bool returnItem(int memberID, int itemID);
    std::vector<Loan*> getMemberLoans(int memberID) const;
    std::vector<Loan*> getOverdueLoans() const;
    double calculateMemberFine(int memberID) const;

    // Display methods
    void printAllItems() const;
    void printAllMembers() const;
    void printAllLoans() const;
    void printOverdueItems() const;
    void printMemberInfo(int memberID) const;
    void printItemInfo(int itemID) const;

    // File I/O
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    // Statistics
    int getTotalItems() const;
    int getTotalMembers() const;
    int getTotalLoans() const;
    int getAvailableItemsCount() const;
};

#endif // LIBRARY_H

