#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H

#include <string>
#include <iostream>

class LibraryItem{
 private:
    std::string _title;
    std::string _author;
    int _itemID;

 public:
    LibraryItem();
    LibraryItem(const std::string& title, const std::string& author, int itemID);
    LibraryItem(const LibraryItem& item);
    virtual ~LibraryItem();
    
    // Assignment operator
    LibraryItem& operator=(const LibraryItem& item);
    
    // Setters
    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setItemID(int itemID);
    
    // Getters
    std::string getTitle() const;
    std::string getAuthor() const;
    int getItemID() const;

    virtual void printInfo() const;
};

#endif // LIBRARYITEM_H

