#ifndef DVD_H
#define DVD_H

#include "LibraryItem.h"

class DVD : public LibraryItem {
 private:
    double duration;

 public:
    DVD();
    DVD(const std::string& title, const std::string& author, int itemID, double duration);
    DVD(const DVD& dvd);
    virtual ~DVD();
    
    DVD& operator=(const DVD& dvd);
    
    void setDuration(double duration);
    double getDuration() const;

    void printInfo() const override;
};

#endif // DVD_H

