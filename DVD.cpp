#include "include/DVD.h"
#include <iostream>

DVD::DVD() : LibraryItem(), duration(0.0) {}

DVD::DVD(const std::string& title, const std::string& author, int itemID, double duration)
    : LibraryItem(title, author, itemID), duration(duration) {}

DVD::DVD(const DVD& dvd) 
    : LibraryItem(dvd), duration(dvd.duration) {}

DVD::~DVD() {}

DVD& DVD::operator=(const DVD& dvd) {
    if (this != &dvd) {
        LibraryItem::operator=(dvd);
        duration = dvd.duration;
    }
    return *this;
}

void DVD::setDuration(double duration) {
    this->duration = duration;
}

double DVD::getDuration() const {
    return duration;
}

void DVD::printInfo() const {
    LibraryItem::printInfo();
    std::cout << "Duration: " << duration << " minutes" << std::endl;
}

