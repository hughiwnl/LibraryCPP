// Include the Library class header file so we can use Library objects
#include "Library.h"
// Include iostream for console input/output (cout for output, cin for input)
#include <iostream>
// Include string for std::string type
#include <string>
// Include limits for std::numeric_limits (used to clear input buffer)
#include <limits>

// Function: Displays the menu options to the user
void printMenu() {
    // std::cout is the standard output stream (prints to console)
    // << is the stream insertion operator (sends data to cout)
    // \n is a newline character (moves to next line)
    std::cout << "\n=== Personal Library Manager ===\n";
    std::cout << "1. Add a book\n";
    std::cout << "2. Remove a book\n";
    std::cout << "3. Find a book\n";
    std::cout << "4. List all books\n";
    std::cout << "5. Exit\n";
    std::cout << "Enter your choice: ";
}

// Function: Clears any leftover characters in the input buffer
// This is needed after using std::cin >> because it leaves the newline character
void clearInputBuffer() {
    // ignore() skips characters in the input stream
    // numeric_limits<streamsize>::max() = maximum number of characters to skip
    // '\n' = stop when we find a newline character
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Function: Gets an integer from the user
int getIntInput() {
    int value;              // Variable to store the integer
    std::cin >> value;      // >> is extraction operator (reads from cin into value)
    clearInputBuffer();     // Clear the newline left in the buffer
    return value;           // Return the integer value
}

// Function: Gets a string (line of text) from the user
std::string getStringInput() {
    std::string input;                    // Variable to store the string
    std::getline(std::cin, input);       // Read entire line (including spaces)
    return input;                         // Return the string
}

// Function: Handles adding a new book to the library
// Library& means: reference to Library (allows modifying the original library)
void addBook(Library& library) {
    // Declare variables to store user input
    std::string title, author;  // Strings for title and author
    int year;                   // Integer for publication year
    
    // Prompt user and get book title
    std::cout << "Enter book title: ";
    title = getStringInput();  // Read the entire line (may contain spaces)
    
    // Prompt user and get author name
    std::cout << "Enter author name: ";
    author = getStringInput();
    
    // Prompt user and get publication year
    std::cout << "Enter publication year: ";
    year = getIntInput();  // Read an integer
    
    // Create a Book object with the user's input
    Book book(title, author, year);
    
    // Add the book to the library
    library.addBook(book);
    
    // Confirm success to the user
    std::cout << "Book added successfully!\n";
}

// Function: Handles removing a book from the library
void removeBook(Library& library) {
    std::string title;  // Variable to store the title to remove
    
    // Prompt user for the book title
    std::cout << "Enter the title of the book to remove: ";
    title = getStringInput();
    
    // Try to remove the book (returns true if found and removed)
    if (library.removeBook(title)) {
        std::cout << "Book removed successfully!\n";
    } else {
        // Book wasn't found
        std::cout << "Book not found in the library.\n";
    }
}

// Function: Handles finding a book in the library
// const Library& means: reference to Library that won't be modified
void findBook(const Library& library) {
    std::string title;  // Variable to store the title to search for
    
    // Prompt user for the book title
    std::cout << "Enter the title of the book to find: ";
    title = getStringInput();
    
    // Search for the book (returns std::optional<Book>)
    auto book = library.findBook(title);
    
    // Check if a book was found (has_value() returns true if optional has a value)
    if (book.has_value()) {
        // Book found - display it
        // .value() gets the actual Book object from the optional
        // .toString() converts it to a readable string
        std::cout << "Found: " << book.value().toString() << "\n";
    } else {
        // Book not found
        std::cout << "Book not found in the library.\n";
    }
}

// Main function: Entry point of the program
// int main() is required - the operating system calls this function when program starts
int main() {
    // Define the filename for saving/loading books
    // const means this variable cannot be changed after initialization
    const std::string filename = "library.txt";
    
    // Create a Library object (starts empty)
    // Constructor is called automatically here
    Library library;
    
    // Load books from file at program start
    // loadFromFile returns true if successful, false if file doesn't exist
    if (library.loadFromFile(filename)) {
        // File was found and loaded successfully
        std::cout << "Library loaded from " << filename << "\n";
        std::cout << "Found " << library.getBookCount() << " book(s).\n";
    } else {
        // File doesn't exist yet - start with empty library
        std::cout << "No existing library file found. Starting with empty library.\n";
    }
    
    // Variables for the main program loop
    int choice;           // Stores user's menu choice (1-5)
    bool running = true; // Controls whether the program should keep running
    
    // Main program loop - continues until user chooses to exit
    while (running) {
        printMenu();           // Display the menu
        std::cin >> choice;    // Read user's choice (integer)
        clearInputBuffer();    // Clear the newline left in buffer
        
        // Switch statement: Executes different code based on user's choice
        switch (choice) {
            case 1:  // User chose "Add a book"
                addBook(library);  // Call function to add a book
                break;             // Exit the switch statement
                
            case 2:  // User chose "Remove a book"
                removeBook(library);
                break;
                
            case 3:  // User chose "Find a book"
                findBook(library);
                break;
                
            case 4:  // User chose "List all books"
                library.listBooks();  // Call Library's listBooks method
                break;
                
            case 5:  // User chose "Exit"
                running = false;  // Set flag to false, which will exit the loop
                break;
                
            default:  // User entered an invalid choice (not 1-5)
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    }
    
    // Save books to file on program exit
    // saveToFile returns true if successful, false if there was an error
    if (library.saveToFile(filename)) {
        std::cout << "Library saved to " << filename << "\n";
    } else {
        std::cout << "Error: Could not save library to file.\n";
    }
    
    // Final message to user
    std::cout << "Thank you for using Personal Library Manager!\n";
    
    // Return 0 indicates successful program execution
    // Non-zero values typically indicate an error
    // Destructor is called automatically here when library goes out of scope
    return 0;
}
