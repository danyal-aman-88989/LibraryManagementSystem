/*
 * ============================================================================
 * File: src/GUIManager.cpp - Part 1
 * Purpose: GUI Manager Implementation - Constructor and Helper Functions
 * ============================================================================
 */

#include "../include/GUIManager.h"
#include "imgui.h"
#include <cstring>
#include <cctype>
#include <sstream>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// Constructor
GUIManager::GUIManager(BST& books, StudentList& students, 
                       RequestQueueManager& requests, TransactionHistory& transactions)
    : bookCatalog(books), studentList(students), 
      requestQueue(requests), transactionHistory(transactions),
      activeWindow(ActiveWindow::MAIN_MENU) {
    // Initialize form states with empty values
    clearBookForm();
    clearStudentForm();
    clearBorrowReturnForm();
    clearRequestQueueForm();
    
    // Apply custom theme
    setupTheme();
}

// ============================================================================
// HELPER FUNCTIONS - Form Clearing
// ============================================================================

void GUIManager::clearBookForm() {
    memset(bookForm.bookId, 0, sizeof(bookForm.bookId));
    memset(bookForm.title, 0, sizeof(bookForm.title));
    memset(bookForm.author, 0, sizeof(bookForm.author));
    memset(bookForm.isbn, 0, sizeof(bookForm.isbn));
    memset(bookForm.quantity, 0, sizeof(bookForm.quantity));
    memset(bookForm.searchId, 0, sizeof(bookForm.searchId));
    memset(bookForm.searchTitle, 0, sizeof(bookForm.searchTitle));
    bookForm.selectedBookId = 0;
    bookForm.statusMessage = "";
    bookForm.statusIsError = false;
}

void GUIManager::clearStudentForm() {
    memset(studentForm.studentId, 0, sizeof(studentForm.studentId));
    memset(studentForm.name, 0, sizeof(studentForm.name));
    memset(studentForm.department, 0, sizeof(studentForm.department));
    memset(studentForm.searchId, 0, sizeof(studentForm.searchId));
    studentForm.selectedStudentId = 0;
    studentForm.statusMessage = "";
    studentForm.statusIsError = false;
}

void GUIManager::clearBorrowReturnForm() {
    memset(borrowReturnForm.studentId, 0, sizeof(borrowReturnForm.studentId));
    memset(borrowReturnForm.bookId, 0, sizeof(borrowReturnForm.bookId));
    borrowReturnForm.statusMessage = "";
    borrowReturnForm.statusIsError = false;
}

void GUIManager::clearRequestQueueForm() {
    memset(requestQueueForm.studentId, 0, sizeof(requestQueueForm.studentId));
    memset(requestQueueForm.bookId, 0, sizeof(requestQueueForm.bookId));
    memset(requestQueueForm.viewBookId, 0, sizeof(requestQueueForm.viewBookId));
    requestQueueForm.statusMessage = "";
    requestQueueForm.statusIsError = false;
}

// ============================================================================
// HELPER FUNCTIONS - Validation
// ============================================================================

bool GUIManager::isValidInteger(const char* str) {
    if (str == nullptr || str[0] == '\0') return false;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) return false;
    }
    
    return true;
}

bool GUIManager::isEmptyString(const char* str) {
    return (str == nullptr || str[0] == '\0' || 
            (str[0] == ' ' && str[1] == '\0'));
}

// ============================================================================
// HELPER FUNCTIONS - Message Display
// ============================================================================

void GUIManager::displayStatusMessage(const std::string& message, bool isError) {
    if (message.empty()) return;
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    if (isError) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.3f, 0.3f, 1.0f)); // Red
        ImGui::TextWrapped("❌ %s", message.c_str());
        ImGui::PopStyleColor();
    } else {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 1.0f, 0.3f, 1.0f)); // Green
        ImGui::TextWrapped("✅ %s", message.c_str());
        ImGui::PopStyleColor();
    }
}

void GUIManager::displayGlobalMessage() {
    if (globalMessage.empty() || messageTimer <= 0.0f) return;
    
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x / 2, 50), 
                           ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | 
                            ImGuiWindowFlags_NoResize |
                            ImGuiWindowFlags_NoMove |
                            ImGuiWindowFlags_NoScrollbar |
                            ImGuiWindowFlags_AlwaysAutoResize;
    
    ImGui::Begin("GlobalMessage", nullptr, flags);
    
    if (globalMessageIsError) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.3f, 0.3f, 1.0f));
    } else {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 1.0f, 0.3f, 1.0f));
    }
    
    ImGui::Text("%s", globalMessage.c_str());
    ImGui::PopStyleColor();
    
    ImGui::End();
}

void GUIManager::setGlobalMessage(const std::string& message, bool isError) {
    globalMessage = message;
    globalMessageIsError = isError;
    messageTimer = 3.0f; // Display for 3 seconds
}

void GUIManager::setupTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    
    // Rounding
    style.WindowRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.PopupRounding = 6.0f;
    style.ScrollbarRounding = 6.0f;
    style.GrabRounding = 6.0f;
    style.TabRounding = 6.0f;
    
    // Spacing
    style.ItemSpacing = ImVec2(10, 8);
    style.FramePadding = ImVec2(8, 6);
    
    // Colors
    ImVec4* colors = style.Colors;
    
    // Backgrounds
    colors[ImGuiCol_WindowBg]       = ImVec4(0.11f, 0.11f, 0.14f, 1.00f); // Dark blue-grey
    colors[ImGuiCol_ChildBg]        = ImVec4(0.13f, 0.13f, 0.16f, 1.00f);
    colors[ImGuiCol_PopupBg]        = ImVec4(0.13f, 0.13f, 0.16f, 1.00f);
    colors[ImGuiCol_Border]         = ImVec4(0.25f, 0.25f, 0.28f, 0.50f);
    colors[ImGuiCol_BorderShadow]   = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    
    // Headers
    colors[ImGuiCol_Header]         = ImVec4(0.20f, 0.20f, 0.25f, 1.00f);
    colors[ImGuiCol_HeaderHovered]  = ImVec4(0.26f, 0.26f, 0.32f, 1.00f);
    colors[ImGuiCol_HeaderActive]   = ImVec4(0.18f, 0.18f, 0.23f, 1.00f);
    
    // Buttons
    colors[ImGuiCol_Button]         = ImVec4(0.20f, 0.20f, 0.25f, 1.00f);
    colors[ImGuiCol_ButtonHovered]  = ImVec4(0.26f, 0.59f, 0.98f, 1.00f); // Action Blue
    colors[ImGuiCol_ButtonActive]   = ImVec4(0.06f, 0.53f, 0.98f, 1.00f);
    
    // Frame BG
    colors[ImGuiCol_FrameBg]        = ImVec4(0.16f, 0.16f, 0.20f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.20f, 0.25f, 1.00f);
    colors[ImGuiCol_FrameBgActive]  = ImVec4(0.24f, 0.24f, 0.30f, 1.00f);
    
    // Text
    colors[ImGuiCol_Text]           = ImVec4(0.90f, 0.90f, 0.95f, 1.00f);
    colors[ImGuiCol_TextDisabled]   = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    
    // Scrollbar
    colors[ImGuiCol_ScrollbarBg]    = ImVec4(0.05f, 0.05f, 0.08f, 0.50f);
    colors[ImGuiCol_ScrollbarGrab]  = ImVec4(0.30f, 0.30f, 0.35f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40f, 0.40f, 0.45f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.60f, 0.60f, 0.65f, 1.00f);
    
    // Setup Main Docking Node (if we had docking, but just window logic for now)
}

void GUIManager::drawGradientCard(const char* label, const char* value, const ImVec4& colorStart, const ImVec4& colorEnd) {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0,0,0,0)); // Transparent child
    ImGui::BeginChild(label, ImVec2(0, 90), false, ImGuiWindowFlags_NoScrollbar);
    
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p_min = ImGui::GetWindowPos();
    ImVec2 p_max = ImVec2(p_min.x + ImGui::GetWindowWidth(), p_min.y + ImGui::GetWindowHeight());
    
    // Draw gradient background
    draw_list->AddRectFilledMultiColor(p_min, p_max, 
        ImGui::ColorConvertFloat4ToU32(colorStart), 
        ImGui::ColorConvertFloat4ToU32(colorEnd), 
        ImGui::ColorConvertFloat4ToU32(colorEnd), 
        ImGui::ColorConvertFloat4ToU32(colorStart)); // Diagonal-ish effect
        
    // Add shine effect (top white line)
    draw_list->AddRect(p_min, p_max, ImGui::ColorConvertFloat4ToU32(ImVec4(1,1,1,0.1f)), 8.0f);
    
    ImGui::SetCursorPos(ImVec2(15, 15));
    ImGui::TextColored(ImVec4(1,1,1,0.8f), "%s", label);
    
    ImGui::SetCursorPos(ImVec2(15, 45));
    ImGui::SetWindowFontScale(1.8f);
    ImGui::TextColored(ImVec4(1,1,1,1), "%s", value);
    ImGui::SetWindowFontScale(1.0f);
    
    ImGui::EndChild();
    ImGui::PopStyleColor();
}

// ============================================================================
// UPDATE FUNCTION
// ============================================================================

void GUIManager::update(float deltaTime) {
    // Update message timer
    if (messageTimer > 0.0f) {
        messageTimer -= deltaTime;
        if (messageTimer < 0.0f) {
            messageTimer = 0.0f;
            globalMessage = "";
        }
    }
}

// ============================================================================
// PUBLIC INTERFACE
// ============================================================================



// ============================================================================
// MAIN RENDER FUNCTION
// ============================================================================

void GUIManager::render() {
    // Display global message overlay
    displayGlobalMessage();
    
    // Render active window
    switch (activeWindow) {
        case ActiveWindow::MAIN_MENU:
            renderMainMenu();
            break;
        case ActiveWindow::BOOK_CATALOG:
            renderBookCatalogWindow();
            break;
        case ActiveWindow::STUDENT_MANAGEMENT:
            renderStudentManagementWindow();
            break;
        case ActiveWindow::BORROW_RETURN:
            renderBorrowReturnWindow();
            break;
        case ActiveWindow::REQUEST_QUEUE:
            renderRequestQueueWindow();
            break;
        case ActiveWindow::TRANSACTION_HISTORY:
            renderTransactionHistoryWindow();
            break;
    }
    
    // Render dialogs (always on top)
    if (showSaveDialog) {
        renderSaveDialog();
    }
    
    if (showExitDialog) {
        renderExitDialog();
    }
}




















/*
 * ============================================================================
 * File: src/GUIManager.cpp - Part 2
 * Purpose: Main Menu and Book Catalog Window Implementation
 * ============================================================================
 */

// ============================================================================
// MAIN MENU WINDOW
// ============================================================================

void GUIManager::renderMainMenu() {
    // Full screen window docking setup
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | 
                            ImGuiWindowFlags_NoResize |
                            ImGuiWindowFlags_NoMove |
                            ImGuiWindowFlags_NoCollapse |
                            ImGuiWindowFlags_NoBringToFrontOnFocus;
                            
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20, 20));
    ImGui::Begin("MainDashboard", nullptr, flags);
    
    // Header
    {
        ImGui::BeginChild("Header", ImVec2(0, 80), false);
        ImGui::SetCursorPos(ImVec2(20, 15));
        ImGui::SetWindowFontScale(2.5f);
        ImGui::TextColored(ImVec4(0.4f, 0.7f, 1.0f, 1.0f), "LIBRARY DASHBOARD");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::SetCursorPos(ImVec2(30, 60));
        ImGui::TextColored(ImVec4(1,1,1,0.5f), "Welcome back, Admin");
        ImGui::EndChild();
    }
    
    ImGui::Spacing();
    
    // Stats Cards Grid
    {
        ImGui::Columns(4, "StatsGrid", false);
        
        drawGradientCard("TOTAL BOOKS", std::to_string(bookCatalog.getCount()).c_str(), 
            ImVec4(0.2f, 0.4f, 0.9f, 0.8f), ImVec4(0.6f, 0.2f, 0.8f, 0.8f));
        ImGui::NextColumn();
        
        drawGradientCard("REGISTERED STUDENTS", std::to_string(studentList.getCount()).c_str(), 
            ImVec4(0.1f, 0.7f, 0.3f, 0.8f), ImVec4(0.1f, 0.5f, 0.6f, 0.8f));
        ImGui::NextColumn();
        
        drawGradientCard("PENDING REQUESTS", std::to_string(requestQueue.getTotalRequests()).c_str(), 
            ImVec4(0.9f, 0.5f, 0.2f, 0.8f), ImVec4(0.9f, 0.3f, 0.1f, 0.8f));
        ImGui::NextColumn();
        
        drawGradientCard("TOTAL TRANSACTIONS", std::to_string(transactionHistory.getTotalCount()).c_str(), 
            ImVec4(0.8f, 0.2f, 0.2f, 0.8f), ImVec4(0.6f, 0.1f, 0.1f, 0.8f));
        ImGui::NextColumn();
        
        ImGui::Columns(1);
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Navigation Grid
    {
        float buttonHeight = 100.0f;
        int columns = 3;
        float spacing = 20.0f;
        float width = (ImGui::GetWindowWidth() - (spacing * (columns + 1))) / columns;
        
        ImGui::Columns(columns, "NavGrid", false);
        
        if (ImGui::Button("MANAGE BOOKS\nInventory System", ImVec2(width, buttonHeight))) {
            activeWindow = ActiveWindow::BOOK_CATALOG;
            clearBookForm();
        }
        ImGui::NextColumn();
        
        if (ImGui::Button("MANAGE STUDENTS\nUser Records", ImVec2(width, buttonHeight))) {
            activeWindow = ActiveWindow::STUDENT_MANAGEMENT;
            clearStudentForm();
        }
        ImGui::NextColumn();
        
        if (ImGui::Button("ISSUE / RETURN\nCirculation", ImVec2(width, buttonHeight))) {
            activeWindow = ActiveWindow::BORROW_RETURN;
            clearBorrowReturnForm();
        }
        
        ImGui::NextColumn();
        ImGui::Dummy(ImVec2(0, 20)); // Row spacing
        
        if (ImGui::Button("REQUEST QUEUE\nWaitlist System", ImVec2(width, buttonHeight))) {
            activeWindow = ActiveWindow::REQUEST_QUEUE;
            clearRequestQueueForm();
        }
        ImGui::NextColumn();
        ImGui::Dummy(ImVec2(0, 20));
        
        if (ImGui::Button("HISTORY\nTransaction Logs", ImVec2(width, buttonHeight))) {
            activeWindow = ActiveWindow::TRANSACTION_HISTORY;
        }
        ImGui::NextColumn();
        ImGui::Dummy(ImVec2(0, 20));
        
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 0.4f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.1f, 0.1f, 0.6f));
        if (ImGui::Button("EXIT SYSTEM\nSafe Shutdown", ImVec2(width, buttonHeight))) {
            shouldExitApp = true;
        }
        ImGui::PopStyleColor(2);
        
        ImGui::Columns(1);
    }
    
    ImGui::End();
    ImGui::PopStyleVar();
}

// ============================================================================
// BOOK CATALOG WINDOW
// ============================================================================

void GUIManager::renderBookCatalogWindow() {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | 
                            ImGuiWindowFlags_NoResize |
                            ImGuiWindowFlags_NoMove;
    
    ImGui::Begin("Book Catalog", nullptr, flags);
    
    // Header with back button
    if (ImGui::Button("⬅ Back to Main Menu")) {
        activeWindow = ActiveWindow::MAIN_MENU;
        clearBookForm();
    }
    
    ImGui::SameLine();
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("BOOK CATALOG Management");
    ImGui::SetWindowFontScale(1.0f);
    
    ImGui::Separator();
    ImGui::Spacing();
    
    // Action buttons
    if (ImGui::Button("Add New Book")) {
        bookForm.showAddForm = !bookForm.showAddForm;
        bookForm.showSearchById = false;
        bookForm.showSearchByTitle = false;
        bookForm.showUpdateForm = false;
        if (bookForm.showAddForm) clearBookForm();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Search by ID")) {
        bookForm.showSearchById = !bookForm.showSearchById;
        bookForm.showAddForm = false;
        bookForm.showSearchByTitle = false;
        bookForm.showUpdateForm = false;
        if (bookForm.showSearchById) clearBookForm();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Search by Title")) {
        bookForm.showSearchByTitle = !bookForm.showSearchByTitle;
        bookForm.showAddForm = false;
        bookForm.showSearchById = false;
        bookForm.showUpdateForm = false;
        if (bookForm.showSearchByTitle) clearBookForm();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Update Quantity")) {
        bookForm.showUpdateForm = !bookForm.showUpdateForm;
        bookForm.showAddForm = false;
        bookForm.showSearchById = false;
        bookForm.showSearchByTitle = false;
        if (bookForm.showUpdateForm) clearBookForm();
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Render active form
    if (bookForm.showAddForm) {
        renderBookAddForm();
    }
    
    if (bookForm.showSearchById) {
        renderBookSearchById();
    }
    
    if (bookForm.showSearchByTitle) {
        renderBookSearchByTitle();
    }
    
    if (bookForm.showUpdateForm) {
        renderBookUpdateForm();
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Display all books table (always visible)
    ImGui::Text("All Books in Catalog:");
    ImGui::Spacing();
    
    std::vector<Book> allBooks = bookCatalog.getAllBooks();
    renderBookTable(allBooks);
    
    ImGui::End();
}

// ============================================================================
// BOOK CATALOG SUB-COMPONENTS
// ============================================================================

void GUIManager::renderBookAddForm() {
    ImGui::BeginChild("AddBookForm", ImVec2(0, 250), true);
    
    ImGui::Text("Add New Book:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Book ID:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##bookId", bookForm.bookId, sizeof(bookForm.bookId));
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Title:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##title", bookForm.title, sizeof(bookForm.title));
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Author:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##author", bookForm.author, sizeof(bookForm.author));
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("ISBN:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##isbn", bookForm.isbn, sizeof(bookForm.isbn));
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Quantity:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(150);
    ImGui::InputText("##quantity", bookForm.quantity, sizeof(bookForm.quantity));
    
    ImGui::Spacing();
    
    // Validation and submit button
    bool canSubmit = isValidInteger(bookForm.bookId) && 
                     !isEmptyString(bookForm.title) &&
                     !isEmptyString(bookForm.author) &&
                     isValidInteger(bookForm.quantity);
    
    if (!canSubmit) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("Add Book", ImVec2(120, 30))) {
        // Call business logic (existing class method)
        int id = std::stoi(bookForm.bookId);
        int qty = std::stoi(bookForm.quantity);
        
        Book newBook(id, bookForm.title, bookForm.author, bookForm.isbn, qty);
        
        if (bookCatalog.addBook(newBook)) {
            bookForm.statusMessage = "Book added successfully!";
            bookForm.statusIsError = false;
            clearBookForm();
        } else {
            bookForm.statusMessage = "Failed to add book. Book ID may already exist.";
            bookForm.statusIsError = true;
        }
    }
    
    if (!canSubmit) {
        ImGui::EndDisabled();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Clear", ImVec2(120, 30))) {
        clearBookForm();
    }
    
    // Display status message
    displayStatusMessage(bookForm.statusMessage, bookForm.statusIsError);
    
    ImGui::EndChild();
}

void GUIManager::renderBookSearchById() {
    ImGui::BeginChild("SearchBookById", ImVec2(0, 150), true);
    
    ImGui::Text("Search Book by ID:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Book ID:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##searchId", bookForm.searchId, sizeof(bookForm.searchId));
    
    ImGui::Spacing();
    
    bool canSearch = isValidInteger(bookForm.searchId);
    
    if (!canSearch) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("Search", ImVec2(120, 30))) {
        int id = std::stoi(bookForm.searchId);
        Book* book = bookCatalog.searchByID(id);
        
        if (book != nullptr) {
            bookForm.statusMessage = "Book found! Details displayed below.";
            bookForm.statusIsError = false;
            bookForm.selectedBookId = id;
        } else {
            bookForm.statusMessage = "Book not found!";
            bookForm.statusIsError = true;
            bookForm.selectedBookId = 0;
        }
    }
    
    if (!canSearch) {
        ImGui::EndDisabled();
    }
    
    displayStatusMessage(bookForm.statusMessage, bookForm.statusIsError);
    
    // Display found book if any
    if (bookForm.selectedBookId > 0) {
        Book* book = bookCatalog.searchByID(bookForm.selectedBookId);
        if (book != nullptr) {
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Text("ID: %d | Title: %s | Author: %s | Qty: %d | Avail: %d", 
                       book->bookId, book->title.c_str(), book->author.c_str(),
                       book->quantity, book->availableCount);
        }
    }
    
    ImGui::EndChild();
}

void GUIManager::renderBookSearchByTitle() {
    ImGui::BeginChild("SearchBookByTitle", ImVec2(0, 200), true);
    
    ImGui::Text("Search Books by Title:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Title (partial):"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##searchTitle", bookForm.searchTitle, sizeof(bookForm.searchTitle));
    
    ImGui::Spacing();
    
    if (ImGui::Button("Search", ImVec2(120, 30))) {
        std::vector<Book> results = bookCatalog.searchByTitle(bookForm.searchTitle);
        
        if (!results.empty()) {
            bookForm.statusMessage = "Found " + std::to_string(results.size()) + " book(s)";
            bookForm.statusIsError = false;
        } else {
            bookForm.statusMessage = "No books found with that title.";
            bookForm.statusIsError = true;
        }
    }
    
    displayStatusMessage(bookForm.statusMessage, bookForm.statusIsError);
    
    ImGui::EndChild();
}

void GUIManager::renderBookUpdateForm() {
    ImGui::BeginChild("UpdateBook", ImVec2(0, 180), true);
    
    ImGui::Text("Update Book Quantity:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Book ID:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##updateBookId", bookForm.searchId, sizeof(bookForm.searchId));
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("New Quantity:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##newQuantity", bookForm.quantity, sizeof(bookForm.quantity));
    
    ImGui::Spacing();
    
    bool canUpdate = isValidInteger(bookForm.searchId) && isValidInteger(bookForm.quantity);
    
    if (!canUpdate) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("Update", ImVec2(120, 30))) {
        int id = std::stoi(bookForm.searchId);
        int newQty = std::stoi(bookForm.quantity);
        
        if (bookCatalog.updateQuantity(id, newQty)) {
            bookForm.statusMessage = "Book quantity updated successfully!";
            bookForm.statusIsError = false;
            clearBookForm();
        } else {
            bookForm.statusMessage = "Failed to update. Book may not exist or quantity invalid.";
            bookForm.statusIsError = true;
        }
    }
    
    if (!canUpdate) {
        ImGui::EndDisabled();
    }
    
    displayStatusMessage(bookForm.statusMessage, bookForm.statusIsError);
    
    ImGui::EndChild();
}

void GUIManager::renderBookTable(const std::vector<Book>& books) {
    if (books.empty()) {
        ImGui::Text("No books in catalog.");
        return;
    }
    
    ImGuiTableFlags flags = ImGuiTableFlags_Borders | 
                           ImGuiTableFlags_RowBg | 
                           ImGuiTableFlags_ScrollY |
                           ImGuiTableFlags_Sortable |
                           ImGuiTableFlags_Resizable | 
                           ImGuiTableFlags_Reorderable |
                           ImGuiTableFlags_Hideable;
    
    if (ImGui::BeginTable("BooksTable", 6, flags, ImVec2(0, 300))) {
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableSetupColumn("Title", ImGuiTableColumnFlags_WidthStretch, 2.0f);
        ImGui::TableSetupColumn("Author", ImGuiTableColumnFlags_WidthStretch, 1.5f);
        ImGui::TableSetupColumn("ISBN", ImGuiTableColumnFlags_WidthFixed, 100);
        ImGui::TableSetupColumn("Total", ImGuiTableColumnFlags_WidthFixed, 50);
        ImGui::TableSetupColumn("Available", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        
        for (const auto& book : books) {
            ImGui::TableNextRow();
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", book.bookId);
            
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", book.title.c_str());
            
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", book.author.c_str());
            
            ImGui::TableNextColumn();
            ImGui::Text("%s", book.isbn.c_str());
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", book.quantity);
            
            ImGui::TableNextColumn();
            if (book.availableCount > 0) {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 1.0f, 0.3f, 1.0f));
                ImGui::Text("%d", book.availableCount);
                ImGui::PopStyleColor();
            } else {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.3f, 0.3f, 1.0f));
                ImGui::Text("0 (Unavailable)");
                ImGui::PopStyleColor();
            }
        }
        
        ImGui::EndTable();
    }
}



/*
 * ============================================================================
 * File: src/GUIManager.cpp - Part 3
 * Purpose: Student Management, Borrow/Return, Request Queue, Transaction History, and Dialogs
 * ============================================================================
 */

// ============================================================================
// STUDENT MANAGEMENT WINDOW
// ============================================================================

void GUIManager::renderStudentManagementWindow() {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | 
                            ImGuiWindowFlags_NoResize |
                            ImGuiWindowFlags_NoMove;
    
    ImGui::Begin("Student Management", nullptr, flags);
    
    // Header with back button
    if (ImGui::Button("⬅ Back to Main Menu")) {
        activeWindow = ActiveWindow::MAIN_MENU;
        clearStudentForm();
    }
    
    ImGui::SameLine();
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("STUDENT MANAGEMENT");
    ImGui::SetWindowFontScale(1.0f);
    
    ImGui::Separator();
    ImGui::Spacing();
    
    // Action buttons
    if (ImGui::Button("Add New Student")) {
        studentForm.showAddForm = !studentForm.showAddForm;
        studentForm.showSearchForm = false;
        studentForm.showViewBooksForm = false;
        if (studentForm.showAddForm) clearStudentForm();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Search Student")) {
        studentForm.showSearchForm = !studentForm.showSearchForm;
        studentForm.showAddForm = false;
        studentForm.showViewBooksForm = false;
        if (studentForm.showSearchForm) clearStudentForm();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("View Borrowed Books")) {
        studentForm.showViewBooksForm = !studentForm.showViewBooksForm;
        studentForm.showAddForm = false;
        studentForm.showSearchForm = false;
        if (studentForm.showViewBooksForm) clearStudentForm();
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Render active forms
    if (studentForm.showAddForm) {
        renderStudentAddForm();
    }
    
    if (studentForm.showSearchForm) {
        renderStudentSearchForm();
    }
    
    if (studentForm.showViewBooksForm) {
        renderStudentBorrowedBooksForm();
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Display all students table
    ImGui::Text("All Registered Students:");
    ImGui::Spacing();
    
    std::vector<Student> allStudents = studentList.getAllStudents();
    renderStudentTable(allStudents);
    
    ImGui::End();
}

void GUIManager::renderStudentAddForm() {
    ImGui::BeginChild("AddStudentForm", ImVec2(0, 220), true);
    
    ImGui::Text("Add New Student:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Student ID:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##studentId", studentForm.studentId, sizeof(studentForm.studentId));
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Name:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##name", studentForm.name, sizeof(studentForm.name));
    
    ImGui::AlignTextToFramePadding();
    ImGui::Text("Department:"); ImGui::SameLine(120);
    ImGui::SetNextItemWidth(300);
    ImGui::InputText("##department", studentForm.department, sizeof(studentForm.department));
    
    ImGui::Spacing();
    
    bool canSubmit = isValidInteger(studentForm.studentId) && 
                     !isEmptyString(studentForm.name) &&
                     !isEmptyString(studentForm.department);
    
    if (!canSubmit) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("Add Student", ImVec2(120, 30))) {
        int id = std::stoi(studentForm.studentId);
        Student newStudent(id, studentForm.name, studentForm.department);
        
        if (studentList.registerStudent(newStudent)) {
            studentForm.statusMessage = "Student added successfully!";
            studentForm.statusIsError = false;
            clearStudentForm();
        } else {
            studentForm.statusMessage = "Failed to add student. Student ID may already exist.";
            studentForm.statusIsError = true;
        }
    }
    
    if (!canSubmit) {
        ImGui::EndDisabled();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Clear", ImVec2(120, 30))) {
        clearStudentForm();
    }
    
    displayStatusMessage(studentForm.statusMessage, studentForm.statusIsError);
    
    ImGui::EndChild();
}

void GUIManager::renderStudentSearchForm() {
    ImGui::BeginChild("SearchStudent", ImVec2(0, 150), true);
    
    ImGui::Text("Search Student by ID:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::Text("Student ID:"); ImGui::SameLine(150);
    ImGui::InputText("##searchStudentId", studentForm.searchId, sizeof(studentForm.searchId));
    
    ImGui::Spacing();
    
    bool canSearch = isValidInteger(studentForm.searchId);
    
    if (!canSearch) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("Search", ImVec2(120, 30))) {
        int id = std::stoi(studentForm.searchId);
        Student* student = studentList.searchByID(id);
        
        if (student != nullptr) {
            studentForm.statusMessage = "Student found! Details displayed below.";
            studentForm.statusIsError = false;
            studentForm.selectedStudentId = id;
        } else {
            studentForm.statusMessage = "Student not found!";
            studentForm.statusIsError = true;
            studentForm.selectedStudentId = 0;
        }
    }
    
    if (!canSearch) {
        ImGui::EndDisabled();
    }
    
    displayStatusMessage(studentForm.statusMessage, studentForm.statusIsError);
    
    // Display found student if any
    if (studentForm.selectedStudentId > 0) {
        Student* student = studentList.searchByID(studentForm.selectedStudentId);
        if (student != nullptr) {
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Text("ID: %d | Name: %s | Dept: %s | Books Borrowed: %d", 
                       student->studentId, student->name.c_str(), 
                       student->department.c_str(), student->borrowedCount);
        }
    }
    
    ImGui::EndChild();
}


void GUIManager::renderStudentBorrowedBooksForm() {
    ImGui::BeginChild("ViewBorrowedBooks", ImVec2(0, 300), true);
    
    ImGui::Text("View Student's Borrowed Books:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::Text("Student ID:"); ImGui::SameLine(150);
    ImGui::InputText("##viewStudentId", studentForm.searchId, sizeof(studentForm.searchId));
    
    ImGui::Spacing();
    
    bool canView = isValidInteger(studentForm.searchId);
    
    if (!canView) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("View Books", ImVec2(120, 30))) {
        int id = std::stoi(studentForm.searchId);
        Student* student = studentList.searchByID(id);
        
        if (student != nullptr) {
            if (student->borrowedCount == 0) {
                studentForm.statusMessage = "This student has no borrowed books.";
                studentForm.statusIsError = false;
            } else {
                studentForm.statusMessage = "Borrowed books displayed below.";
                studentForm.statusIsError = false;
            }
            studentForm.selectedStudentId = id;
        } else {
            studentForm.statusMessage = "Student not found!";
            studentForm.statusIsError = true;
            studentForm.selectedStudentId = 0;
        }
    }
    
    if (!canView) {
        ImGui::EndDisabled();
    }
    
    displayStatusMessage(studentForm.statusMessage, studentForm.statusIsError);
    
    // Display borrowed books if any
    if (studentForm.selectedStudentId > 0) {
        Student* student = studentList.searchByID(studentForm.selectedStudentId);
        if (student != nullptr && student->borrowedCount > 0) {
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::Text("Borrowed Books:");
            
            ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg;
            
            if (ImGui::BeginTable("BorrowedBooksTable", 2, flags)) {
                ImGui::TableSetupColumn("Book ID", ImGuiTableColumnFlags_WidthFixed, 100);
                ImGui::TableSetupColumn("Book Title", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableHeadersRow();
                
                BorrowedBookNode* current = student->borrowedBooks;
                while (current != nullptr) {
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", current->bookId);
                    
                    ImGui::TableNextColumn();
                    ImGui::TextWrapped("%s", current->bookTitle.c_str());
                    
                    current = current->next;
                }
                
                ImGui::EndTable();
            }
        }
    }
    
    ImGui::EndChild();
}

void GUIManager::renderStudentTable(const std::vector<Student>& students) {
    if (students.empty()) {
        ImGui::Text("No students registered.");
        return;
    }
    
    ImGuiTableFlags flags = ImGuiTableFlags_Borders | 
                           ImGuiTableFlags_RowBg | 
                           ImGuiTableFlags_ScrollY |
                           ImGuiTableFlags_Sortable;
    
    if (ImGui::BeginTable("StudentsTable", 4, flags, ImVec2(0, 300))) {
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Department", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Books Borrowed", ImGuiTableColumnFlags_WidthFixed, 120);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        
        for (const auto& student : students) {
            ImGui::TableNextRow();
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", student.studentId);
            
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", student.name.c_str());
            
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", student.department.c_str());
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", student.borrowedCount);
        }
        
        ImGui::EndTable();
    }
}

// ============================================================================
// BORROW / RETURN WINDOW
// ============================================================================

void GUIManager::renderBorrowReturnWindow() {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | 
                            ImGuiWindowFlags_NoResize |
                            ImGuiWindowFlags_NoMove;
    
    ImGui::Begin("Borrow Return", nullptr, flags);
    
    // Header with back button
    if (ImGui::Button("⬅ Back to Main Menu")) {
        activeWindow = ActiveWindow::MAIN_MENU;
        clearBorrowReturnForm();
    }
    
    ImGui::SameLine();
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("BORROW / RETURN BOOKS");
    ImGui::SetWindowFontScale(1.0f);
    
    ImGui::Separator();
    ImGui::Spacing();
    
    // Two columns layout
    ImGui::Columns(2, "BorrowReturnColumns", true);
    
    // LEFT COLUMN - BORROW
    ImGui::BeginChild("BorrowSection", ImVec2(0, 300), true);
    
    ImGui::Text("Borrow Book:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::Text("Student ID:"); ImGui::SameLine(150);
    ImGui::InputText("##borrowStudentId", borrowReturnForm.studentId, sizeof(borrowReturnForm.studentId));
    
    ImGui::Text("Book ID:"); ImGui::SameLine(150);
    ImGui::InputText("##borrowBookId", borrowReturnForm.bookId, sizeof(borrowReturnForm.bookId));
    
    ImGui::Spacing();
    
    bool canBorrow = isValidInteger(borrowReturnForm.studentId) && 
                     isValidInteger(borrowReturnForm.bookId);
    
    if (!canBorrow) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("Borrow Book", ImVec2(150, 35))) {
        int studentId = std::stoi(borrowReturnForm.studentId);
        int bookId = std::stoi(borrowReturnForm.bookId);
        
        Student* student = studentList.searchByID(studentId);
        Book* book = bookCatalog.searchByID(bookId);
        
        if (student == nullptr) {
            borrowReturnForm.statusMessage = "Error: Student not found!";
            borrowReturnForm.statusIsError = true;
        } else if (book == nullptr) {
            borrowReturnForm.statusMessage = "Error: Book not found!";
            borrowReturnForm.statusIsError = true;
        } else if (book->availableCount <= 0) {
            borrowReturnForm.statusMessage = "Error: Book is not available. All copies are borrowed.";
            borrowReturnForm.statusIsError = true;
        } else {
            // Perform borrow operation
            if (book->borrowBook()) {
                // Record transaction
                string date = TransactionHistory::getCurrentDate();
                string time = TransactionHistory::getCurrentTime();
                int txnId = transactionHistory.recordTransaction(studentId, student->name, bookId, book->title, date, time, BORROW);
                
                // Add to student record
                studentList.addBorrowedBook(studentId, bookId, book->title, date, txnId);
                
                borrowReturnForm.statusMessage = "Book borrowed successfully!";
                borrowReturnForm.statusIsError = false;
                
                setGlobalMessage("✅ Book borrowed successfully!", false);
                clearBorrowReturnForm();
            } else {
                borrowReturnForm.statusMessage = "Error: Failed to borrow book (internal error)!";
                borrowReturnForm.statusIsError = true;
            }
        }
    }
    
    if (!canBorrow) {
        ImGui::EndDisabled();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Clear", ImVec2(80, 35))) {
        clearBorrowReturnForm();
    }
    
    displayStatusMessage(borrowReturnForm.statusMessage, borrowReturnForm.statusIsError);
    
    ImGui::EndChild();
    
    // RIGHT COLUMN - RETURN
    ImGui::NextColumn();
    
    ImGui::BeginChild("ReturnSection", ImVec2(0, 300), true);
    
    ImGui::Text("Return Book:");
    ImGui::Separator();
    ImGui::Spacing();
    
    static char returnStudentId[32] = "";
    static char returnBookId[32] = "";
    static std::string returnStatusMessage = "";
    static bool returnStatusIsError = false;
    
    ImGui::Text("Student ID:"); ImGui::SameLine(150);
    ImGui::InputText("##returnStudentId", returnStudentId, sizeof(returnStudentId));
    
    ImGui::Text("Book ID:"); ImGui::SameLine(150);
    ImGui::InputText("##returnBookId", returnBookId, sizeof(returnBookId));
    
    ImGui::Spacing();
    
    bool canReturn = isValidInteger(returnStudentId) && 
                     isValidInteger(returnBookId);
    
    if (!canReturn) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("Return Book", ImVec2(150, 35))) {
        int studentId = std::stoi(returnStudentId);
        int bookId = std::stoi(returnBookId);
        
        Student* student = studentList.searchByID(studentId);
        Book* book = bookCatalog.searchByID(bookId);
        
        if (student == nullptr) {
            returnStatusMessage = "Error: Student not found!";
            returnStatusIsError = true;
        } else if (book == nullptr) {
            returnStatusMessage = "Error: Book not found!";
            returnStatusIsError = true;
        } else if (!student->hasBorrowedBook(bookId)) {
            returnStatusMessage = "Error: Student has not borrowed this book!";
            returnStatusIsError = true;
        } else {
            // Perform return operation
            book->returnBook(); // Restores quantity
            
            // Remove from student record
            studentList.removeBorrowedBook(studentId, bookId);
            
            // Record transaction
            string date = TransactionHistory::getCurrentDate();
            string time = TransactionHistory::getCurrentTime();
            transactionHistory.recordTransaction(studentId, student->name, bookId, book->title, date, time, RETURN);
            
            // Check requests logic here - simplified to just notifications or auto-assign if needed
            // For now, we just notify if requests exist
            if (requestQueue.hasRequests(bookId)) {
                 setGlobalMessage("✅ Book returned! Note: Pending requests exist for this book.", false);
            } else {
                 setGlobalMessage("✅ Book returned successfully!", false);
            }
            
            returnStatusMessage = "Book returned successfully!";
            returnStatusIsError = false;
            
            memset(returnStudentId, 0, sizeof(returnStudentId));
            memset(returnBookId, 0, sizeof(returnBookId));
        }
    }
    
    if (!canReturn) {
        ImGui::EndDisabled();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Clear##Return", ImVec2(80, 35))) {
        memset(returnStudentId, 0, sizeof(returnStudentId));
        memset(returnBookId, 0, sizeof(returnBookId));
        returnStatusMessage = "";
    }
    
    displayStatusMessage(returnStatusMessage, returnStatusIsError);
    
    ImGui::EndChild();
    
    ImGui::Columns(1);
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Quick stats
    ImGui::Text("Quick Statistics:");
    ImGui::Indent();
    ImGui::Text("Total Books in System: %d", bookCatalog.getCount());
    ImGui::Text("Total Students: %d", studentList.getCount());
    
    // Calculate borrowed books
    int totalBorrowed = 0;
    std::vector<Student> allStudents = studentList.getAllStudents();
    for (const auto& student : allStudents) {
        totalBorrowed += student.borrowedCount;
    }
    ImGui::Text("Currently Borrowed: %d", totalBorrowed);
    ImGui::Unindent();
    
    ImGui::End();
}

// ============================================================================
// REQUEST QUEUE WINDOW
// ============================================================================

void GUIManager::renderRequestQueueWindow() {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | 
                            ImGuiWindowFlags_NoResize |
                            ImGuiWindowFlags_NoMove;
    
    ImGui::Begin("Request Queue", nullptr, flags);
    
    // Header with back button
    if (ImGui::Button("⬅ Back to Main Menu")) {
        activeWindow = ActiveWindow::MAIN_MENU;
        clearRequestQueueForm();
    }
    
    ImGui::SameLine();
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("REQUEST QUEUE MANAGEMENT");
    ImGui::SetWindowFontScale(1.0f);
    
    ImGui::Separator();
    ImGui::Spacing();
    
    // Action buttons
    if (ImGui::Button("Add Request")) {
        requestQueueForm.showAddForm = !requestQueueForm.showAddForm;
        requestQueueForm.showViewForm = false;
        if (requestQueueForm.showAddForm) clearRequestQueueForm();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("View Queue for Book")) {
        requestQueueForm.showViewForm = !requestQueueForm.showViewForm;
        requestQueueForm.showAddForm = false;
        if (requestQueueForm.showViewForm) clearRequestQueueForm();
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Render active forms
    if (requestQueueForm.showAddForm) {
        renderRequestAddForm();
    }
    
    if (requestQueueForm.showViewForm) {
        renderRequestViewForm();
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Display statistics
    ImGui::Text("Queue Statistics:");
    ImGui::Indent();
    ImGui::Text("Total Pending Requests: %d", requestQueue.getTotalRequests());
    ImGui::Unindent();
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Display all pending requests
    ImGui::Text("All Pending Requests:");
    ImGui::Spacing();
    
    renderAllRequestsTable();
    
    ImGui::End();
}

void GUIManager::renderRequestAddForm() {
    ImGui::BeginChild("AddRequest", ImVec2(0, 220), true);
    
    ImGui::Text("Add Book Request:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::Text("Student ID:"); ImGui::SameLine(150);
    ImGui::InputText("##reqStudentId", requestQueueForm.studentId, sizeof(requestQueueForm.studentId));
    
    ImGui::Text("Book ID:"); ImGui::SameLine(150);
    ImGui::InputText("##reqBookId", requestQueueForm.bookId, sizeof(requestQueueForm.bookId));
    
    ImGui::Spacing();
    
    bool canSubmit = isValidInteger(requestQueueForm.studentId) && 
                     isValidInteger(requestQueueForm.bookId);
    
    if (!canSubmit) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("Add Request", ImVec2(120, 30))) {
        int studentId = std::stoi(requestQueueForm.studentId);
        int bookId = std::stoi(requestQueueForm.bookId);
        
        Student* student = studentList.searchByID(studentId);
        Book* book = bookCatalog.searchByID(bookId);
        
        if (student == nullptr) {
            requestQueueForm.statusMessage = "Error: Student not found!";
            requestQueueForm.statusIsError = true;
        } else if (book == nullptr) {
            requestQueueForm.statusMessage = "Error: Book not found!";
            requestQueueForm.statusIsError = true;
        } else {
            string date = TransactionHistory::getCurrentDate();
            if (requestQueue.addRequest(bookId, book->title, studentId, student->name, date)) {
                requestQueueForm.statusMessage = "Request added successfully!";
                requestQueueForm.statusIsError = false;
                
                setGlobalMessage("✅ Request added to queue!", false);
                clearRequestQueueForm();
            } else {
                requestQueueForm.statusMessage = "Error: Failed to add request!";
                requestQueueForm.statusIsError = true;
            }
        }
    }
    
    if (!canSubmit) {
        ImGui::EndDisabled();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Clear", ImVec2(120, 30))) {
        clearRequestQueueForm();
    }
    
    displayStatusMessage(requestQueueForm.statusMessage, requestQueueForm.statusIsError);
    
    ImGui::EndChild();
}

void GUIManager::renderRequestViewForm() {
    ImGui::BeginChild("ViewRequests", ImVec2(0, 350), true);
    
    ImGui::Text("View Requests for Book:");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::Text("Book ID:"); ImGui::SameLine(150);
    ImGui::InputText("##viewBookId", requestQueueForm.viewBookId, sizeof(requestQueueForm.viewBookId));
    
    ImGui::Spacing();
    
    bool canView = isValidInteger(requestQueueForm.viewBookId);
    
    if (!canView) {
        ImGui::BeginDisabled();
    }
    
    if (ImGui::Button("View Queue", ImVec2(120, 30))) {
        int bookId = std::stoi(requestQueueForm.viewBookId);
        Book* book = bookCatalog.searchByID(bookId);
        
        if (book == nullptr) {
            requestQueueForm.statusMessage = "Error: Book not found!";
            requestQueueForm.statusIsError = true;
        } else {
            std::vector<RequestQueueManager::RequestView> requests = requestQueue.getRequestsForBook(bookId);
            if (requests.empty()) {
                requestQueueForm.statusMessage = "No pending requests for this book.";
                requestQueueForm.statusIsError = false;
            } else {
                requestQueueForm.statusMessage = "Requests displayed below.";
                requestQueueForm.statusIsError = false;
            }
        }
    }
    
    if (!canView) {
        ImGui::EndDisabled();
    }
    
    displayStatusMessage(requestQueueForm.statusMessage, requestQueueForm.statusIsError);
    
    // Display requests for the book
    if (canView && !isEmptyString(requestQueueForm.viewBookId)) {
        int bookId = std::stoi(requestQueueForm.viewBookId);
        std::vector<RequestQueueManager::RequestView> requests = requestQueue.getRequestsForBook(bookId);
        
        if (!requests.empty()) {
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::Text("Pending Requests (in queue order):");
            
            ImGuiTableFlags tableFlags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg;
            
            if (ImGui::BeginTable("RequestsTable", 3, tableFlags)) {
                ImGui::TableSetupColumn("Position", ImGuiTableColumnFlags_WidthFixed, 80);
                ImGui::TableSetupColumn("Student ID", ImGuiTableColumnFlags_WidthFixed, 100);
                ImGui::TableSetupColumn("Student Name", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableHeadersRow();
                
                int position = 1;
                for (const auto& request : requests) {
                    Student* student = studentList.searchByID(request.studentId);
                    
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::Text("#%d", position++);
                    
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", request.studentId);
                    
                    ImGui::TableNextColumn();
                    if (student != nullptr) {
                        ImGui::Text("%s", student->name.c_str());
                    } else {
                        ImGui::TextDisabled("(Student not found)");
                    }
                }
                
                ImGui::EndTable();
            }
        }
    }
    
    ImGui::EndChild();
}



void GUIManager::renderAllRequestsTable() {
    std::vector<RequestQueueManager::RequestView> allRequests = requestQueue.getAllRequests();
    
    if (allRequests.empty()) {
        ImGui::Text("No pending requests in the system.");
        return;
    }
    
    ImGuiTableFlags flags = ImGuiTableFlags_Borders | 
                           ImGuiTableFlags_RowBg | 
                           ImGuiTableFlags_ScrollY;
    
    if (ImGui::BeginTable("AllRequestsTable", 5, flags, ImVec2(0, 300))) {
        ImGui::TableSetupColumn("Pos", ImGuiTableColumnFlags_WidthFixed, 40);
        ImGui::TableSetupColumn("Book", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Student ID", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Student Name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 100);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        
        for (const auto& req : allRequests) {
            ImGui::TableNextRow();
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", req.position);
            
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s (ID: %d)", req.bookTitle.c_str(), req.bookId);
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", req.studentId);
            
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", req.studentName.c_str());
            
            ImGui::TableNextColumn();
            ImGui::Text("%s", req.requestDate.c_str());
        }
        
        ImGui::EndTable();
    }
}


// ============================================================================
// TRANSACTION HISTORY WINDOW
// ============================================================================

void GUIManager::renderTransactionHistoryWindow() {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, ImGui::GetIO().DisplaySize.y));
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | 
                            ImGuiWindowFlags_NoResize |
                            ImGuiWindowFlags_NoMove;
    
    ImGui::Begin("Transaction History", nullptr, flags);
    
    // Header with back button
    if (ImGui::Button("⬅ Back to Main Menu")) {
        activeWindow = ActiveWindow::MAIN_MENU;
    }
    
    ImGui::SameLine();
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("TRANSACTION HISTORY");
    ImGui::SetWindowFontScale(1.0f);
    
    ImGui::Separator();
    ImGui::Spacing();
    
    // Statistics
    ImGui::Text("📈 Statistics:");
    ImGui::Indent();
    ImGui::Text("Total Transactions: %d", transactionHistory.getTotalCount());
    // Stats are calculated below or we can show them if calculated
    // For now we will calculate them in the filter loop or use placeholders logic that is updated
    // ImGui::Text("Total Borrows: %d", totalBorrows); // moved logic down

    ImGui::Unindent();
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Filter options
    static char filterStudentId[32] = "";
    static char filterBookId[32] = "";
    static int filterType = 0; // 0 = All, 1 = Borrow, 2 = Return
    
    ImGui::Text("🔍 Filter Options:");
    ImGui::Spacing();
    
    ImGui::Text("Student ID:"); ImGui::SameLine(150);
    ImGui::InputText("##filterStudent", filterStudentId, sizeof(filterStudentId));
    
    ImGui::Text("Book ID:"); ImGui::SameLine(150);
    ImGui::InputText("##filterBook", filterBookId, sizeof(filterBookId));
    
    ImGui::Text("Transaction Type:"); ImGui::SameLine(150);
    ImGui::RadioButton("All", &filterType, 0); ImGui::SameLine();
    ImGui::RadioButton("Borrow", &filterType, 1); ImGui::SameLine();
    ImGui::RadioButton("Return", &filterType, 2);
    
    ImGui::Spacing();
    
    if (ImGui::Button("Clear Filters", ImVec2(120, 30))) {
        memset(filterStudentId, 0, sizeof(filterStudentId));
        memset(filterBookId, 0, sizeof(filterBookId));
        filterType = 0;
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Apply filters
    std::vector<Transaction> transactions;
    std::vector<Transaction> allTransactions = transactionHistory.getAllTransactions();
    
    // Calculate stats
    int totalBorrows = 0;
    int totalReturns = 0;
    for (const auto& t : allTransactions) {
        if (t.type == BORROW) totalBorrows++;
        else totalReturns++;
    }

    bool hasStudentFilter = isValidInteger(filterStudentId);
    bool hasBookFilter = isValidInteger(filterBookId);
    int fStudentId = hasStudentFilter ? std::stoi(filterStudentId) : 0;
    int fBookId = hasBookFilter ? std::stoi(filterBookId) : 0;
    
    for (const auto& trans : allTransactions) {
        bool matchStudent = (!hasStudentFilter) || (trans.studentId == fStudentId);
        bool matchBook = (!hasBookFilter) || (trans.bookId == fBookId);
        
        if (matchStudent && matchBook) {
            transactions.push_back(trans);
        }
    }
    
    // Apply type filter
    // Apply type filter
    if (filterType != 0) {
        TransactionType typeFilter = (filterType == 1) ? BORROW : RETURN;
        std::vector<Transaction> filteredTransactions;
        for (const auto& trans : transactions) {
            if (trans.type == typeFilter) {
                filteredTransactions.push_back(trans);
            }
        }
        transactions = filteredTransactions;
    }
    
    // Display results
    ImGui::Text("📋 Transaction Records (%zu found):", transactions.size());
    ImGui::Spacing();
    
    renderTransactionTable(transactions);
    
    ImGui::End();
}

void GUIManager::renderTransactionTable(const std::vector<Transaction>& transactions) {
    if (transactions.empty()) {
        ImGui::Text("No transactions found.");
        return;
    }
    
    ImGuiTableFlags flags = ImGuiTableFlags_Borders | 
                           ImGuiTableFlags_RowBg | 
                           ImGuiTableFlags_ScrollY |
                           ImGuiTableFlags_Sortable;
    
    if (ImGui::BeginTable("TransactionsTable", 6, flags, ImVec2(0, 400))) {
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableSetupColumn("Student ID", ImGuiTableColumnFlags_WidthFixed, 100);
        ImGui::TableSetupColumn("Student Name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Book ID", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Book Title", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        
        for (const auto& trans : transactions) {
            Student* student = studentList.searchByID(trans.studentId);
            Book* book = bookCatalog.searchByID(trans.bookId);
            
            ImGui::TableNextRow();
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", trans.transactionId);
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", trans.studentId);
            
            ImGui::TableNextColumn();
            if (student != nullptr) {
                ImGui::TextWrapped("%s", student->name.c_str());
            } else {
                ImGui::TextDisabled("(Unknown)");
            }
            
            ImGui::TableNextColumn();
            ImGui::Text("%d", trans.bookId);
            
            ImGui::TableNextColumn();
            if (book != nullptr) {
                ImGui::TextWrapped("%s", book->title.c_str());
            } else {
                ImGui::TextDisabled("(Unknown)");
            }
            
            ImGui::TableNextColumn();
            if (trans.type == BORROW) {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.7f, 0.3f, 1.0f)); // Orange
                ImGui::Text("📤 BORROW");
                ImGui::PopStyleColor();
            } else {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 1.0f, 0.7f, 1.0f)); // Cyan
                ImGui::Text("📥 RETURN");
                ImGui::PopStyleColor();
            }
        }
        
        ImGui::EndTable();
    }
}

// ============================================================================
// DIALOG WINDOWS
// ============================================================================

void GUIManager::renderSaveDialog() {
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2), 
                           ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(400, 150));
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | 
                            ImGuiWindowFlags_NoMove |
                            ImGuiWindowFlags_NoCollapse;
    
    ImGui::Begin("Save Data", &showSaveDialog, flags);
    
    ImGui::Spacing();
    ImGui::Text("💾 Do you want to save all data?");
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    float buttonWidth = 150.0f;
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - (buttonWidth * 2 + 20)) * 0.5f);
    
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
    if (ImGui::Button("Yes, Save", ImVec2(buttonWidth, 40))) {
        // Trigger save operation
        shouldSaveData = true;
        showSaveDialog = false;
        setGlobalMessage("✅ Data saved successfully!", false);
    }
    ImGui::PopStyleColor();
    
    ImGui::SameLine();
    
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.7f, 0.3f, 0.3f, 1.0f));
    if (ImGui::Button("No, Cancel", ImVec2(buttonWidth, 40))) {
        showSaveDialog = false;
    }
    ImGui::PopStyleColor();
    
    ImGui::End();
}

void GUIManager::renderExitDialog() {
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2), 
                           ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(450, 180));
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | 
                            ImGuiWindowFlags_NoMove |
                            ImGuiWindowFlags_NoCollapse;
    
    ImGui::Begin("Exit Application", &showExitDialog, flags);
    
    ImGui::Spacing();
    ImGui::TextWrapped("⚠️  Are you sure you want to exit?");
    ImGui::Spacing();
    ImGui::TextWrapped("All data will be saved automatically before exiting.");
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    float buttonWidth = 150.0f;
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - (buttonWidth * 2 + 20)) * 0.5f);
    
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
    if (ImGui::Button("Save & Exit", ImVec2(buttonWidth, 40))) {
        shouldSaveData = true;
        shouldExitApp = true;
        showExitDialog = false;
    }
    ImGui::PopStyleColor();
    
    ImGui::SameLine();
    
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.7f, 0.3f, 0.3f, 1.0f));
    if (ImGui::Button("Cancel", ImVec2(buttonWidth, 40))) {
        showExitDialog = false;
    }
    ImGui::PopStyleColor();
    
    ImGui::End();
}

// ============================================================================
// GETTERS FOR EXIT AND SAVE FLAGS
// ============================================================================

bool GUIManager::shouldExit() const {
    return shouldExitApp;
}

bool GUIManager::shouldSave() const {
    return shouldSaveData;
}

void GUIManager::resetSaveFlag() {
    shouldSaveData = false;
}