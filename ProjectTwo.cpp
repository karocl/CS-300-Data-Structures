//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Leslie Sawyer
// Date        : December 13, 2026
// Course      : CS 300
// Description : ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>

using namespace std;

// Define a structure to hold course information
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// Define a node for the binary search tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};
// Define the binary search tree class
class BinarySearchTree {
private:
    Node* root;

    void insertNode(Node* node, Course course);
    void printInOrder(Node* node);
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();

    void Insert(Course course);
    void PrintCourseList();
    Course* Search(string courseNumber);
};
// Initialize the binary search tree
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

// Free memory when the tree is destroyed
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

// Delete all nodes in the tree
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}
// Insert a course into the tree
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        insertNode(root, course);
    }
}

// Insert a node in the correct position
void BinarySearchTree::insertNode(Node* node, Course course) {
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            insertNode(node->left, course);
        }
    }
    else if (course.courseNumber > node->course.courseNumber) {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            insertNode(node->right, course);
        }
    }
}
// Print courses in alphanumeric order
void BinarySearchTree::PrintCourseList() {
    printInOrder(root);
}

// Traverse the tree in order
void BinarySearchTree::printInOrder(Node* node) {
    if (node == nullptr) {
        return;
    }

    printInOrder(node->left);

    cout << node->course.courseNumber << ", "
        << node->course.courseName << endl;

    printInOrder(node->right);
}
// Search for a course by course number
Course* BinarySearchTree::Search(string courseNumber) {
    Node* current = root;

    while (current != nullptr) {
        if (courseNumber == current->course.courseNumber) {
            return &current->course;
        }
        else if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return nullptr;
}
// Remove extra spaces from a string
string trim(string text) {
    size_t first = text.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\r\n");

    return text.substr(first, last - first + 1);
}

// Convert course number to uppercase
string toUpper(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(
            toupper(static_cast<unsigned char>(ch)));
    }

    return text;
}
// Read course information from the input file
bool loadCourses(string fileName, BinarySearchTree& tree) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: Unable to open file." << endl;
        return false;
    }

    vector<Course> courses;
    string line;

    while (getline(file, line)) {
        if (trim(line).empty()) {
            continue;
        }

        stringstream ss(line);
        Course course;
        string prerequisite;

        getline(ss, course.courseNumber, ',');
        getline(ss, course.courseName, ',');

        course.courseNumber = toUpper(trim(course.courseNumber));
        course.courseName = trim(course.courseName);

        if (course.courseNumber.empty() || course.courseName.empty()) {
            cout << "Error: Invalid course information." << endl;
            return false;
        }

        while (getline(ss, prerequisite, ',')) {
            prerequisite = toUpper(trim(prerequisite));

            if (!prerequisite.empty()) {
                course.prerequisites.push_back(prerequisite);
            }
        }

        courses.push_back(course);
    }

    file.close();
    // Validate course numbers and prerequisites
    if (courses.empty()) {
        cout << "Error: No courses found." << endl;
        return false;
    }

    for (size_t i = 0; i < courses.size(); i++) {
        for (size_t j = i + 1; j < courses.size(); j++) {
            if (courses[i].courseNumber == courses[j].courseNumber) {
                cout << "Error: Duplicate course." << endl;
                return false;
            }
        }

        for (const string& prerequisite : courses[i].prerequisites) {
            bool found = false;

            for (const Course& course : courses) {
                if (course.courseNumber == prerequisite) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Error: Invalid prerequisite." << endl;
                return false;
            }
        }
    }

    // Insert validated courses into the tree
    for (const Course& course : courses) {
        tree.Insert(course);
    }

    cout << "Course data loaded successfully." << endl;
    return true;
}

// Display a course and its prerequisites
void printCourse(BinarySearchTree& tree, string courseNumber) {
    courseNumber = toUpper(trim(courseNumber));

    Course* course = tree.Search(courseNumber);

    if (course == nullptr) {
        cout << "Course not found." << endl;
        return;
    }

    cout << course->courseNumber << ", "
        << course->courseName << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites:" << endl;

        for (const string& number : course->prerequisites) {
            Course* prerequisite = tree.Search(number);

            if (prerequisite != nullptr) {
                cout << prerequisite->courseNumber << ", "
                    << prerequisite->courseName << endl;
            }
        }
    }
}
// Main program and menu
int main() {
    BinarySearchTree tree;
    string choice;
    string fileName;
    string courseNumber;
    bool dataLoaded = false;

    cout << "Welcome to the course planner." << endl;

    do {
        cout << "\n1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;
        cout << "\nWhat would you like to do? ";
        getline(cin, choice);

        if (choice == "1") {
            if (dataLoaded) {
                cout << "Course data is already loaded." << endl;
            }
            else {
                cout << "Enter the file name: ";
                getline(cin, fileName);
                dataLoaded = loadCourses(fileName, tree);
            }
        }
        else if (choice == "2" || choice == "3") {
            if (!dataLoaded) {
                cout << "Please load course data first." << endl;
            }
            else if (choice == "2") {
                cout << "\nHere is a sample schedule:" << endl;
                tree.PrintCourseList();
            }
            else {
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);
                printCourse(tree, courseNumber);
            }
        }
        else if (choice != "9") {
            cout << choice << " is not a valid option." << endl;
        }

    } while (choice != "9");

    cout << "Thank you for using the course planner!" << endl;

    return 0;
}