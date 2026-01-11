/*
 * ============================================================================
 * File: include/Book.h
 * Purpose: Book structure definition for Library Management System
 * 
 * Contains: Book data structure with all required fields
 * - Book ID (unique identifier, used as BST key)
 * - Title, Author, ISBN
 * - Quantity (total copies owned)
 * - Available Count (copies currently available for borrowing)
 * ============================================================================
 */

#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>


using namespace std;

/**
 * Book Structure
 * Stores all information about a book in the library
 */
struct Book {
    int bookId;              // Unique identifier (BST key)
    string title;            // Book title
    string author;           // Author name
    string isbn;             // ISBN number
    int quantity;            // Total number of copies
    int availableCount;      // Number of copies available for borrowing
    
    // Default constructor
    Book() : bookId(0), title(""), author(""), isbn(""), 
             quantity(0), availableCount(0) {}
    
    // Parameterized constructor
    Book(int id, string t, string a, string i, int q) 
        : bookId(id), title(t), author(a), isbn(i), 
          quantity(q), availableCount(q) {}
    
    /**
     * Display book information in formatted manner
     */
    void display() const {
        cout << "\n╔════════════════════════════════════════════════════════════╗\n";
        cout << "  Book ID       : " << bookId << "\n";
        cout << "  Title         : " << title << "\n";
        cout << "  Author        : " << author << "\n";
        cout << "  ISBN          : " << isbn << "\n";
        cout << "  Total Copies  : " << quantity << "\n";
        cout << "  Available     : " << availableCount << "\n";
        cout << "╚════════════════════════════════════════════════════════════╝\n";
    }
    
    /**
     * Check if book is available for borrowing
     * @return true if at least one copy is available
     */
    bool isAvailable() const {
        return availableCount > 0;
    }
    
    /**
     * Borrow a book (decrease available count)
     * @return true if successful, false if no copies available
     */
    bool borrowBook() {
        if (availableCount > 0) {
            availableCount--;
            return true;
        }
        return false;
    }
    
    /**
     * Return a book (increase available count)
     * @return true if successful, false if already at maximum
     */
    bool returnBook() {
        if (availableCount < quantity) {
            availableCount++;
            return true;
        }
        return false;
    }
    
    /**
     * Convert book to CSV format for file storage
     * Format: bookId,title,author,isbn,quantity,availableCount
     */
    string toCSV() const {
        return to_string(bookId) + "," + title + "," + author + "," + 
               isbn + "," + to_string(quantity) + "," + to_string(availableCount);
    }
};

#endif // BOOK_H