/*
 * ============================================================================
 * File: src/Transaction.cpp
 * Purpose: Transaction History Management with Stack Implementation
 * 
 * Implements transaction stack for history and undo capability
 * ============================================================================
 */

#include "../include/Transaction.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <map>

// Constructor
TransactionHistory::TransactionHistory() 
    : top(nullptr), totalTransactions(0), nextTransactionId(1001), recentCount(0) {}

// Destructor
TransactionHistory::~TransactionHistory() {
    while (top != nullptr) {
        TransactionNode* temp = top;
        top = top->next;
        delete temp;
    }
}

// Record new transaction
int TransactionHistory::recordTransaction(int studentId, string studentName, int bookId, 
                                         string bookTitle, string date, string time, 
                                         TransactionType type) {
    // Validate inputs
    if (studentId <= 0 || bookId <= 0) {
        cerr << "❌ Error: Invalid student ID or book ID!\n";
        return -1;
    }
    
    if (studentName.empty() || bookTitle.empty()) {
        cerr << "❌ Error: Student name and book title cannot be empty!\n";
        return -1;
    }
    
    // Generate transaction ID
    int txnId = nextTransactionId++;
    
    // Create transaction
    Transaction txn(txnId, studentId, studentName, bookId, bookTitle, date, time, type);
    
    // Add to stack (push to top - LIFO)
    TransactionNode* newNode = new TransactionNode(txn);
    newNode->next = top;
    top = newNode;
    totalTransactions++;
    
    // Add to recent transactions array
    if (recentCount < MAX_RECENT) {
        recentTransactions[recentCount++] = txn;
    } else {
        // Shift array and add new transaction
        for (int i = 0; i < MAX_RECENT - 1; i++) {
            recentTransactions[i] = recentTransactions[i + 1];
        }
        recentTransactions[MAX_RECENT - 1] = txn;
    }
    
    string typeStr = (type == BORROW) ? "BORROW" : "RETURN";
    cout << "✅ Transaction recorded! ID: " << txnId << " (" << typeStr << ")\n";
    
    return txnId;
}

// Display recent transactions
void TransactionHistory::displayRecent(int count) {
    if (isEmpty()) {
        cout << "\n📋 No transactions recorded.\n";
        return;
    }
    
    // Limit count to available transactions
    int displayCount = min(count, totalTransactions);
    displayCount = min(displayCount, recentCount);
    
    cout << "\n╔═══════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                       RECENT TRANSACTIONS (Last " << displayCount << ")                          ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════════════════════╝\n";
    
    // Display from stack (most recent first)
    TransactionNode* current = top;
    int shown = 0;
    
    while (current != nullptr && shown < count) {
        current->transaction.display();
        current = current->next;
        shown++;
    }
}

// Display all transactions
void TransactionHistory::displayAll() {
    if (isEmpty()) {
        cout << "\n📋 No transactions recorded.\n";
        return;
    }
    
    cout << "\n╔═══════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                         ALL TRANSACTIONS                                      ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════════════════════╝\n";
    cout << "Total: " << totalTransactions << " transactions\n\n";
    
    TransactionNode* current = top;
    
    while (current != nullptr) {
        current->transaction.display();
        current = current->next;
    }
}

// Get all transactions as vector
vector<Transaction> TransactionHistory::getAllTransactions() {
    vector<Transaction> transactions;
    TransactionNode* current = top;
    
    while (current != nullptr) {
        transactions.push_back(current->transaction);
        current = current->next;
    }
    return transactions;
}

// Search by student ID
vector<Transaction> TransactionHistory::searchByStudent(int studentId) {
    vector<Transaction> results;
    
    TransactionNode* current = top;
    
    while (current != nullptr) {
        if (current->transaction.studentId == studentId) {
            results.push_back(current->transaction);
        }
        current = current->next;
    }
    
    return results;
}

// Search by book ID
vector<Transaction> TransactionHistory::searchByBook(int bookId) {
    vector<Transaction> results;
    
    TransactionNode* current = top;
    
    while (current != nullptr) {
        if (current->transaction.bookId == bookId) {
            results.push_back(current->transaction);
        }
        current = current->next;
    }
    
    return results;
}

// Search by date
vector<Transaction> TransactionHistory::searchByDate(string date) {
    vector<Transaction> results;
    
    TransactionNode* current = top;
    
    while (current != nullptr) {
        if (current->transaction.date == date) {
            results.push_back(current->transaction);
        }
        current = current->next;
    }
    
    return results;
}

// Get last transaction (peek)
Transaction* TransactionHistory::getLastTransaction() {
    if (top == nullptr) {
        return nullptr;
    }
    return &(top->transaction);
}

// Undo last transaction (pop)
Transaction* TransactionHistory::undoLastTransaction() {
    if (top == nullptr) {
        cerr << "❌ Error: No transactions to undo!\n";
        return nullptr;
    }
    
    TransactionNode* temp = top;
    Transaction* undone = new Transaction(temp->transaction);
    
    top = top->next;
    delete temp;
    totalTransactions--;
    
    cout << "⚠️  Transaction undone! ID: " << undone->transactionId << "\n";
    cout << "   Note: You must manually reverse the book/student changes!\n";
    
    return undone;
}

// Get total count
int TransactionHistory::getTotalCount() const {
    return totalTransactions;
}

// Get next transaction ID
int TransactionHistory::getNextTransactionId() const {
    return nextTransactionId;
}

// Check if empty
bool TransactionHistory::isEmpty() const {
    return top == nullptr;
}

// Display statistics
void TransactionHistory::displayStatistics() {
    if (isEmpty()) {
        cout << "\n📊 No transactions to analyze.\n";
        return;
    }
    
    int borrowCount = 0;
    int returnCount = 0;
    map<int, int> studentActivity;  // studentId -> transaction count
    map<int, int> bookPopularity;   // bookId -> borrow count
    
    TransactionNode* current = top;
    
    while (current != nullptr) {
        Transaction& txn = current->transaction;
        
        // Count by type
        if (txn.type == BORROW) {
            borrowCount++;
            bookPopularity[txn.bookId]++;
        } else {
            returnCount++;
        }
        
        // Student activity
        studentActivity[txn.studentId]++;
        
        current = current->next;
    }
    
    // Find most active student
    int mostActiveStudent = 0;
    int maxActivity = 0;
    string mostActiveStudentName = "";
    
    current = top;
    while (current != nullptr) {
        int activity = studentActivity[current->transaction.studentId];
        if (activity > maxActivity) {
            maxActivity = activity;
            mostActiveStudent = current->transaction.studentId;
            mostActiveStudentName = current->transaction.studentName;
        }
        current = current->next;
    }
    
    // Find most popular book
    int mostPopularBook = 0;
    int maxBorrows = 0;
    string mostPopularBookTitle = "";
    
    current = top;
    while (current != nullptr) {
        if (current->transaction.type == BORROW) {
            int borrows = bookPopularity[current->transaction.bookId];
            if (borrows > maxBorrows) {
                maxBorrows = borrows;
                mostPopularBook = current->transaction.bookId;
                mostPopularBookTitle = current->transaction.bookTitle;
            }
        }
        current = current->next;
    }
    
    // Display statistics
    cout << "\n╔═══════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                        TRANSACTION STATISTICS                                 ║\n";
    cout << "╠═══════════════════════════════════════════════════════════════════════════════╣\n";
    cout << "║  📊 Total Transactions    : " << setw(50) << left << totalTransactions << "║\n";
    cout << "║  📤 Total Borrows         : " << setw(50) << borrowCount << "║\n";
    cout << "║  📥 Total Returns         : " << setw(50) << returnCount << "║\n";
    cout << "║  📚 Books Currently Out   : " << setw(50) << (borrowCount - returnCount) << "║\n";
    cout << "╠═══════════════════════════════════════════════════════════════════════════════╣\n";
    
    if (mostActiveStudent > 0) {
        cout << "║  👨‍🎓 Most Active Student   : " << mostActiveStudentName 
             << " (ID: " << mostActiveStudent << ")\n";
        cout << "║     Transactions          : " << maxActivity << "\n";
    }
    
    if (mostPopularBook > 0) {
        cout << "║  📖 Most Popular Book     : " << mostPopularBookTitle 
             << " (ID: " << mostPopularBook << ")\n";
        cout << "║     Times Borrowed        : " << maxBorrows << "\n";
    }
    
    cout << "╚═══════════════════════════════════════════════════════════════════════════════╝\n";
}

// Save to file
bool TransactionHistory::saveToFile(const string& filename) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cerr << "❌ Error: Could not open file for writing: " << filename << "\n";
        return false;
    }
    
    // Save nextTransactionId first
    file << "NEXT_ID:" << nextTransactionId << "\n";
    
    // Save transactions (from top to bottom of stack)
    TransactionNode* current = top;
    
    while (current != nullptr) {
        file << current->transaction.toCSV() << "\n";
        current = current->next;
    }
    
    file.close();
    cout << "✅ Transactions saved to file: " << filename << "\n";
    return true;
}

// Load from file
int TransactionHistory::loadFromFile(const string& filename) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        return 0;
    }
    
    int count = 0;
    string line;
    
    // Read nextTransactionId
    if (getline(file, line)) {
        if (line.find("NEXT_ID:") == 0) {
            nextTransactionId = stoi(line.substr(8));
        }
    }
    
    // Read transactions
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string token;
        
        try {
            Transaction txn;
            
            // Parse CSV: txnId,studentId,studentName,bookId,bookTitle,date,time,type
            getline(ss, token, ','); txn.transactionId = stoi(token);
            getline(ss, token, ','); txn.studentId = stoi(token);
            getline(ss, txn.studentName, ',');
            getline(ss, token, ','); txn.bookId = stoi(token);
            getline(ss, txn.bookTitle, ',');
            getline(ss, txn.date, ',');
            getline(ss, txn.time, ',');
            getline(ss, token, ','); 
            txn.type = (token == "BORROW") ? BORROW : RETURN;
            
            // Add to stack (build from bottom up)
            TransactionNode* newNode = new TransactionNode(txn);
            
            if (top == nullptr) {
                top = newNode;
            } else {
                // Add at bottom (to preserve order)
                TransactionNode* temp = top;
                while (temp->next != nullptr) {
                    temp = temp->next;
                }
                temp->next = newNode;
            }
            
            totalTransactions++;
            count++;
            
        } catch (const exception& e) {
            cerr << "⚠️  Warning: Skipped invalid line in file.\n";
            continue;
        }
    }
    
    file.close();
    
    if (count > 0) {
        cout << "✅ Loaded " << count << " transactions from file.\n";
    }
    
    return count;
}

// Get current date
string TransactionHistory::getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
    char buffer[11];
    sprintf(buffer, "%04d-%02d-%02d", 
            1900 + ltm->tm_year, 
            1 + ltm->tm_mon, 
            ltm->tm_mday);
    
    return string(buffer);
}

// Get current time
string TransactionHistory::getCurrentTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
    char buffer[9];
    sprintf(buffer, "%02d:%02d:%02d", 
            ltm->tm_hour, 
            ltm->tm_min, 
            ltm->tm_sec);
    
    return string(buffer);
}