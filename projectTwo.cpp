/*
    CS 300 Project Two
    ABCU Advising Assistance Program
    Author: Hassan Lindsay

    Description:
    This program loads course data from a CSV file into a Binary Search Tree (BST),
    then allows the user to view all courses in alphanumeric order or to look up
    details (title and prerequisites) for a specific course.

    Requirements:
    - Single CPP file (no headers)
    - Input file must be located in the same directory
    - BST organizes courses by courseNumber
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// ============================================================================
//  Structure Definitions
// ============================================================================

// Represents a single course with a course number, title, and list of prerequisites
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Represents a node in the binary search tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course c) : course(c), left(nullptr), right(nullptr) {}
};

// ============================================================================
//  Binary Search Tree Class Definition
// ============================================================================

class BST {
private:
    Node* root;  // Pointer to root node of the BST

    // Helper function: recursively adds a new node to the tree
    void addNode(Node* node, Course course) {
        if (course.courseNumber < node->course.courseNumber) {
            if (node->left == nullptr)
                node->left = new Node(course);
            else
                addNode(node->left, course);
        } else {
            if (node->right == nullptr)
                node->right = new Node(course);
            else
                addNode(node->right, course);
        }
    }

    // Helper function: recursive in-order traversal (Left, Root, Right)
    void inOrder(Node* node) const {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
        inOrder(node->right);
    }

    // Helper function: recursive search by course number
    Course search(Node* node, const string& courseNumber) const {
        if (node == nullptr) return Course(); // Return empty if not found
        if (node->course.courseNumber == courseNumber) return node->course;
        if (courseNumber < node->course.courseNumber)
            return search(node->left, courseNumber);
        else
            return search(node->right, courseNumber);
    }

    // Helper function: recursively delete all nodes (for cleanup)
    void destroy(Node* node) {
        if (node != nullptr) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

public:
    // Constructor initializes an empty tree
    BST() { root = nullptr; }

    // Destructor cleans up allocated memory
    ~BST() { destroy(root); }

    // Inserts a new course into the tree
    void insert(Course course) {
        if (root == nullptr)
            root = new Node(course);
        else
            addNode(root, course);
    }

    // Displays all courses in alphanumeric order
    void inOrderTraversal() const {
        inOrder(root);
    }

    // Searches for a course and returns it (empty if not found)
    Course search(const string& courseNumber) const {
        return search(root, courseNumber);
    }

    // Loads course data from a CSV file and inserts into the BST
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Error: Could not open file " << filename << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            Course course;
            string field;

            // Read the first two fields (course number and title)
            getline(ss, course.courseNumber, ',');
            getline(ss, course.courseTitle, ',');

            // Remaining fields (if any) are prerequisites
            while (getline(ss, field, ',')) {
                course.prerequisites.push_back(field);
            }

            insert(course);
        }

        file.close();
    }
};

// ============================================================================
//  Menu Display Function
// ============================================================================

// Displays the menu options to the user
void displayMenu() {
    cout << "\nWelcome to the course planner." << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit." << endl;
}

// ============================================================================
//  Main Program Execution
// ============================================================================

int main() {
    BST bst;                       // Create the binary search tree
    int choice = 0;                // Menu choice tracker
    string filename = "CS 300 ABCU_Advising_Program_Input.csv"; // Input file name
    bool dataLoaded = false;       // Flag to track whether data is loaded

    // Menu loop: continues until user selects Exit (option 9)
    while (choice != 9) {
        displayMenu();
        cout << "\nWhat would you like to do? ";
        cin >> choice;
        cout << endl;

        switch (choice) {
            // ----------------------------------------------------------------
            //  Option 1: Load data structure from file
            // ----------------------------------------------------------------
            case 1:
                bst.loadFromFile(filename);
                dataLoaded = true;
                cout << "Data structure loaded successfully.\n";
                break;

            // ----------------------------------------------------------------
            //  Option 2: Print course list (in order)
            // ----------------------------------------------------------------
            case 2:
                if (!dataLoaded) {
                    cout << "Please load the data first.\n";
                } else {
                    cout << "Here is a sample schedule:\n\n";
                    bst.inOrderTraversal();
                }
                break;

            // ----------------------------------------------------------------
            //  Option 3: Search and print course details
            // ----------------------------------------------------------------
            case 3:
                if (!dataLoaded) {
                    cout << "Please load the data first.\n";
                } else {
                    cout << "What course do you want to know about? ";
                    string courseNum;
                    cin >> courseNum;

                    // Normalize input to uppercase to match data format
                    transform(courseNum.begin(), courseNum.end(), courseNum.begin(), ::toupper);

                    Course c = bst.search(courseNum);

                    if (c.courseNumber.empty()) {
                        cout << "Course not found.\n";
                    } else {
                        cout << c.courseNumber << ", " << c.courseTitle << endl;
                        if (c.prerequisites.empty())
                            cout << "Prerequisites: None\n";
                        else {
                            cout << "Prerequisites: ";
                            for (string p : c.prerequisites)
                                cout << p << " ";
                            cout << endl;
                        }
                    }
                }
                break;

            // ----------------------------------------------------------------
            //  Option 9: Exit the program
            // ----------------------------------------------------------------
            case 9:
                cout << "Thank you for using the course planner!\n";
                break;

            // ----------------------------------------------------------------
            //  Invalid menu choice
            // ----------------------------------------------------------------
            default:
                cout << choice << " is not a valid option.\n";
                break;
        }
    }

    return 0; // Program completed successfully
}