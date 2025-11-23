#ifndef BOOK_H
#define BOOK_H

#include "LibraryItem.h"
#include <string>

class Book : public LibraryItem {
 private: 
    std::string genre;
    int pageCount;

 public:
    Book();
    Book(const std::string& title, const std::string& author, int itemID, 
         const std::string& genre, int pageCount);
    Book(const Book& book);
    virtual ~Book();
    
    Book& operator=(const Book& book);
    
    void setGenre(const std::string& genre);
    void setPageCount(int pageCount);
    
    std::string getGenre() const;
    int getPageCount() const;

    void printInfo() const override;
};

#endif // BOOK_H

