/*
 * ============================================================================
 * File: include/Student.h
 * Purpose: Student Management System with Borrowed Books Tracking
 * 
 * Features:
 * - Student records stored in Singly Linked List
 * - Each student has a linked list of borrowed books
 * - Maximum 3 books per student validation
 * - Complete borrowing history tracking
 * 
 * Data Structures:
 * - BorrowedBookNode: Linked list for books borrowed by one student
 * - StudentNode: Linked list for all students
 * ============================================================================
 */

#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

/**
 * Borrowed Book Node
 * Maintains linked list of books borrowed by a student
 */
struct BorrowedBookNode {
    int bookId;                  // ID of borrowed book
    string bookTitle;            // Title of borrowed book
    string borrowDate;           // Date when borrowed (YYYY-MM-DD format)
    int transactionId;           // Unique transaction ID
    BorrowedBookNode* next;      // Pointer to next borrowed book
    
    // Constructor
    BorrowedBookNode(int id, string title, string date, int txnId) 
        : bookId(id), bookTitle(title), borrowDate(date), 
          transactionId(txnId), next(nullptr) {}
};

/**
 * Student Structure
 * Contains all student information and borrowed books list
 */
struct Student {
    int studentId;               // Unique student identifier
    string name;                 // Student full name
    string department;           // Department/Faculty
    BorrowedBookNode* borrowedBooks;  // Head of borrowed books list
    int borrowedCount;           // Number of books currently borrowed
    
    // Constructor
    Student() : studentId(0), name(""), department(""), 
                borrowedBooks(nullptr), borrowedCount(0) {}
    
    Student(int id, string n, string dept) 
        : studentId(id), name(n), department(dept), 
          borrowedBooks(nullptr), borrowedCount(0) {}
    
    /**
     * Display student information
     */
    void display() const {
        cout << "\n╔════════════════════════════════════════════════════════════╗\n";
        cout << "  Student ID    : " << studentId << "\n";
        cout << "  Name          : " << name << "\n";
        cout << "  Department    : " << department << "\n";
        cout << "  Books Borrowed: " << borrowedCount << " / 3\n";
        cout << "╚════════════════════════════════════════════════════════════╝\n";
    }
    
    /**
     * Display borrowing history
     */
    void displayBorrowedBooks() const {
        if (borrowedBooks == nullptr) {
            cout << "  📚 No books currently borrowed.\n";
            return;
        }
        
        cout << "\n  📚 Currently Borrowed Books:\n";
        cout << "  ┌────────┬──────────────────────────┬──────────────┬────────────┐\n";
        cout << "  │ BookID │ Title                    │ Borrow Date  │ TxnID      │\n";
        cout << "  ├────────┼──────────────────────────┼──────────────┼────────────┤\n";
        
        BorrowedBookNode* current = borrowedBooks;
        while (current != nullptr) {
            cout << "  │ " << current->bookId << "    │ " 
                 << current->bookTitle.substr(0, 24) << " │ "
                 << current->borrowDate << " │ " 
                 << current->transactionId << "     │\n";
            current = current->next;
        }
        cout << "  └────────┴──────────────────────────┴──────────────┴────────────┘\n";
    }
    
    /**
     * Check if student can borrow more books (max 3)
     */
    bool canBorrowMore() const {
        return borrowedCount < 3;
    }
    
    /**
     * Check if student has borrowed a specific book
     */
    bool hasBorrowedBook(int bookId) const {
        BorrowedBookNode* current = borrowedBooks;
        while (current != nullptr) {
            if (current->bookId == bookId) {
                return true;
            }
            current = current->next;
        }
        return false;
    }
};

/**
 * Student Node for Linked List
 * Maintains linked list of all students
 */
struct StudentNode {
    Student student;             // Student data
    StudentNode* next;           // Pointer to next student
    
    // Constructor
    StudentNode(const Student& s) : student(s), next(nullptr) {}
};

/**
 * Student List Class
 * Manages all students using Singly Linked List
 */
class StudentList {
private:
    StudentNode* head;           // Head of student list
    int totalStudents;           // Total number of students
    
    /**
     * Helper to destroy borrowed books list
     */
    void destroyBorrowedBooks(BorrowedBookNode* head);

public:
    // Constructor
    StudentList();
    
    // Destructor
    ~StudentList();
    
    /**
     * Register new student
     * @param student Student to register
     * @return true if successful, false if duplicate ID
     */
    bool registerStudent(const Student& student);
    
    /**
     * Search student by ID
     * @param studentId ID to search
     * @return Pointer to student if found, nullptr otherwise
     */
    Student* searchByID(int studentId);
    
    /**
     * Display all registered students
     */
    void displayAll();
    
    /**
     * Add borrowed book to student's record
     * @param studentId Student ID
     * @param bookId Book ID
     * @param bookTitle Book title
     * @param borrowDate Borrow date
     * @param transactionId Transaction ID
     * @return true if successful
     */
    bool addBorrowedBook(int studentId, int bookId, string bookTitle, 
                        string borrowDate, int transactionId);
    
    /**
     * Remove borrowed book from student's record
     * @param studentId Student ID
     * @param bookId Book ID to remove
     * @return true if successful
     */
    bool removeBorrowedBook(int studentId, int bookId);
    
    /**
     * Update student record
     * @param studentId Student ID to update
     * @param newName New name
     * @param newDept New department
     * @return true if successful
     */
    bool updateStudent(int studentId, string newName, string newDept);
    
    /**
     * Delete student record
     * @param studentId Student ID to delete
     * @return true if successful, false if student has borrowed books
     */
    bool deleteStudent(int studentId);
    
    /**
     * Check if list is empty
     */
    bool isEmpty() const;
    
    /**
     * Get total number of students
     */
    int getCount() const;

    /**
     * Get all students as a vector (for GUI)
     * @return Vector of all students
     */
    vector<Student> getAllStudents();
    
    /**
     * Save all students to file
     * @param filename File to save to
     * @return true if successful
     */
    bool saveToFile(const string& filename);
    
    /**
     * Load students from file
     * @param filename File to load from
     * @return Number of students loaded
     */
    int loadFromFile(const string& filename);
    
    /**
     * Validate student ID format (e.g., must be positive, within range)
     * @param studentId ID to validate
     * @return true if valid
     */
    static bool validateStudentID(int studentId);
};

#endif // STUDENT_H