#include <iostream>
#include <string>
#include <limits>
#include "include/LibraryItem.h"
#include "include/Book.h"
#include "include/Magazine.h"
#include "include/DVD.h"
#include "include/Member.h"
#include "include/Library.h"

using namespace std;

void printMenu() {
    cout << "\n========== Library Management System ==========" << endl;
    cout << "1.  Add Item (Book/Magazine/DVD)" << endl;
    cout << "2.  Remove Item" << endl;
    cout << "3.  Add Member" << endl;
    cout << "4.  Remove Member" << endl;
    cout << "5.  Borrow Item" << endl;
    cout << "6.  Return Item" << endl;
    cout << "7.  Search Items by Title" << endl;
    cout << "8.  Search Items by Author" << endl;
    cout << "9.  View All Items" << endl;
    cout << "10. View All Members" << endl;
    cout << "11. View All Loans" << endl;
    cout << "12. View Overdue Items" << endl;
    cout << "13. View Member Information" << endl;
    cout << "14. View Item Information" << endl;
    cout << "15. View Available Items" << endl;
    cout << "16. View Statistics" << endl;
    cout << "17. Save to File" << endl;
    cout << "18. Load from File" << endl;
    cout << "0.  Exit" << endl;
    cout << "===============================================" << endl;
    cout << "Enter your choice: ";
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getIntInput() {
    int value;
    while (!(cin >> value)) {
        cout << "Invalid input. Please enter a number: ";
        clearInput();
    }
    return value;
}

string getStringInput() {
    string input;
    clearInput();
    getline(cin, input);
    return input;
}

void addItemMenu(Library& library) {
    cout << "\n--- Add Item ---" << endl;
    cout << "1. Book" << endl;
    cout << "2. Magazine" << endl;
    cout << "3. DVD" << endl;
    cout << "Choice: ";
    int type = getIntInput();
    
    cout << "Title: ";
    string title = getStringInput();
    cout << "Author: ";
    string author = getStringInput();
    
    LibraryItem* item = nullptr;
    
    switch (type) {
        case 1: {
            cout << "Genre: ";
            string genre = getStringInput();
            cout << "Page Count: ";
            int pages = getIntInput();
            item = new Book(title, author, 0, genre, pages);
            break;
        }
        case 2: {
            cout << "Issue Number: ";
            int issue = getIntInput();
            item = new Magazine(title, author, 0, issue);
            break;
        }
        case 3: {
            cout << "Duration (minutes): ";
            double duration = getIntInput();
            item = new DVD(title, author, 0, duration);
            break;
        }
        default:
            cout << "Invalid choice." << endl;
            return;
    }
    
    library.addItem(item);
    cout << "Item added successfully!" << endl;
}

void addMemberMenu(Library& library) {
    cout << "\n--- Add Member ---" << endl;
    cout << "Name: ";
    string name = getStringInput();
    cout << "Max Loans: ";
    int maxLoans = getIntInput();
    
    Member* member = new Member(name, 0, maxLoans);
    library.addMember(member);
    cout << "Member added successfully! Member ID: " << member->getMemberID() << endl;
}

int main() {
    Library library;
    
    // Add some sample data
    library.addItem(new Book("The Great Gatsby", "F. Scott Fitzgerald", 1, "Fiction", 180));
    library.addItem(new Magazine("National Geographic", "National Geographic", 2, 123456));
    library.addItem(new DVD("The Godfather", "Francis Ford Coppola", 3, 175));
    library.addMember(new Member("John Doe", 1, 3));
    library.addMember(new Member("Jane Smith", 2, 2));
    
    int choice;
    do {
        printMenu();
        choice = getIntInput();
        clearInput();
        
        switch (choice) {
            case 1: {
                addItemMenu(library);
                break;
            }
            case 2: {
                cout << "\n--- Remove Item ---" << endl;
                cout << "Item ID: ";
                int id = getIntInput();
                library.removeItem(id);
                cout << "Item removed (if it existed and wasn't borrowed)." << endl;
                break;
            }
            case 3: {
                addMemberMenu(library);
                break;
            }
            case 4: {
                cout << "\n--- Remove Member ---" << endl;
                cout << "Member ID: ";
                int id = getIntInput();
                library.removeMember(id);
                cout << "Member removed (if existed and had no active loans)." << endl;
                break;
            }
            case 5: {
                cout << "\n--- Borrow Item ---" << endl;
                cout << "Member ID: ";
                int memberID = getIntInput();
                cout << "Item ID: ";
                int itemID = getIntInput();
                if (library.borrowItem(memberID, itemID)) {
                    cout << "Item borrowed successfully!" << endl;
                } else {
                    cout << "Failed to borrow item. Check if member/item exists, item is available, and member hasn't reached max loans." << endl;
                }
                break;
            }
            case 6: {
                cout << "\n--- Return Item ---" << endl;
                cout << "Member ID: ";
                int memberID = getIntInput();
                cout << "Item ID: ";
                int itemID = getIntInput();
                if (library.returnItem(memberID, itemID)) {
                    cout << "Item returned successfully!" << endl;
                } else {
                    cout << "Failed to return item." << endl;
                }
                break;
            }
            case 7: {
                cout << "\n--- Search Items by Title ---" << endl;
                cout << "Enter keyword: ";
                string keyword = getStringInput();
                vector<LibraryItem*> results = library.searchItemsByTitle(keyword);
                if (results.empty()) {
                    cout << "No items found." << endl;
                } else {
                    cout << "\nFound " << results.size() << " item(s):" << endl;
                    for (LibraryItem* item : results) {
                        item->printInfo();
                        cout << endl;
                    }
                }
                break;
            }
            case 8: {
                cout << "\n--- Search Items by Author ---" << endl;
                cout << "Enter keyword: ";
                string keyword = getStringInput();
                vector<LibraryItem*> results = library.searchItemsByAuthor(keyword);
                if (results.empty()) {
                    cout << "No items found." << endl;
                } else {
                    cout << "\nFound " << results.size() << " item(s):" << endl;
                    for (LibraryItem* item : results) {
                        item->printInfo();
                        cout << endl;
                    }
                }
                break;
            }
            case 9: {
                library.printAllItems();
                break;
            }
            case 10: {
                library.printAllMembers();
                break;
            }
            case 11: {
                library.printAllLoans();
                break;
            }
            case 12: {
                library.printOverdueItems();
                break;
            }
            case 13: {
                cout << "\n--- Member Information ---" << endl;
                cout << "Member ID: ";
                int id = getIntInput();
                library.printMemberInfo(id);
                break;
            }
            case 14: {
                cout << "\n--- Item Information ---" << endl;
                cout << "Item ID: ";
                int id = getIntInput();
                library.printItemInfo(id);
                break;
            }
            case 15: {
                cout << "\n--- Available Items ---" << endl;
                vector<LibraryItem*> available = library.getAvailableItems();
                if (available.empty()) {
                    cout << "No items available." << endl;
                } else {
                    cout << "Available items (" << available.size() << "):" << endl;
                    for (LibraryItem* item : available) {
                        item->printInfo();
                        cout << endl;
                    }
                }
                break;
            }
            case 16: {
                cout << "\n--- Library Statistics ---" << endl;
                cout << "Total Items: " << library.getTotalItems() << endl;
                cout << "Available Items: " << library.getAvailableItemsCount() << endl;
                cout << "Total Members: " << library.getTotalMembers() << endl;
                cout << "Total Loans: " << library.getTotalLoans() << endl;
                break;
            }
            case 17: {
                cout << "\n--- Save to File ---" << endl;
                cout << "Filename: ";
                string filename = getStringInput();
                library.saveToFile(filename);
                break;
            }
            case 18: {
                cout << "\n--- Load from File ---" << endl;
                cout << "Filename: ";
                string filename = getStringInput();
                library.loadFromFile(filename);
                break;
            }
            case 0: {
                cout << "Exiting..." << endl;
                break;
            }
            default: {
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        }
        
        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}
