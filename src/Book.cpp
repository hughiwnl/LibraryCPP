// Include the Book class header file to use its definition
#include "Book.h"
// Include string stream library for converting data to strings
#include <sstream>

// Default constructor implementation
// The colon (:) starts an "initialization list" - sets member variables before the function body
// This is more efficient than assigning values inside the function body
Book::Book() : title_(""), author_(""), year_(0) {
    // Empty body - all initialization done in the initialization list above
    // title_ is set to empty string "", author_ to "", year_ to 0
}

// Parameterized constructor implementation
// Takes three parameters and initializes the member variables with them
// const std::string& means: the INPUT string (parameter) won't be modified by this function
// The & means it's a reference (efficient - doesn't copy the string)
Book::Book(const std::string& title, const std::string& author, int year)
    : title_(title), author_(author), year_(year) {
    // Empty body - all initialization done in the initialization list above
    // title_ gets the value of title parameter, author_ gets author, year_ gets year
}

// Getter function: Returns the title of the book
// const at the end means this function promises not to modify the Book object
std::string Book::getTitle() const {
    return title_;  // Return the private member variable title_
}

// Getter function: Returns the author of the book
std::string Book::getAuthor() const {
    return author_; // Return the private member variable author_
}

// Getter function: Returns the publication year
int Book::getYear() const {
    return year_;   // Return the private member variable year_
}

// Setter function: Changes the book's title
// Takes a const reference to a string (won't modify the input, efficient)
void Book::setTitle(const std::string& title) {
    title_ = title;  // Assign the parameter value to the member variable
}

// Setter function: Changes the book's author
void Book::setAuthor(const std::string& author) {
    author_ = author; // Assign the parameter value to the member variable
}

// Setter function: Changes the publication year
void Book::setYear(int year) {
    year_ = year;     // Assign the parameter value to the member variable
}

// Utility function: Converts book data into a formatted string
// Example output: "The Great Gatsby" by F. Scott Fitzgerald (1925)
std::string Book::toString() const {
    // Create an output string stream object (like cout but writes to a string)
    std::ostringstream oss;
    
    // Use the stream insertion operator (<<) to build the string
    // Similar to std::cout, but instead of printing, it builds a string
    oss << "\"" << title_ << "\" by " << author_ << " (" << year_ << ")";
    
    // Convert the string stream to a regular string and return it
    return oss.str();  // .str() extracts the string from the stream
}
