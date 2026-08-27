#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

class Book {
private:
    std::string title;
    std::string author;
    int pages;
    int id;
    bool isBorrowed;

public:
    // Constructor to initialize the object
    Book(std::string t, std::string a, int p, int i, bool b) {
        title = t;
        author = a;
        pages = p;
        id = i;
        isBorrowed = b;
    }
    // Getter methods
    int getId() { return id; }
    
    // Core Functions
    void borrowBook() {
        if (isBorrowed == false) {
            isBorrowed = true; 
            std::cout << "Successfully borrowed: " << title << "\n";
        } else {
            std::cout << "Sorry, this book is currently unavailable.\n";
        }
    }
    void returnBook() {
        isBorrowed = false; // Update the status to show it is back in the library
        std::cout << "Successfully returned: " << title << "\n";
    }
    void displayInfo() {
        std::cout << "ID: " << id << " | " << title << " by " << author 
                  << " | Status: " << (isBorrowed ? "Borrowed" : "Available") << "\n";
    }
};

int main() {
    std::vector<Book> library;
    
    // 1. Open the file
    std::ifstream file("resources/bookData.txt"); // Use the correct file input stream class
    std::string line;

    if (file.is_open()) {
        // 2. Read line by line
        while (std::getline(file, line)) {
            std::stringstream ss(line); // Use stringstream to break apart the line
            
            std::string t, a, tempPages, tempId, tempStatus;
            
            // 3. Extract data separated by commas
            std::getline(ss, t, ',');
            std::getline(ss, a, ',');
            std::getline(ss, tempPages, ',');
            std::getline(ss, tempId, ',');
            std::getline(ss, tempStatus, ',');

            // 4. Convert strings to integers and booleans
            int p = std::stoi(tempPages); 
            int i = std::stoi(tempId); 
            bool b = (tempStatus == "1");       // Assuming 1 means borrowed

            // 5. Create a Book object and add it to the vector
            Book newBook(t, a, p, i, b);
            library.push_back(newBook); 
        }
        file.close();
    } else {
        std::cout << "Error: Cannot open file.\n";
        return 1;
    }

    // 6. Interactive Menu
    int choice;
    while (true) {
        std::cout << "\n--- Library Menu ---\n";
        std::cout << "1. View All Books\n2. Borrow a Book\n3. Return a Book\n4. Quit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            // Loop through the vector and display each book
            for (int j = 0; j < library.size(); j++) {
                library[j].displayInfo(); 
            }
        } 
        else if (choice == 2) {
            int searchId;
            std::cout << "Enter the ID of the book to borrow: ";
            std::cin >> searchId;
            
            // Search for the book by ID
            for (int j = 0; j < library.size(); j++) {
                if (library[j].getId() == searchId) {
                    library[j].borrowBook(); 
                    break; // Stop searching once we find the book
                }
            }
        }
        else if (choice == 3) {
            int searchId;
            std::cout << "Enter the ID of the book to return: ";
            std::cin >> searchId;
            
            for (int j = 0; j < library.size(); j++) {
                if (library[j].getId() == searchId) {
                    library[j].returnBook(); // Call the method to return the book
                    break;
                }
            }
        }
        else if (choice == 4) {
            std::cout << "Goodbye!\n";
            break; // Keyword to exit the while loop
        }
    }    std::ifstream bookFile("resources/bookData.txt");

    return 0;
}