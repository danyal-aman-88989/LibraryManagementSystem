/*
 * ============================================================================
 * File: src/BST.cpp
 * Purpose: Binary Search Tree Implementation for Book Catalog
 * 
 * Implements all BST operations with O(log n) average complexity
 * ============================================================================
 */

#include "../include/BST.h"
#include <algorithm>
#include <sstream>
#include <iomanip>


// Constructor
BST::BST() : root(nullptr), totalBooks(0) {}

// Destructor
BST::~BST() {
    destroyTree(root);
}

// Destroy tree (post-order deletion)
void BST::destroyTree(BSTNode* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// Add book to catalog
bool BST::addBook(const Book& book) {
    // Check for duplicate ID
    if (searchByID(book.bookId) != nullptr) {
        cerr << "❌ Error: Book with ID " << book.bookId << " already exists!\n";
        return false;
    }
    
    // Validate book data
    if (book.bookId <= 0) {
        cerr << "❌ Error: Book ID must be positive!\n";
        return false;
    }
    
    if (book.title.empty()) {
        cerr << "❌ Error: Book title cannot be empty!\n";
        return false;
    }
    
    if (book.quantity < 0 || book.availableCount < 0) {
        cerr << "❌ Error: Quantities cannot be negative!\n";
        return false;
    }
    
    if (book.availableCount > book.quantity) {
        cerr << "❌ Error: Available count cannot exceed total quantity!\n";
        return false;
    }
    
    // Insert into tree
    root = insertHelper(root, book);
    totalBooks++;
    
    cout << "✅ Book added successfully! ID: " << book.bookId << "\n";
    return true;
}

// Recursive insert helper
BSTNode* BST::insertHelper(BSTNode* node, const Book& book) {
    // Base case: found insertion point
    if (node == nullptr) {
        return new BSTNode(book);
    }
    
    // Recursive case: traverse tree
    if (book.bookId < node->book.bookId) {
        node->left = insertHelper(node->left, book);
    } else {
        node->right = insertHelper(node->right, book);
    }
    
    return node;
}

// Search book by ID - O(log n) average
Book* BST::searchByID(int bookId) {
    BSTNode* node = searchHelper(root, bookId);
    return (node != nullptr) ? &(node->book) : nullptr;
}

// Recursive search helper
BSTNode* BST::searchHelper(BSTNode* node, int bookId) {
    // Base cases
    if (node == nullptr || node->book.bookId == bookId) {
        return node;
    }
    
    // Recursive cases
    if (bookId < node->book.bookId) {
        return searchHelper(node->left, bookId);
    } else {
        return searchHelper(node->right, bookId);
    }
}

// Search books by title (case-insensitive, partial match)
vector<Book> BST::searchByTitle(const string& title) {
    vector<Book> results;
    
    if (title.empty()) {
        cerr << "❌ Error: Search title cannot be empty!\n";
        return results;
    }
    
    // Convert search title to lowercase
    string lowerTitle = title;
    transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
    
    searchByTitleHelper(root, lowerTitle, results);
    
    return results;
}

// Search by title helper (traverses entire tree)
void BST::searchByTitleHelper(BSTNode* node, const string& title, vector<Book>& results) {
    if (node == nullptr) return;
    
    // Search in left subtree
    searchByTitleHelper(node->left, title, results);
    
    // Check current node
    string nodeTitle = node->book.title;
    transform(nodeTitle.begin(), nodeTitle.end(), nodeTitle.begin(), ::tolower);
    
    if (nodeTitle.find(title) != string::npos) {
        results.push_back(node->book);
    }
    
    // Search in right subtree
    searchByTitleHelper(node->right, title, results);
}

// Display all books (sorted by ID via inorder traversal)
void BST::displayAll() {
    if (isEmpty()) {
        cout << "\n📚 No books in catalog.\n";
        return;
    }
    
    vector<Book> books = getAllBooks();
    
    cout << "\n╔═══════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                          BOOK CATALOG (Sorted by ID)                         ║\n";
    cout << "╠═══════╦══════════════════════════════╦═══════════════════════╦═══════╦═══════╣\n";
    cout << "║  ID   ║ Title                        ║ Author                ║ Total ║ Avail ║\n";
    cout << "╠═══════╬══════════════════════════════╬═══════════════════════╬═══════╬═══════╣\n";
    
    for (const auto& book : books) {
        cout << "║ " << setw(5) << book.bookId << " ║ "
             << setw(28) << left << book.title.substr(0, 28) << " ║ "
             << setw(21) << book.author.substr(0, 21) << " ║ "
             << setw(5) << book.quantity << " ║ "
             << setw(5) << book.availableCount << " ║\n";
    }
    
    cout << "╚═══════╩══════════════════════════════╩═══════════════════════╩═══════╩═══════╝\n";
    cout << "Total Books: " << totalBooks << "\n";
}

// Get all books as vector (inorder traversal)
vector<Book> BST::getAllBooks() {
    vector<Book> books;
    inorderHelper(root, books);
    return books;
}

// Inorder traversal helper (Left-Root-Right = sorted order)
void BST::inorderHelper(BSTNode* node, vector<Book>& books) {
    if (node != nullptr) {
        inorderHelper(node->left, books);
        books.push_back(node->book);
        inorderHelper(node->right, books);
    }
}

// Update book quantity
bool BST::updateQuantity(int bookId, int newQuantity) {
    Book* book = searchByID(bookId);
    
    if (book == nullptr) {
        cerr << "❌ Error: Book not found!\n";
        return false;
    }
    
    if (newQuantity < 0) {
        cerr << "❌ Error: Quantity cannot be negative!\n";
        return false;
    }
    
    int borrowedCount = book->quantity - book->availableCount;
    
    if (newQuantity < borrowedCount) {
        cerr << "❌ Error: New quantity (" << newQuantity 
             << ") is less than borrowed copies (" << borrowedCount << ")!\n";
        return false;
    }
    
    book->quantity = newQuantity;
    book->availableCount = newQuantity - borrowedCount;
    
    cout << "✅ Book quantity updated successfully!\n";
    cout << "   Total: " << book->quantity << " | Available: " << book->availableCount << "\n";
    
    return true;
}

// Delete book from catalog
bool BST::deleteBook(int bookId) {
    Book* book = searchByID(bookId);
    
    if (book == nullptr) {
        cerr << "❌ Error: Book not found!\n";
        return false;
    }
    
    // Check if any copies are borrowed
    if (book->availableCount < book->quantity) {
        cerr << "❌ Error: Cannot delete book with borrowed copies!\n";
        cerr << "   Borrowed: " << (book->quantity - book->availableCount) << "\n";
        return false;
    }
    
    root = deleteHelper(root, bookId);
    totalBooks--;
    
    cout << "✅ Book deleted successfully!\n";
    return true;
}

// Delete helper
BSTNode* BST::deleteHelper(BSTNode* node, int bookId) {
    if (node == nullptr) return nullptr;
    
    // Find the node to delete
    if (bookId < node->book.bookId) {
        node->left = deleteHelper(node->left, bookId);
    } else if (bookId > node->book.bookId) {
        node->right = deleteHelper(node->right, bookId);
    } else {
        // Found node to delete
        
        // Case 1: No children (leaf node)
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            return nullptr;
        }
        
        // Case 2: One child
        if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        
        // Case 3: Two children
        // Find inorder successor (minimum in right subtree)
        BSTNode* successor = findMin(node->right);
        
        // Copy successor's data to this node
        node->book = successor->book;
        
        // Delete the successor
        node->right = deleteHelper(node->right, successor->book.bookId);
    }
    
    return node;
}

// Find minimum node (leftmost)
BSTNode* BST::findMin(BSTNode* node) {
    while (node && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Borrow a book
bool BST::borrowBook(int bookId) {
    Book* book = searchByID(bookId);
    
    if (book == nullptr) {
        cerr << "❌ Error: Book not found!\n";
        return false;
    }
    
    if (!book->isAvailable()) {
        cerr << "❌ Error: Book is not available (all copies borrowed)!\n";
        return false;
    }
    
    book->borrowBook();
    return true;
}

// Return a book
bool BST::returnBook(int bookId) {
    Book* book = searchByID(bookId);
    
    if (book == nullptr) {
        cerr << "❌ Error: Book not found!\n";
        return false;
    }
    
    if (!book->returnBook()) {
        cerr << "❌ Error: All copies already returned!\n";
        return false;
    }
    
    return true;
}

// Check if empty
bool BST::isEmpty() const {
    return root == nullptr;
}

// Get count
int BST::getCount() const {
    return totalBooks;
}

// Save to file
bool BST::saveToFile(const string& filename) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cerr << "❌ Error: Could not open file for writing: " << filename << "\n";
        return false;
    }
    
    vector<Book> books = getAllBooks();
    
    for (const auto& book : books) {
        file << book.toCSV() << "\n";
    }
    
    file.close();
    cout << "✅ Books saved to file: " << filename << "\n";
    return true;
}

// Load from file
int BST::loadFromFile(const string& filename) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        // File doesn't exist yet (first run)
        return 0;
    }
    
    int count = 0;
    string line;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string token;
        Book book;
        
        try {
            // Parse CSV: bookId,title,author,isbn,quantity,availableCount
            getline(ss, token, ','); book.bookId = stoi(token);
            getline(ss, book.title, ',');
            getline(ss, book.author, ',');
            getline(ss, book.isbn, ',');
            getline(ss, token, ','); book.quantity = stoi(token);
            getline(ss, token, ','); book.availableCount = stoi(token);
            
            // Insert without validation messages
            root = insertHelper(root, book);
            totalBooks++;
            count++;
            
        } catch (const exception& e) {
            cerr << "⚠️  Warning: Skipped invalid line in file.\n";
            continue;
        }
    }
    
    file.close();
    
    if (count > 0) {
        cout << "✅ Loaded " << count << " books from file.\n";
    }
    
    return count;
}