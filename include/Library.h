// Header guard: Prevents multiple inclusions of this file
#ifndef LIBRARY_H
#define LIBRARY_H

// Include the Book class so Library can use Book objects
#include "Book.h"
// Include vector: A dynamic array that can grow/shrink automatically
#include <vector>
// Include string for std::string type
#include <string>
// Include optional: A type that can hold a value OR represent "no value"
// Useful when searching - either we find a book (has value) or we don't (no value)
#include <optional>

// Library class: Manages a collection of Book objects
class Library {
// Public section: Functions accessible from outside the class
public:
    // Constructor: Creates an empty Library
    // Called automatically when you create a Library object
    Library();
    
    // Destructor: Called automatically when Library object is destroyed
    // The ~ (tilde) indicates this is a destructor
    // Called when object goes out of scope (e.g., when main() ends)
    ~Library();
    
    // Disable copy constructor and assignment operator (RAII principle)
    // = delete means: "Don't allow copying Library objects"
    // This prevents accidentally creating copies, which could cause problems
    Library(const Library&) = delete;              // Can't copy construct
    Library& operator=(const Library&) = delete;    // Can't use assignment operator
    
    // Book management functions
    
    // Adds a book to the library collection
    // const Book& means: takes a reference to a Book (efficient, won't modify it)
    void addBook(const Book& book);
    
    // Removes a book from the library by its title
    // Returns true if book was found and removed, false if not found
    bool removeBook(const std::string& title);
    
    // Searches for a book by title
    // Returns std::optional<Book>: either the found book OR "no value" if not found
    // const at end means: this function won't modify the Library
    std::optional<Book> findBook(const std::string& title) const;
    
    // Displays all books in the library to the console
    // const at end means: this function won't modify the Library
    void listBooks() const;
    
    // Returns the number of books currently in the library
    // size_t is an unsigned integer type (can't be negative)
    size_t getBookCount() const;
    
    // File I/O functions
    
    // Loads books from a text file into the library
    // Returns true if successful, false if file couldn't be opened
    bool loadFromFile(const std::string& filename);
    
    // Saves all books in the library to a text file
    // Returns true if successful, false if file couldn't be created
    // const at end means: this function won't modify the Library
    bool saveToFile(const std::string& filename) const;
    
// Private section: Only accessible from within the Library class
private:
    // The collection of books - a vector (dynamic array) of Book objects
    // books_ is the name (underscore indicates it's a private member variable)
    std::vector<Book> books_;
};

// End of header guard
#endif
