// Include the Library class header file
#include "Library.h"
// Include file stream for reading/writing files (ifstream = input, ofstream = output)
#include <fstream>
// Include iostream for console input/output (cout, cin)
#include <iostream>
// Include string stream for parsing strings
#include <sstream>
// Include algorithm for useful functions like std::find_if
#include <algorithm>

// Constructor: Creates an empty Library
// The vector books_ is automatically initialized as empty (RAII principle)
Library::Library() {
    // Empty body - the vector is automatically initialized
}

// Destructor: Called automatically when Library object is destroyed
// RAII (Resource Acquisition Is Initialization): The vector automatically cleans up
// All Book objects in the vector are automatically destroyed
Library::~Library() {
    // No manual cleanup needed - vector handles it automatically
}

// Adds a book to the library collection
// const Book& means: takes a reference to a Book (efficient, won't modify it)
void Library::addBook(const Book& book) {
    // push_back adds the book to the end of the vector
    // The vector automatically grows to accommodate the new book
    books_.push_back(book);
}

// Removes a book from the library by its title
// Returns true if book was found and removed, false if not found
bool Library::removeBook(const std::string& title) {
    // std::find_if searches through the vector for a book matching the title
    // books_.begin() = start of vector, books_.end() = one past the end
    // [&title] is a lambda capture - it allows the lambda to use the 'title' variable
    // (const Book& book) is the lambda parameter - each book in the vector
    // The lambda returns true if the book's title matches the search title
    auto it = std::find_if(books_.begin(), books_.end(),
        [&title](const Book& book) {
            return book.getTitle() == title;  // Compare titles
        });
    
    // Check if we found a book (iterator not at end means we found it)
    if (it != books_.end()) {
        books_.erase(it);  // Remove the book at this position
        return true;       // Successfully removed
    }
    return false;  // Book not found, couldn't remove
}

// Searches for a book by title
// Returns std::optional<Book>: either the found book OR "no value" if not found
// const at end means: this function won't modify the Library
std::optional<Book> Library::findBook(const std::string& title) const {
    // Same search logic as removeBook - find the book with matching title
    auto it = std::find_if(books_.begin(), books_.end(),
        [&title](const Book& book) {
            return book.getTitle() == title;
        });
    
    // If we found the book (iterator not at end)
    if (it != books_.end()) {
        return *it;  // *it dereferences the iterator to get the Book object
    }
    // If not found, return std::nullopt (means "no value")
    return std::nullopt;
}

// Displays all books in the library
// const at end means: this function won't modify the Library
void Library::listBooks() const {
    // Check if the library is empty
    if (books_.empty()) {
        std::cout << "No books in the library.\n";
        return;  // Exit early if no books
    }
    
    // Print header
    std::cout << "\n=== Library Collection ===\n";
    
    // Loop through all books in the vector
    // size_t is an unsigned integer type (for array sizes)
    // ++i increments i before using it (slightly more efficient than i++)
    for (size_t i = 0; i < books_.size(); ++i) {
        // Print book number (i+1 because we want 1, 2, 3... not 0, 1, 2...)
        // books_[i] accesses the book at index i
        // toString() converts the book to a readable string
        std::cout << (i + 1) << ". " << books_[i].toString() << "\n";
    }
    std::cout << "\n";  // Print blank line at the end
}

// Returns the number of books in the library
// size_t is an unsigned integer type (can't be negative)
size_t Library::getBookCount() const {
    return books_.size();  // .size() returns the number of elements in the vector
}

// Loads books from a text file into the library
// Returns true if successful, false if file couldn't be opened
bool Library::loadFromFile(const std::string& filename) {
    // Create an input file stream and open the file
    std::ifstream file(filename);
    
    // Check if file was successfully opened
    if (!file.is_open()) {
        return false;  // File doesn't exist or couldn't be opened
    }
    
    std::string line;  // Variable to hold each line read from the file
    
    // Read the file line by line until there are no more lines
    // std::getline reads one line at a time into the 'line' variable
    while (std::getline(file, line)) {
        // Skip empty lines
        if (line.empty()) {
            continue;  // Go to next iteration of the loop
        }
        
        // File format: title|author|year (pipe-delimited)
        // Create an input string stream from the line to parse it
        std::istringstream iss(line);
        std::string title, author, yearStr;  // Variables to hold parsed values
        
        // Parse the line: split by '|' character
        // std::getline with delimiter '|' reads until it finds a pipe
        // Each call reads one field (title, then author, then year)
        if (std::getline(iss, title, '|') &&
            std::getline(iss, author, '|') &&
            std::getline(iss, yearStr, '|')) {
            
            // Try to convert the year string to an integer
            try {
                int year = std::stoi(yearStr);  // String to integer conversion
                
                // Create a Book object with the parsed data
                Book book(title, author, year);
                
                // Add the book to the library
                books_.push_back(book);
            } catch (const std::exception&) {
                // If conversion fails (invalid year), skip this line
                continue;  // Go to next line
            }
        }
    }
    
    // Close the file (good practice, though it closes automatically when file goes out of scope)
    file.close();
    return true;  // Successfully loaded
}

// Saves all books to a text file
// Returns true if successful, false if file couldn't be created
// const at end means: this function won't modify the Library
bool Library::saveToFile(const std::string& filename) const {
    // Create an output file stream and open/create the file
    std::ofstream file(filename);
    
    // Check if file was successfully opened/created
    if (!file.is_open()) {
        return false;  // Couldn't create/open file
    }
    
    // Loop through all books in the vector
    // const auto& means: automatically determine type, reference (efficient), won't modify
    // This is a range-based for loop (C++11 feature)
    for (const auto& book : books_) {
        // Write book data to file in format: title|author|year
        // << is the stream insertion operator (like cout, but writes to file)
        file << book.getTitle() << "|"
             << book.getAuthor() << "|"
             << book.getYear() << "\n";  // \n is newline character
    }
    
    // Close the file
    file.close();
    return true;  // Successfully saved
}
