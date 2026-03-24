#include <iostream>
#include <fstream>
#include <ctime>

using namespace std;

struct Node {
    int info;
    Node* left, * right;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->info = value;
    newNode->left = newNode->right = nullptr;
    return newNode;
}

void addNode(Node*& root, int value) {
    if (root == nullptr) {
        root = createNode(value);
    }
    else {
        if (rand() % 2 == 0) {
            addNode(root->left, value);
        }
        else {
            addNode(root->right, value);
        }
    }
}

void buildTreeFromFile(Node*& root, string fileName) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: File not found" << endl;
        return;
    }
    int value;
    while (file >> value) {
        addNode(root, value);
    }
    file.close();
}

void printTree(Node* root, int level) {
    if (root != nullptr) {
        printTree(root->right, level + 1);
        for (int i = 0; i < level; i++) cout << "    ";
        cout << root->info << endl;
        printTree(root->left, level + 1);
    }
}

void processVariant(Node* root) {
    if (root == nullptr) return;

    if (root->left != nullptr && root->right != nullptr) {
        int temp = root->left->info;
        root->left->info = root->right->info;
        root->right->info = temp;
    }
    else if (root->left != nullptr && root->right == nullptr) {
        root->right = createNode(rand() % 100);
    }
    else if (root->left == nullptr && root->right != nullptr) {
        root->left = createNode(rand() % 100);
    }

    processVariant(root->left);
    processVariant(root->right);
}

void deleteTree(Node*& root) {
    if (root != nullptr) {
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
        root = nullptr;
    }
}

int main() {
    srand(time(0));
    Node* root = nullptr;
    int choice;
    string fileName;

    do {
        cout << "--- MENU ---" << endl;
        cout << "1. Build tree from file" << endl;
        cout << "2. Print tree" << endl;
        cout << "3. Process tree" << endl;
        cout << "4. Delete tree" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter file name: ";
            cin >> fileName;
            buildTreeFromFile(root, fileName);
            break;
        case 2:
            if (root == nullptr) cout << "Tree is empty" << endl;
            else printTree(root, 0);
            break;
        case 3:
            processVariant(root);
            cout << "Processing finished" << endl;
            break;
        case 4:
            deleteTree(root);
            cout << "Tree deleted" << endl;
            break;
        }
    } while (choice != 0);

    return 0;
}