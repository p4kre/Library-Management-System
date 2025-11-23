#include "include/LibraryItem.h"
#include <iostream>

LibraryItem::LibraryItem() : _title(""), _author(""), _itemID(0) {}

LibraryItem::LibraryItem(const std::string& title, const std::string& author, int itemID) 
    : _title(title), _author(author), _itemID(itemID) {}

LibraryItem::LibraryItem(const LibraryItem& item) 
    : _title(item._title), _author(item._author), _itemID(item._itemID) {}

LibraryItem::~LibraryItem() {}

LibraryItem& LibraryItem::operator=(const LibraryItem& item) {
    if (this != &item) {
        _title = item._title;
        _author = item._author;
        _itemID = item._itemID;
    }
    return *this;
}

void LibraryItem::setTitle(const std::string& title) {
    _title = title;
}

void LibraryItem::setAuthor(const std::string& author) {
    _author = author;
}

void LibraryItem::setItemID(int itemID) {
    _itemID = itemID;
}

std::string LibraryItem::getTitle() const {
    return _title;
}

std::string LibraryItem::getAuthor() const {
    return _author;
}

int LibraryItem::getItemID() const {
    return _itemID;
}

void LibraryItem::printInfo() const {
    std::cout << "Title: " << _title << std::endl;
    std::cout << "Author: " << _author << std::endl;
    std::cout << "Item ID: " << _itemID << std::endl;
}

