#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "LibraryItem.h"

class Magazine : public LibraryItem {
 private: 
    int issueNumber;

 public:
    Magazine();
    Magazine(const std::string& title, const std::string& author, int itemID, int issueNumber);
    Magazine(const Magazine& magazine);
    virtual ~Magazine();
    
    Magazine& operator=(const Magazine& magazine);
    
    void setIssueNumber(int issueNumber);
    int getIssueNumber() const;

    void printInfo() const override;
};

#endif // MAGAZINE_H

