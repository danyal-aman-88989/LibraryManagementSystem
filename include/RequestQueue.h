/*
 * ============================================================================
 * File: include/RequestQueue.h
 * Purpose: Book Request Queue Management System
 * 
 * Features:
 * - FIFO (First In First Out) queue for book requests
 * - Students can request unavailable books
 * - Automatic processing when book becomes available
 * - Cancel request functionality
 * - Display waiting queue
 * 
 * Data Structure: Queue implemented using Singly Linked List
 * ============================================================================
 */

#ifndef REQUESTQUEUE_H
#define REQUESTQUEUE_H

#include <string>
#include <iostream>
#include <map>
#include <fstream>
#include <vector>

using namespace std;

/**
 * Request Node Structure
 * Represents one student's request for a book
 */
struct RequestNode {
    int studentId;           // Student who made the request
    string studentName;      // Student name for display
    string requestDate;      // Date of request (YYYY-MM-DD)
    RequestNode* next;       // Pointer to next request in queue
    
    // Constructor
    RequestNode(int id, string name, string date) 
        : studentId(id), studentName(name), requestDate(date), next(nullptr) {}
};

/**
 * Request Queue for One Book
 * Manages queue of students waiting for a specific book
 */
struct BookRequestQueue {
    int bookId;              // Book ID this queue is for
    string bookTitle;        // Book title for display
    RequestNode* front;      // Front of queue (first request)
    RequestNode* rear;       // Rear of queue (last request)
    int queueSize;           // Number of requests in queue
    
    // Constructor
    BookRequestQueue(int id, string title) 
        : bookId(id), bookTitle(title), front(nullptr), rear(nullptr), queueSize(0) {}
};

/**
 * Request Queue Manager Class
 * Manages all book request queues in the system
 */
class RequestQueueManager {
private:
    // Map: Book ID -> Request Queue for that book
    map<int, BookRequestQueue*> bookQueues;
    int totalRequests;       // Total number of pending requests across all books
    
public:
    // Constructor
    RequestQueueManager();
    
    // Destructor
    ~RequestQueueManager();
    
    /**
     * Add a student to waiting list for a book
     * @param bookId Book ID to request
     * @param bookTitle Book title
     * @param studentId Student making request
     * @param studentName Student name
     * @param requestDate Date of request
     * @return true if request added successfully
     */
    bool addRequest(int bookId, string bookTitle, int studentId, 
                   string studentName, string requestDate);
    
    /**
     * Process next request when book becomes available
     * Returns the student ID who should get the book
     * @param bookId Book ID that became available
     * @return Student ID of first person in queue, -1 if queue empty
     */
    int processNextRequest(int bookId);
    
    /**
     * Get details of next student in queue without removing
     * @param bookId Book ID to check
     * @param studentId Output: Student ID
     * @param studentName Output: Student name
     * @return true if queue has requests
     */
    bool peekNextRequest(int bookId, int& studentId, string& studentName);
    
    /**
     * Cancel a specific student's request for a book
     * @param bookId Book ID
     * @param studentId Student ID whose request to cancel
     * @return true if request found and cancelled
     */
    bool cancelRequest(int bookId, int studentId);
    
    /**
     * Display waiting queue for a specific book
     * @param bookId Book ID to display queue for
     */
    void displayQueue(int bookId);
    
    /**
     * Display all book queues (all pending requests)
     */
    void displayAllQueues();
    
    /**
     * Get queue size for a specific book
     * @param bookId Book ID to check
     * @return Number of students waiting for this book
     */
    int getQueueSize(int bookId);
    
    /**
     * Check if a student has already requested a book
     * @param bookId Book ID
     * @param studentId Student ID
     * @return true if student already in queue for this book
     */
    bool hasRequested(int bookId, int studentId);
    
    /**
     * Get total number of pending requests across all books
     * @return Total pending requests
     */
    int getTotalRequests() const;

    /**
     * Structure for flattened request view
     */
    struct RequestView {
        int bookId;
        string bookTitle;
        int studentId;
        string studentName;
        string requestDate;
        int position;
    };

    /**
     * Get all requests flattened (for GUI)
     */
    vector<RequestView> getAllRequests();

    /**
     * Get requests for a specific book (for GUI)
     */
    vector<RequestView> getRequestsForBook(int bookId);
    
    /**
     * Check if any requests exist for a book
     * @param bookId Book ID to check
     * @return true if queue exists and has requests
     */
    bool hasRequests(int bookId);
    
    /**
     * Clear all requests for a book (e.g., when book is deleted)
     * @param bookId Book ID
     */
    void clearBookQueue(int bookId);
    
    /**
     * Save all request queues to file
     * @param filename File to save to
     * @return true if successful
     */
    bool saveToFile(const string& filename);
    
    /**
     * Load request queues from file
     * @param filename File to load from
     * @return Number of requests loaded
     */
    int loadFromFile(const string& filename);
};

#endif // REQUESTQUEUE_H