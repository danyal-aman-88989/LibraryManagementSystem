/*
 * ============================================================================
 * File: include/BST.h
 * Purpose: Binary Search Tree for Book Catalog Management
 * 
 * Features:
 * - O(log n) average case search by Book ID
 * - Sorted display via inorder traversal
 * - Efficient insertion and deletion
 * - Duplicate prevention
 * 
 * Data Structure: Binary Search Tree with Book ID as key
 * ============================================================================
 */

#ifndef BST_H
#define BST_H

#include "Book.h"
#include <vector>
#include <fstream>

/**
 * BST Node Structure
 * Each node contains a book and pointers to left and right children
 */
struct BSTNode {
    Book book;           // Book data
    BSTNode* left;       // Pointer to left child (smaller IDs)
    BSTNode* right;      // Pointer to right child (larger IDs)
    
    // Constructor
    BSTNode(const Book& b) : book(b), left(nullptr), right(nullptr) {}
};

/**
 * Binary Search Tree Class
 * Manages the complete book catalog
 */
class BST {
private:
    BSTNode* root;       // Root node of the tree
    int totalBooks;      // Total number of books in catalog
    
    // Private helper functions for recursion
    
    /**
     * Recursive insert helper
     * @param node Current node
     * @param book Book to insert
     * @return Updated node pointer
     */
    BSTNode* insertHelper(BSTNode* node, const Book& book);
    
    /**
     * Recursive search helper
     * @param node Current node
     * @param bookId ID to search for
     * @return Pointer to found node or nullptr
     */
    BSTNode* searchHelper(BSTNode* node, int bookId);
    
    /**
     * Inorder traversal helper (Left-Root-Right)
     * Results in sorted order by Book ID
     * @param node Current node
     * @param books Vector to store books
     */
    void inorderHelper(BSTNode* node, vector<Book>& books);
    
    /**
     * Search by title helper (linear search through tree)
     * @param node Current node
     * @param title Title to search (case-insensitive partial match)
     * @param results Vector to store matching books
     */
    void searchByTitleHelper(BSTNode* node, const string& title, vector<Book>& results);
    
    /**
     * Delete helper
     * @param node Current node
     * @param bookId ID to delete
     * @return Updated node pointer
     */
    BSTNode* deleteHelper(BSTNode* node, int bookId);
    
    /**
     * Find minimum node in subtree (leftmost node)
     * @param node Root of subtree
     * @return Pointer to minimum node
     */
    BSTNode* findMin(BSTNode* node);
    
    /**
     * Destroy tree helper (post-order deletion)
     * @param node Current node to delete
     */
    void destroyTree(BSTNode* node);

public:
    // Constructor
    BST();
    
    // Destructor
    ~BST();
    
    /**
     * Add new book to catalog
     * @param book Book to add
     * @return true if successful, false if duplicate ID exists
     */
    bool addBook(const Book& book);
    
    /**
     * Search book by ID - O(log n) average
     * @param bookId Book ID to search
     * @return Pointer to book if found, nullptr otherwise
     */
    Book* searchByID(int bookId);
    
    /**
     * Search books by title (partial match, case-insensitive)
     * @param title Title to search
     * @return Vector of matching books
     */
    vector<Book> searchByTitle(const string& title);
    
    /**
     * Display all books in sorted order (by Book ID)
     * Uses inorder traversal
     */
    void displayAll();
    
    /**
     * Get all books as vector (sorted by ID)
     * @return Vector containing all books
     */
    vector<Book> getAllBooks();
    
    /**
     * Update book quantity
     * @param bookId Book ID to update
     * @param newQuantity New total quantity
     * @return true if successful, false if book not found
     */
    bool updateQuantity(int bookId, int newQuantity);
    
    /**
     * Delete book from catalog
     * @param bookId Book ID to delete
     * @return true if successful, false if not found
     */
    bool deleteBook(int bookId);
    
    /**
     * Check if tree is empty
     * @return true if no books in catalog
     */
    bool isEmpty() const;
    
    /**
     * Get total number of books
     * @return Count of books in catalog
     */
    int getCount() const;
    
    /**
     * Save all books to CSV file
     * @param filename File to save to
     * @return true if successful
     */
    bool saveToFile(const string& filename);
    
    /**
     * Load books from CSV file
     * @param filename File to load from
     * @return Number of books loaded
     */
    int loadFromFile(const string& filename);
    
    /**
     * Borrow a book (decrease available count)
     * @param bookId Book ID to borrow
     * @return true if successful, false if unavailable or not found
     */
    bool borrowBook(int bookId);
    
    /**
     * Return a book (increase available count)
     * @param bookId Book ID to return
     * @return true if successful, false if not found
     */
    bool returnBook(int bookId);
};

#endif // BST_H