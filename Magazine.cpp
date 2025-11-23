#include "include/Magazine.h"
#include <iostream>

Magazine::Magazine() : LibraryItem(), issueNumber(0) {}

Magazine::Magazine(const std::string& title, const std::string& author, int itemID, int issueNumber)
    : LibraryItem(title, author, itemID), issueNumber(issueNumber) {}

Magazine::Magazine(const Magazine& magazine) 
    : LibraryItem(magazine), issueNumber(magazine.issueNumber) {}

Magazine::~Magazine() {}

Magazine& Magazine::operator=(const Magazine& magazine) {
    if (this != &magazine) {
        LibraryItem::operator=(magazine);
        issueNumber = magazine.issueNumber;
    }
    return *this;
}

void Magazine::setIssueNumber(int issueNumber) {
    this->issueNumber = issueNumber;
}

int Magazine::getIssueNumber() const {
    return issueNumber;
}

void Magazine::printInfo() const {
    LibraryItem::printInfo();
    std::cout << "Issue Number: " << issueNumber << std::endl;
}

