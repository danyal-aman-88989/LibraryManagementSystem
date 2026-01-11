/*
 * ============================================================================
 * File: include/Transaction.h
 * Purpose: Transaction History Management with Stack for Undo
 * 
 * Features:
 * - Record all borrow/return transactions
 * - Stack implementation for undo capability (LIFO)
 * - Generate unique transaction IDs
 * - Display recent transactions
 * - Search transaction history
 * 
 * Data Structure: Stack implemented using Array/Linked List
 * ============================================================================
 */

#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

/**
 * Transaction Type Enumeration
 */
enum TransactionType {
    BORROW,      // Book borrowed
    RETURN       // Book returned
};

/**
 * Transaction Structure
 * Records details of a single transaction
 */
struct Transaction {
    int transactionId;       // Unique transaction ID
    int studentId;           // Student involved
    string studentName;      // Student name
    int bookId;              // Book involved
    string bookTitle;        // Book title
    string date;             // Transaction date (YYYY-MM-DD)
    string time;             // Transaction time (HH:MM:SS)
    TransactionType type;    // BORROW or RETURN
    
    // Constructor
    Transaction() : transactionId(0), studentId(0), studentName(""), 
                   bookId(0), bookTitle(""), date(""), time(""), type(BORROW) {}
    
    Transaction(int txnId, int sId, string sName, int bId, string bTitle, 
               string d, string t, TransactionType ty)
        : transactionId(txnId), studentId(sId), studentName(sName), 
          bookId(bId), bookTitle(bTitle), date(d), time(t), type(ty) {}
    
    /**
     * Display transaction details
     */
    void display() const {
        string typeStr = (type == BORROW) ? "BORROW" : "RETURN";
        cout << "  TxnID: " << transactionId 
             << " | Student: " << studentName << " (" << studentId << ")"
             << " | Book: " << bookTitle << " (" << bookId << ")"
             << " | Type: " << typeStr
             << " | Date: " << date << " " << time << "\n";
    }
    
    /**
     * Convert to CSV format for file storage
     */
    string toCSV() const {
        string typeStr = (type == BORROW) ? "BORROW" : "RETURN";
        return to_string(transactionId) + "," + to_string(studentId) + "," + 
               studentName + "," + to_string(bookId) + "," + bookTitle + "," + 
               date + "," + time + "," + typeStr;
    }
};

/**
 * Transaction Node for Stack
 * Used in linked list implementation of stack
 */
struct TransactionNode {
    Transaction transaction;  // Transaction data
    TransactionNode* next;    // Pointer to next transaction in stack
    
    // Constructor
    TransactionNode(const Transaction& txn) : transaction(txn), next(nullptr) {}
};

/**
 * Transaction History Manager Class
 * Manages all transactions using Stack (LIFO) for undo capability
 */
class TransactionHistory {
private:
    TransactionNode* top;     // Top of stack (most recent transaction)
    int totalTransactions;    // Total number of transactions
    int nextTransactionId;    // Next available transaction ID
    
    // Optional: Array-based implementation for recent transactions
    static const int MAX_RECENT = 100;  // Keep last 100 transactions in memory
    Transaction recentTransactions[MAX_RECENT];
    int recentCount;
    
public:
    // Constructor
    TransactionHistory();
    
    // Destructor
    ~TransactionHistory();
    
    /**
     * Record a new transaction
     * @param studentId Student ID
     * @param studentName Student name
     * @param bookId Book ID
     * @param bookTitle Book title
     * @param date Transaction date
     * @param time Transaction time
     * @param type BORROW or RETURN
     * @return Transaction ID generated
     */
    int recordTransaction(int studentId, string studentName, int bookId, 
                         string bookTitle, string date, string time, 
                         TransactionType type);
    
    /**
     * Display recent transactions (top N from stack)
     * @param count Number of recent transactions to display (default 10)
     */
    void displayRecent(int count = 10);
    
    /**
     * Display all transactions
     */
    void displayAll();
    
    /**
     * Get all transactions as a vector (for GUI)
     * @return Vector of all transactions
     */
    vector<Transaction> getAllTransactions();

    /**
     * Search transactions by student ID
     * @param studentId Student ID to search
     * @return Vector of matching transactions
     */
    vector<Transaction> searchByStudent(int studentId);
    
    /**
     * Search transactions by book ID
     * @param bookId Book ID to search
     * @return Vector of matching transactions
     */
    vector<Transaction> searchByBook(int bookId);
    
    /**
     * Search transactions by date
     * @param date Date to search (YYYY-MM-DD)
     * @return Vector of matching transactions
     */
    vector<Transaction> searchByDate(string date);
    
    /**
     * Get last transaction (peek top of stack)
     * @return Pointer to last transaction, nullptr if empty
     */
    Transaction* getLastTransaction();
    
    /**
     * Undo last transaction (pop from stack)
     * BONUS FEATURE: Can be used to reverse last borrow/return
     * @return Pointer to undone transaction, nullptr if stack empty
     */
    Transaction* undoLastTransaction();
    
    /**
     * Get total number of transactions
     * @return Total transaction count
     */
    int getTotalCount() const;
    
    /**
     * Get next available transaction ID
     * @return Next transaction ID
     */
    int getNextTransactionId() const;
    
    /**
     * Check if history is empty
     * @return true if no transactions recorded
     */
    bool isEmpty() const;
    
    /**
     * Generate statistics
     * - Total borrows
     * - Total returns
     * - Most active student
     * - Most borrowed book
     */
    void displayStatistics();
    
    /**
     * Save all transactions to file
     * @param filename File to save to
     * @return true if successful
     */
    bool saveToFile(const string& filename);
    
    /**
     * Load transactions from file
     * @param filename File to load from
     * @return Number of transactions loaded
     */
    int loadFromFile(const string& filename);
    
    /**
     * Get current date in YYYY-MM-DD format
     * @return Current date string
     */
    static string getCurrentDate();
    
    /**
     * Get current time in HH:MM:SS format
     * @return Current time string
     */
    static string getCurrentTime();
};

#endif // TRANSACTION_H