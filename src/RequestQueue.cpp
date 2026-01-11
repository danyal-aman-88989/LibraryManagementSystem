/*
 * ============================================================================
 * File: src/RequestQueue.cpp
 * Purpose: Book Request Queue Management Implementation
 * 
 * Implements FIFO queue for book requests using linked list
 * ============================================================================
 */

#include "../include/RequestQueue.h"
#include <sstream>
#include <iomanip>

// Constructor
RequestQueueManager::RequestQueueManager() : totalRequests(0) {}

// Destructor
RequestQueueManager::~RequestQueueManager() {
    // Delete all book queues
    for (auto& pair : bookQueues) {
        BookRequestQueue* queue = pair.second;
        
        // Delete all request nodes in this queue
        RequestNode* current = queue->front;
        while (current != nullptr) {
            RequestNode* temp = current;
            current = current->next;
            delete temp;
        }
        
        delete queue;
    }
}

// Add request to queue
bool RequestQueueManager::addRequest(int bookId, string bookTitle, int studentId, 
                                     string studentName, string requestDate) {
    // Validate inputs
    if (bookId <= 0 || studentId <= 0) {
        cerr << "❌ Error: Invalid book ID or student ID!\n";
        return false;
    }
    
    if (bookTitle.empty() || studentName.empty()) {
        cerr << "❌ Error: Book title and student name cannot be empty!\n";
        return false;
    }
    
    // Check if student already requested this book
    if (hasRequested(bookId, studentId)) {
        cerr << "❌ Error: Student already in queue for this book!\n";
        return false;
    }
    
    // Get or create queue for this book
    BookRequestQueue* queue;
    
    if (bookQueues.find(bookId) == bookQueues.end()) {
        // Create new queue for this book
        queue = new BookRequestQueue(bookId, bookTitle);
        bookQueues[bookId] = queue;
    } else {
        queue = bookQueues[bookId];
    }
    
    // Create new request node
    RequestNode* newRequest = new RequestNode(studentId, studentName, requestDate);
    
    // Add to rear of queue (FIFO)
    if (queue->rear == nullptr) {
        // Queue is empty
        queue->front = queue->rear = newRequest;
    } else {
        // Add to rear
        queue->rear->next = newRequest;
        queue->rear = newRequest;
    }
    
    queue->queueSize++;
    totalRequests++;
    
    cout << "✅ Request added to queue!\n";
    cout << "   Student: " << studentName << " (ID: " << studentId << ")\n";
    cout << "   Book: " << bookTitle << " (ID: " << bookId << ")\n";
    cout << "   Position in queue: " << queue->queueSize << "\n";
    
    return true;
}

// Process next request (when book becomes available)
int RequestQueueManager::processNextRequest(int bookId) {
    // Check if queue exists for this book
    if (bookQueues.find(bookId) == bookQueues.end()) {
        return -1; // No queue exists
    }
    
    BookRequestQueue* queue = bookQueues[bookId];
    
    // Check if queue is empty
    if (queue->front == nullptr) {
        return -1; // No requests
    }
    
    // Get front request (FIFO - first in, first out)
    RequestNode* processedRequest = queue->front;
    int studentId = processedRequest->studentId;
    string studentName = processedRequest->studentName;
    
    // Remove from front of queue
    queue->front = queue->front->next;
    
    if (queue->front == nullptr) {
        // Queue is now empty
        queue->rear = nullptr;
    }
    
    queue->queueSize--;
    totalRequests--;
    
    delete processedRequest;
    
    cout << "✅ Processing request for student: " << studentName << " (ID: " << studentId << ")\n";
    
    // If queue is now empty, remove the queue
    if (queue->queueSize == 0) {
        delete queue;
        bookQueues.erase(bookId);
    }
    
    return studentId;
}

// Peek next request without removing
bool RequestQueueManager::peekNextRequest(int bookId, int& studentId, string& studentName) {
    if (bookQueues.find(bookId) == bookQueues.end()) {
        return false;
    }
    
    BookRequestQueue* queue = bookQueues[bookId];
    
    if (queue->front == nullptr) {
        return false;
    }
    
    studentId = queue->front->studentId;
    studentName = queue->front->studentName;
    return true;
}

// Cancel a specific request
bool RequestQueueManager::cancelRequest(int bookId, int studentId) {
    if (bookQueues.find(bookId) == bookQueues.end()) {
        cerr << "❌ Error: No requests found for this book!\n";
        return false;
    }
    
    BookRequestQueue* queue = bookQueues[bookId];
    
    // Search for the request
    RequestNode* current = queue->front;
    RequestNode* prev = nullptr;
    
    while (current != nullptr) {
        if (current->studentId == studentId) {
            // Found the request to cancel
            
            if (prev == nullptr) {
                // Canceling front request
                queue->front = current->next;
                if (queue->front == nullptr) {
                    queue->rear = nullptr;
                }
            } else {
                // Canceling middle/rear request
                prev->next = current->next;
                if (current->next == nullptr) {
                    queue->rear = prev;
                }
            }
            
            cout << "✅ Request cancelled for student: " << current->studentName 
                 << " (ID: " << studentId << ")\n";
            
            delete current;
            queue->queueSize--;
            totalRequests--;
            
            // If queue is now empty, remove it
            if (queue->queueSize == 0) {
                delete queue;
                bookQueues.erase(bookId);
            }
            
            return true;
        }
        
        prev = current;
        current = current->next;
    }
    
    cerr << "❌ Error: Student not found in queue for this book!\n";
    return false;
}

// Display queue for specific book
void RequestQueueManager::displayQueue(int bookId) {
    if (bookQueues.find(bookId) == bookQueues.end()) {
        cout << "\n📋 No requests for Book ID: " << bookId << "\n";
        return;
    }
    
    BookRequestQueue* queue = bookQueues[bookId];
    
    cout << "\n╔═══════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║  Book: " << queue->bookTitle << " (ID: " << bookId << ")\n";
    cout << "║  Waiting Students: " << queue->queueSize << "\n";
    cout << "╠═══════════════════════════════════════════════════════════════════════════════╣\n";
    cout << "║ Pos ║ Student ID ║ Student Name              ║ Request Date  ║\n";
    cout << "╠═════╬════════════╬═══════════════════════════╬═══════════════╣\n";
    
    RequestNode* current = queue->front;
    int position = 1;
    
    while (current != nullptr) {
        cout << "║ " << setw(3) << position << " ║ "
             << setw(10) << current->studentId << " ║ "
             << setw(25) << left << current->studentName.substr(0, 25) << " ║ "
             << setw(13) << current->requestDate << " ║\n";
        
        current = current->next;
        position++;
    }
    
    cout << "╚═════╩════════════╩═══════════════════════════╩═══════════════╝\n";
}

// Display all queues
void RequestQueueManager::displayAllQueues() {
    if (bookQueues.empty()) {
        cout << "\n📋 No pending book requests.\n";
        return;
    }
    
    cout << "\n╔═══════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                        ALL PENDING BOOK REQUESTS                              ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════════════════════╝\n";
    
    for (const auto& pair : bookQueues) {
        BookRequestQueue* queue = pair.second;
        
        cout << "\n📚 Book: " << queue->bookTitle << " (ID: " << queue->bookId << ")\n";
        cout << "   Waiting: " << queue->queueSize << " student(s)\n";
        
        RequestNode* current = queue->front;
        int pos = 1;
        
        while (current != nullptr) {
            cout << "   " << pos << ". " << current->studentName 
                 << " (ID: " << current->studentId << ") - " 
                 << current->requestDate << "\n";
            current = current->next;
            pos++;
        }
    }
    
    cout << "\nTotal Pending Requests: " << totalRequests << "\n";
}

// Get queue size
int RequestQueueManager::getQueueSize(int bookId) {
    if (bookQueues.find(bookId) == bookQueues.end()) {
        return 0;
    }
    return bookQueues[bookId]->queueSize;
}

// Check if student already requested
bool RequestQueueManager::hasRequested(int bookId, int studentId) {
    if (bookQueues.find(bookId) == bookQueues.end()) {
        return false;
    }
    
    BookRequestQueue* queue = bookQueues[bookId];
    RequestNode* current = queue->front;
    
    while (current != nullptr) {
        if (current->studentId == studentId) {
            return true;
        }
        current = current->next;
    }
    
    return false;
}

// Get total requests
int RequestQueueManager::getTotalRequests() const {
    return totalRequests;
}

// Check if requests exist
bool RequestQueueManager::hasRequests(int bookId) {
    return (bookQueues.find(bookId) != bookQueues.end() && 
            bookQueues[bookId]->queueSize > 0);
}

// Get all requests flattened
vector<RequestQueueManager::RequestView> RequestQueueManager::getAllRequests() {
    vector<RequestView> requests;
    
    for (const auto& pair : bookQueues) {
        BookRequestQueue* queue = pair.second;
        RequestNode* current = queue->front;
        int pos = 1;
        
        while (current != nullptr) {
            requests.push_back({
                queue->bookId,
                queue->bookTitle,
                current->studentId,
                current->studentName,
                current->requestDate,
                pos++
            });
            current = current->next;
        }
    }
    return requests;
}

// Get requests for specific book
vector<RequestQueueManager::RequestView> RequestQueueManager::getRequestsForBook(int bookId) {
    vector<RequestView> requests;
    
    if (bookQueues.find(bookId) != bookQueues.end()) {
        BookRequestQueue* queue = bookQueues[bookId];
        RequestNode* current = queue->front;
        int pos = 1;
        
        while (current != nullptr) {
            requests.push_back({
                queue->bookId,
                queue->bookTitle,
                current->studentId,
                current->studentName,
                current->requestDate,
                pos++
            });
            current = current->next;
        }
    }
    return requests;
}

// Clear book queue
void RequestQueueManager::clearBookQueue(int bookId) {
    if (bookQueues.find(bookId) == bookQueues.end()) {
        return;
    }
    
    BookRequestQueue* queue = bookQueues[bookId];
    
    // Delete all requests
    RequestNode* current = queue->front;
    while (current != nullptr) {
        RequestNode* temp = current;
        current = current->next;
        delete temp;
        totalRequests--;
    }
    
    // Delete queue
    delete queue;
    bookQueues.erase(bookId);
    
    cout << "✅ All requests cleared for Book ID: " << bookId << "\n";
}

// Save to file
bool RequestQueueManager::saveToFile(const string& filename) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cerr << "❌ Error: Could not open file for writing: " << filename << "\n";
        return false;
    }
    
    for (const auto& pair : bookQueues) {
        BookRequestQueue* queue = pair.second;
        RequestNode* current = queue->front;
        
        while (current != nullptr) {
            // Format: bookId,bookTitle,studentId,studentName,requestDate
            file << queue->bookId << "," 
                 << queue->bookTitle << "," 
                 << current->studentId << "," 
                 << current->studentName << "," 
                 << current->requestDate << "\n";
            
            current = current->next;
        }
    }
    
    file.close();
    cout << "✅ Requests saved to file: " << filename << "\n";
    return true;
}

// Load from file
int RequestQueueManager::loadFromFile(const string& filename) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        return 0;
    }
    
    int count = 0;
    string line;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string token;
        
        try {
            int bookId, studentId;
            string bookTitle, studentName, requestDate;
            
            getline(ss, token, ','); bookId = stoi(token);
            getline(ss, bookTitle, ',');
            getline(ss, token, ','); studentId = stoi(token);
            getline(ss, studentName, ',');
            getline(ss, requestDate, ',');
            
            // Add request (silently)
            if (addRequest(bookId, bookTitle, studentId, studentName, requestDate)) {
                count++;
            }
            
        } catch (const exception& e) {
            cerr << "⚠️  Warning: Skipped invalid line in file.\n";
            continue;
        }
    }
    
    file.close();
    
    if (count > 0) {
        cout << "✅ Loaded " << count << " pending requests from file.\n";
    }
    
    return count;
}