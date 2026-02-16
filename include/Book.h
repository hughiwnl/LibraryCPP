// Header guard: Prevents this file from being included multiple times
// If BOOK_H is not defined, define it. Otherwise, skip everything until #endif
#ifndef BOOK_H
#define BOOK_H

// Include the standard string library so we can use std::string
#include <string>

// Define a Book class - a blueprint for creating Book objects
class Book {
// Public section: These members can be accessed from outside the class
public:
    // Default constructor: Creates a Book with no information
    // Called when you write: Book book;
    Book();
    
    // Parameterized constructor: Creates a Book with given title, author, and year
    // Called when you write: Book book("Title", "Author", 2023);
    // const std::string& means: the INPUT string (parameter) won't be modified by this function
    // The & means it's a reference (efficient - doesn't copy the string)
    // Note: This const only protects the INPUT parameter, not the Book object itself
    // The setters below CAN modify the Book object's internal data (title_, author_, year_)
    Book(const std::string& title, const std::string& author, int year);
    
    // Getters: Functions that return the values of private member variables
    // const at the end means: this function won't modify the Book object
    std::string getTitle() const;  // Returns the book's title
    std::string getAuthor() const; // Returns the book's author
    int getYear() const;           // Returns the publication year
    
    // Setters: Functions that allow changing private member variables
    void setTitle(const std::string& title);  // Changes the book's title
    void setAuthor(const std::string& author); // Changes the book's author
    void setYear(int year);                     // Changes the publication year
    
    // Utility methods: Helper functions for the class
    // Converts the book information into a readable string format
    std::string toString() const;
    
// Private section: These members can ONLY be accessed from within the class
// This is called "encapsulation" - protecting data from outside access
private:
    std::string title_;  // Stores the book's title (underscore indicates private member)
    std::string author_; // Stores the book's author
    int year_;           // Stores the publication year
};

// End of header guard - closes the #ifndef block
#endif
