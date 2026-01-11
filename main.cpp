/*
 * ============================================================================
 * File: main.cpp
 * Purpose: Main Entry Point for GUI Library Management System
 * 
 * Architecture:
 * - Initializes GLFW window and OpenGL context
 * - Sets up Dear ImGui
 * - Creates business logic objects (BST, StudentList, etc.)
 * - Creates GUIManager (presentation layer)
 * - Runs main render loop
 * - Handles file loading/saving
 * ============================================================================
 */

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

// Your existing business logic classes
#include "include/BST.h"
#include "include/Student.h"
#include "include/RequestQueue.h"
#include "include/Transaction.h"
#include "include/GUIManager.h"

#include <iostream>
#include <string>

// File paths for data persistence
const std::string BOOKS_FILE = "books.txt";
const std::string STUDENTS_FILE = "students.txt";
const std::string REQUESTS_FILE = "requests.txt";
const std::string TRANSACTIONS_FILE = "transactions.txt";

/**
 * Load all data from files
 */
void loadAllData(BST& bookCatalog, StudentList& studentList, 
                RequestQueueManager& requestQueue, TransactionHistory& transactionHistory) {
    std::cout << "Loading data from files...\n";
    
    try {
        bookCatalog.loadFromFile(BOOKS_FILE);
        studentList.loadFromFile(STUDENTS_FILE);
        requestQueue.loadFromFile(REQUESTS_FILE);
        transactionHistory.loadFromFile(TRANSACTIONS_FILE);
        
        std::cout << "Data loaded successfully!\n";
        std::cout << "Books: " << bookCatalog.getCount() << "\n";
        std::cout << "Students: " << studentList.getCount() << "\n";
        std::cout << "Requests: " << requestQueue.getTotalRequests() << "\n";
        std::cout << "Transactions: " << transactionHistory.getTotalCount() << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error loading data: " << e.what() << "\n";
    }
}

/**
 * Save all data to files
 */
void saveAllData(BST& bookCatalog, StudentList& studentList, 
                RequestQueueManager& requestQueue, TransactionHistory& transactionHistory) {
    std::cout << "Saving data to files...\n";
    
    try {
        bookCatalog.saveToFile(BOOKS_FILE);
        studentList.saveToFile(STUDENTS_FILE);
        requestQueue.saveToFile(REQUESTS_FILE);
        transactionHistory.saveToFile(TRANSACTIONS_FILE);
        
        std::cout << "Data saved successfully!\n";
    } catch (const std::exception& e) {
        std::cerr << "Error saving data: " << e.what() << "\n";
    }
}

/**
 * Seed dummy data if specific dummy records are missing
 */
void seedDummyData(BST& bookCatalog, StudentList& studentList) {
    bool dataAdded = false;

    // 1. Add Books if they don't exist
    // Check if our first dummy book (ID 101) exists
    if (bookCatalog.searchByID(101) == nullptr) {
        std::cout << "Seeding Books...\n";
        bookCatalog.addBook(Book(101, "The Pragmatic Programmer", "Andrew Hunt", "978-0201616224", 5));
        bookCatalog.addBook(Book(102, "Clean Code", "Robert C. Martin", "978-0132350884", 8));
        bookCatalog.addBook(Book(103, "Design Patterns", "Erich Gamma", "978-0201633610", 4));
        bookCatalog.addBook(Book(104, "C++ Primer", "Stanley B. Lippman", "978-0321714114", 6));
        bookCatalog.addBook(Book(105, "Introduction to Algorithms", "Thomas H. Cormen", "978-0262033848", 3));
        dataAdded = true;
    }

    // 2. Add Students if they don't exist
    // Check if our first dummy student (ID 1) exists
    if (studentList.searchByID(1) == nullptr) {
        std::cout << "Seeding Students...\n";
        studentList.registerStudent(Student(1, "Basim", "Computer Science"));
        studentList.registerStudent(Student(2, "Danyal", "Software Engineering"));
        studentList.registerStudent(Student(3, "Talha", "Information Technology"));
        studentList.registerStudent(Student(4, "Farwa", "Computer Science"));
        studentList.registerStudent(Student(5, "Sauda", "Artificial Intelligence"));
        studentList.registerStudent(Student(6, "Javeria", "Data Science"));
        dataAdded = true;
    }
    
    if (dataAdded) {
        std::cout << "✅ Dummy data seeded successfully!\n";
    } else {
        std::cout << "ℹ️ Dummy data already exists. Skipping.\n";
    }
}

/**
 * GLFW error callback
 */
static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << "\n";
}

/**
 * Main Function
 */
int main(int argc, char** argv) {
    // ========================================================================
    // STEP 1: Initialize GLFW
    // ========================================================================
    
    glfwSetErrorCallback(glfw_error_callback);
    
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }
    
    // OpenGL 3.3 + GLSL 330
    const char* glsl_version = "#version 330";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
    
    // ========================================================================
    // STEP 2: Create Window
    // ========================================================================
    
    GLFWwindow* window = glfwCreateWindow(1600, 900, 
                                         "Library Management System - GUI", 
                                         nullptr, nullptr);
    
    if (window == nullptr) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync
    
    // ========================================================================
    // STEP 3: Initialize Dear ImGui
    // ========================================================================
    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    
    // Enable keyboard navigation
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    // Alternative: ImGui::StyleColorsLight();
    
    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
    
    // ========================================================================
    // STEP 4: Create Business Logic Objects
    // ========================================================================
    
    std::cout << "\n╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║  Library Management System - GUI Version                   ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n\n";
    
    // Create your existing business logic objects
    BST bookCatalog;
    StudentList studentList;
    RequestQueueManager requestQueue;
    TransactionHistory transactionHistory;
    
    // Load existing data
    loadAllData(bookCatalog, studentList, requestQueue, transactionHistory);
    
    // Seed dummy data if empty
    seedDummyData(bookCatalog, studentList);
    
    // ========================================================================
    // STEP 5: Create GUI Manager (Presentation Layer)
    // ========================================================================
    
    GUIManager guiManager(bookCatalog, studentList, requestQueue, transactionHistory);
    
    std::cout << "\nGUI initialized successfully!\n";
    std::cout << "Window ready. Starting render loop...\n\n";
    
    // ========================================================================
    // STEP 6: Main Render Loop
    // ========================================================================
    
    ImVec4 clear_color = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
    float lastFrameTime = 0.0f;
    
    while (!glfwWindowShouldClose(window)) {
        // Poll events
        glfwPollEvents();
        
        // Calculate delta time
        float currentTime = (float)glfwGetTime();
        float deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        
        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // Update GUI manager (timers, animations, etc.)
        guiManager.update(deltaTime);
        
        // Render GUI
        guiManager.render();
        
        // Rendering
        ImGui::Render();
        
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        glfwSwapBuffers(window);
    }
    
    // ========================================================================
    // STEP 7: Cleanup and Save
    // ========================================================================
    
    std::cout << "\nShutting down...\n";
    
    // Save all data before exit
    saveAllData(bookCatalog, studentList, requestQueue, transactionHistory);
    
    // Cleanup ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    // Cleanup GLFW
    glfwDestroyWindow(window);
    glfwTerminate();
    
    std::cout << "Application closed successfully.\n";
    
    return 0;
}