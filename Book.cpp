#include "include/Book.h"
#include <iostream>

Book::Book() : LibraryItem(), genre(""), pageCount(0) {}

Book::Book(const std::string& title, const std::string& author, int itemID, 
           const std::string& genre, int pageCount)
    : LibraryItem(title, author, itemID), genre(genre), pageCount(pageCount) {}

Book::Book(const Book& book) 
    : LibraryItem(book), genre(book.genre), pageCount(book.pageCount) {}

Book::~Book() {}

Book& Book::operator=(const Book& book) {
    if (this != &book) {
        LibraryItem::operator=(book);
        genre = book.genre;
        pageCount = book.pageCount;
    }
    return *this;
}

void Book::setGenre(const std::string& genre) {
    this->genre = genre;
}

void Book::setPageCount(int pageCount) {
    this->pageCount = pageCount;
}

std::string Book::getGenre() const {
    return genre;
}

int Book::getPageCount() const {
    return pageCount;
}

void Book::printInfo() const {
    LibraryItem::printInfo();
    std::cout << "Genre: " << genre << std::endl;
    std::cout << "Page Count: " << pageCount << std::endl;
}

