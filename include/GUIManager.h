/*
 * ============================================================================
 * File: include/GUIManager.h
 * Purpose: GUI Layer for Library Management System using Dear ImGui
 * 
 * Architecture:
 * - Separates GUI (presentation) from business logic
 * - Uses existing classes (BST, StudentList, RequestQueue, TransactionHistory)
 * - No business logic in GUI code
 * - All validation handled by existing classes
 * 
 * Design Pattern: MVC (Model-View-Controller)
 * - Model: Your existing classes (BST, Student, etc.)
 * - View: ImGui rendering functions
 * - Controller: GUIManager (this class)
 * ============================================================================
 */

#ifndef GUIMANAGER_H
#define GUIMANAGER_H

#include "BST.h"
#include "Student.h"
#include "RequestQueue.h"
#include "Transaction.h"
#include <string>
#include <vector>
#include <iostream>
#include <imgui.h> // Required for ImVec4 and UI types
#include "Book.h"
/**
 * GUI Manager Class
 * Handles all ImGui rendering and user interactions
 * Delegates all business logic to existing classes
 */
class GUIManager {
private:
    // References to existing business logic classes
    BST& bookCatalog;
    StudentList& studentList;
    RequestQueueManager& requestQueue;
    TransactionHistory& transactionHistory;
    
    // GUI State Variables (NO business logic here)
    
    // Active window tracking
    enum class ActiveWindow {
        MAIN_MENU,
        BOOK_CATALOG,
        STUDENT_MANAGEMENT,
        BORROW_RETURN,
        REQUEST_QUEUE,
        TRANSACTION_HISTORY
    };
    ActiveWindow activeWindow;
    
    // Book Catalog Form State
    struct BookFormState {
        char bookId[32] = "";
        char title[128] = "";
        char author[128] = "";
        char isbn[64] = "";
        char quantity[32] = "";
        char searchId[32] = "";
        char searchTitle[128] = "";
        bool showAddForm = false;
        bool showSearchById = false;
        bool showSearchByTitle = false;
        bool showUpdateForm = false;
        int selectedBookId = 0;
        std::string statusMessage = "";
        bool statusIsError = false;
    } bookForm;
    
    // Student Management Form State
    struct StudentFormState {
        char studentId[32] = "";
        char name[128] = "";
        char department[128] = "";
        char searchId[32] = "";
        bool showAddForm = false;
        bool showSearchForm = false;
        bool showUpdateForm = false;
        bool showViewBooksForm = false;
        int selectedStudentId = 0;
        std::string statusMessage = "";
        bool statusIsError = false;
    } studentForm;
    
    // Borrow/Return Form State
    struct BorrowReturnState {
        char studentId[32] = "";
        char bookId[32] = "";
        bool showIssueForm = true; // true = issue, false = return
        std::string statusMessage = "";
        bool statusIsError = false;
    } borrowReturnForm;
    
    // Request Queue Form State
    struct RequestQueueState {
        char studentId[32] = "";
        char bookId[32] = "";
        char viewBookId[32] = "";
        bool showAddForm = false;
        bool showCancelForm = false;
        bool showViewForm = false;
        std::string statusMessage = "";
        bool statusIsError = false;
    } requestQueueForm;
    
    // Transaction Filter State
    struct TransactionFilterState {
        char filterStudentId[32] = "";
        char filterBookId[32] = "";
        bool showAll = true;
        bool filterByStudent = false;
        bool filterByBook = false;
    } transactionFilter;
    
    // General UI State
    bool showSaveDialog = false;
    bool showExitDialog = false;
    bool shouldExitApp = false;
    bool shouldSaveData = false;
    std::string globalMessage = "";
    bool globalMessageIsError = false;
    float messageTimer = 0.0f;
    
    // Helper Functions (GUI-related only, NO business logic)
    
    /**
     * Clear form fields helper
     */
    void clearBookForm();
    void clearStudentForm();
    void clearBorrowReturnForm();
    void clearRequestQueueForm();
    
    /**
     * Display status message with color
     */
    void displayStatusMessage(const std::string& message, bool isError);
    void displayGlobalMessage();
    
    /**
     * Input validation helpers (UI-level only)
     */
    bool isValidInteger(const char* str);
    bool isEmptyString(const char* str);

    /**
     * Apply custom UI theme
     */
    void setupTheme();
    
    /**
     * Helper to draw a gradient card for stats
     */
    void drawGradientCard(const char* label, const char* value, const ImVec4& col1, const ImVec4& col2);

    
    /**
     * Individual Window Rendering Functions
     */
    void renderMainMenu();
    void renderBookCatalogWindow();
    void renderStudentManagementWindow();
    void renderBorrowReturnWindow();
    void renderRequestQueueWindow();
    void renderTransactionHistoryWindow();
    
    /**
     * Sub-components for each window
     */
    // Book Catalog sub-components
    void renderBookAddForm();
    void renderBookSearchById();
    void renderBookSearchByTitle();
    void renderBookUpdateForm();
    void renderBookTable(const std::vector<Book>& books);
    
    // Student Management sub-components
    void renderStudentAddForm();
    void renderStudentSearchForm();
    void renderStudentUpdateForm();
    void renderStudentTable(const std::vector<Student>& students);
    void renderStudentBorrowedBooksForm();
    void renderStudentBorrowingHistory(int studentId);
    
    // Borrow/Return sub-components
    void renderIssueBookForm();
    void renderReturnBookForm();
    
    // Request Queue sub-components
    void renderRequestAddForm();
    void renderRequestViewForm();
    void renderAllRequestsTable();
    
    // Transaction History sub-components
    void renderTransactionFilters();
    void renderTransactionTable(const std::vector<Transaction>& transactions);
    
    /**
     * Dialog rendering
     */
    void renderSaveDialog();
    void renderExitDialog();
    
public:
    /**
     * Constructor
     * @param books Reference to BST book catalog
     * @param students Reference to StudentList
     * @param requests Reference to RequestQueueManager
     * @param transactions Reference to TransactionHistory
     */
    GUIManager(BST& books, StudentList& students, 
               RequestQueueManager& requests, TransactionHistory& transactions);
    
    /**
     * Main render function - called every frame
     * This is the only public function needed
     */
    void render();
    
    /**
     * Update function - called every frame for animations/timers
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);
    
    /**
     * Set global message (e.g., from file operations)
     * @param message Message to display
     * @param isError Whether it's an error message
     */
    void setGlobalMessage(const std::string& message, bool isError = false);
    
    /**
     * Check if user wants to exit
     * @return true if exit confirmed
     */
    bool shouldExit() const;
    
    /**
     * Check if user wants to save
     * @return true if save requested
     */
    /**
     * Check if user wants to save
     * @return true if save requested
     */
    bool shouldSave() const;

    /**
     * Reset save flag after handling
     */
    void resetSaveFlag();
};

#endif // GUIMANAGER_H