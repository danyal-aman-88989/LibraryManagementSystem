/*
 * ============================================================================
 * File: src/Student.cpp
 * Purpose: Student Management System Implementation
 * 
 * Implements student linked list and borrowed books tracking
 * ============================================================================
 */

#include "../include/Student.h"
#include <sstream>
#include <iomanip>

// Constructor
StudentList::StudentList() : head(nullptr), totalStudents(0) {}

// Destructor
StudentList::~StudentList() {
    StudentNode* current = head;
    
    while (current != nullptr) {
        StudentNode* temp = current;
        current = current->next;
        
        // Destroy borrowed books list
        destroyBorrowedBooks(temp->student.borrowedBooks);
        
        delete temp;
    }
}

// Helper to destroy borrowed books list
void StudentList::destroyBorrowedBooks(BorrowedBookNode* head) {
    while (head != nullptr) {
        BorrowedBookNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// Register new student
bool StudentList::registerStudent(const Student& student) {
    // Validate student ID
    if (!validateStudentID(student.studentId)) {
        cerr << "❌ Error: Invalid student ID! Must be positive.\n";
        return false;
    }
    
    // Check for duplicate
    if (searchByID(student.studentId) != nullptr) {
        cerr << "❌ Error: Student with ID " << student.studentId << " already registered!\n";
        return false;
    }
    
    // Validate name
    if (student.name.empty()) {
        cerr << "❌ Error: Student name cannot be empty!\n";
        return false;
    }
    
    // Validate department
    if (student.department.empty()) {
        cerr << "❌ Error: Department cannot be empty!\n";
        return false;
    }
    
    // Create new node and insert at head (O(1) insertion)
    StudentNode* newNode = new StudentNode(student);
    newNode->next = head;
    head = newNode;
    totalStudents++;
    
    cout << "✅ Student registered successfully! ID: " << student.studentId << "\n";
    return true;
}

// Search student by ID
Student* StudentList::searchByID(int studentId) {
    StudentNode* current = head;
    
    while (current != nullptr) {
        if (current->student.studentId == studentId) {
            return &(current->student);
        }
        current = current->next;
    }
    
    return nullptr;
}

// Display all students
void StudentList::displayAll() {
    if (isEmpty()) {
        cout << "\n👨‍🎓 No students registered.\n";
        return;
    }
    
    cout << "\n╔═══════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                         REGISTERED STUDENTS                                   ║\n";
    cout << "╠═══════╦══════════════════════════════╦═══════════════════════╦═══════════════╣\n";
    cout << "║  ID   ║ Name                         ║ Department            ║ Books (Max 3) ║\n";
    cout << "╠═══════╬══════════════════════════════╬═══════════════════════╬═══════════════╣\n";
    
    StudentNode* current = head;
    
    while (current != nullptr) {
        cout << "║ " << setw(5) << current->student.studentId << " ║ "
             << setw(28) << left << current->student.name.substr(0, 28) << " ║ "
             << setw(21) << current->student.department.substr(0, 21) << " ║ "
             << setw(13) << (to_string(current->student.borrowedCount) + " / 3") << " ║\n";
        
        current = current->next;
    }
    
    cout << "╚═══════╩══════════════════════════════╩═══════════════════════╩═══════════════╝\n";
    cout << "Total Students: " << totalStudents << "\n";
}

// Add borrowed book to student's record
bool StudentList::addBorrowedBook(int studentId, int bookId, string bookTitle, 
                                  string borrowDate, int transactionId) {
    Student* student = searchByID(studentId);
    
    if (student == nullptr) {
        cerr << "❌ Error: Student not found!\n";
        return false;
    }
    
    // Check if student can borrow more books (max 3)
    if (!student->canBorrowMore()) {
        cerr << "❌ Error: Student has already borrowed maximum (3) books!\n";
        return false;
    }
    
    // Check if student already has this book
    if (student->hasBorrowedBook(bookId)) {
        cerr << "❌ Error: Student already has this book!\n";
        return false;
    }
    
    // Validate inputs
    if (bookTitle.empty()) {
        cerr << "❌ Error: Book title cannot be empty!\n";
        return false;
    }
    
    if (borrowDate.empty()) {
        cerr << "❌ Error: Borrow date cannot be empty!\n";
        return false;
    }
    
    // Create new borrowed book node
    BorrowedBookNode* newNode = new BorrowedBookNode(bookId, bookTitle, borrowDate, transactionId);
    
    // Insert at head of borrowed books list
    newNode->next = student->borrowedBooks;
    student->borrowedBooks = newNode;
    student->borrowedCount++;
    
    return true;
}

// Remove borrowed book from student's record
bool StudentList::removeBorrowedBook(int studentId, int bookId) {
    Student* student = searchByID(studentId);
    
    if (student == nullptr) {
        cerr << "❌ Error: Student not found!\n";
        return false;
    }
    
    // Check if student has any borrowed books
    if (student->borrowedBooks == nullptr) {
        cerr << "❌ Error: Student has no borrowed books!\n";
        return false;
    }
    
    // Check if student has this specific book
    if (!student->hasBorrowedBook(bookId)) {
        cerr << "❌ Error: Student doesn't have this book!\n";
        return false;
    }
    
    // Remove from borrowed books list
    BorrowedBookNode* current = student->borrowedBooks;
    BorrowedBookNode* prev = nullptr;
    
    while (current != nullptr) {
        if (current->bookId == bookId) {
            // Found the book to remove
            if (prev == nullptr) {
                // Removing head
                student->borrowedBooks = current->next;
            } else {
                // Removing middle/end
                prev->next = current->next;
            }
            
            delete current;
            student->borrowedCount--;
            return true;
        }
        
        prev = current;
        current = current->next;
    }
    
    return false;
}

// Update student record
bool StudentList::updateStudent(int studentId, string newName, string newDept) {
    Student* student = searchByID(studentId);
    
    if (student == nullptr) {
        cerr << "❌ Error: Student not found!\n";
        return false;
    }
    
    // Validate new data
    if (newName.empty() || newDept.empty()) {
        cerr << "❌ Error: Name and department cannot be empty!\n";
        return false;
    }
    
    student->name = newName;
    student->department = newDept;
    
    cout << "✅ Student record updated successfully!\n";
    return true;
}

// Delete student record
bool StudentList::deleteStudent(int studentId) {
    Student* student = searchByID(studentId);
    
    if (student == nullptr) {
        cerr << "❌ Error: Student not found!\n";
        return false;
    }
    
    // Check if student has borrowed books
    if (student->borrowedCount > 0) {
        cerr << "❌ Error: Cannot delete student with borrowed books!\n";
        cerr << "   Student has " << student->borrowedCount << " book(s) borrowed.\n";
        cerr << "   Please return all books first.\n";
        return false;
    }
    
    // Remove from linked list
    StudentNode* current = head;
    StudentNode* prev = nullptr;
    
    while (current != nullptr) {
        if (current->student.studentId == studentId) {
            // Found student to delete
            
            if (prev == nullptr) {
                // Deleting head
                head = current->next;
            } else {
                // Deleting middle/end
                prev->next = current->next;
            }
            
            // Clean up borrowed books list (should be empty)
            destroyBorrowedBooks(current->student.borrowedBooks);
            
            delete current;
            totalStudents--;
            
            cout << "✅ Student deleted successfully!\n";
            return true;
        }
        
        prev = current;
        current = current->next;
    }
    
    return false;
}

// Check if empty
bool StudentList::isEmpty() const {
    return head == nullptr;
}

// Get count
int StudentList::getCount() const {
    return totalStudents;
}

// Get all students
vector<Student> StudentList::getAllStudents() {
    vector<Student> students;
    StudentNode* current = head;
    while (current != nullptr) {
        students.push_back(current->student);
        current = current->next;
    }
    return students;
}

// Validate student ID
bool StudentList::validateStudentID(int studentId) {
    // Student ID must be positive
    // Check for reasonable range (e.g., positive integer)
    if (studentId <= 0) {
        return false;
    }
    
    // Previous restriction (1000-999999) removed to allow IDs like 1, 2
    return true;
    
    return true;
}

// Save to file
bool StudentList::saveToFile(const string& filename) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cerr << "❌ Error: Could not open file for writing: " << filename << "\n";
        return false;
    }
    
    StudentNode* current = head;
    
    while (current != nullptr) {
        Student& student = current->student;
        
        // Format: studentId,name,department,borrowedCount
        file << student.studentId << "," 
             << student.name << "," 
             << student.department << "," 
             << student.borrowedCount;
        
        // Append borrowed books
        BorrowedBookNode* bookNode = student.borrowedBooks;
        while (bookNode != nullptr) {
            file << "," << bookNode->bookId 
                 << "," << bookNode->bookTitle 
                 << "," << bookNode->borrowDate 
                 << "," << bookNode->transactionId;
            bookNode = bookNode->next;
        }
        
        file << "\n";
        current = current->next;
    }
    
    file.close();
    cout << "✅ Students saved to file: " << filename << "\n";
    return true;
}

// Load from file
int StudentList::loadFromFile(const string& filename) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        // File doesn't exist yet
        return 0;
    }
    
    int count = 0;
    string line;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string token;
        Student student;
        
        try {
            // Parse: studentId,name,department,borrowedCount
            getline(ss, token, ','); student.studentId = stoi(token);
            getline(ss, student.name, ',');
            getline(ss, student.department, ',');
            getline(ss, token, ','); 
            int borrowedCount = stoi(token);
            
            // Parse borrowed books
            for (int i = 0; i < borrowedCount; i++) {
                int bookId, txnId;
                string bookTitle, borrowDate;
                
                getline(ss, token, ','); bookId = stoi(token);
                getline(ss, bookTitle, ',');
                getline(ss, borrowDate, ',');
                getline(ss, token, ','); txnId = stoi(token);
                
                // Add to student's borrowed list
                BorrowedBookNode* newNode = new BorrowedBookNode(bookId, bookTitle, borrowDate, txnId);
                newNode->next = student.borrowedBooks;
                student.borrowedBooks = newNode;
                student.borrowedCount++;
            }
            
            // Insert student (without validation messages)
            StudentNode* newNode = new StudentNode(student);
            newNode->next = head;
            head = newNode;
            totalStudents++;
            count++;
            
        } catch (const exception& e) {
            cerr << "⚠️  Warning: Skipped invalid line in file.\n";
            continue;
        }
    }
    
    file.close();
    
    if (count > 0) {
        cout << "✅ Loaded " << count << " students from file.\n";
    }
    
    return count;
}