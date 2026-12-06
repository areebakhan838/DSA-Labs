
#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

// Binary Tree Node
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

// Binary Search Tree
class BST {
private:
    Node* root;

    // Insert a node
    Node* insertNode(Node* node, int value) {
        if (node == nullptr)
            return new Node(value);

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);

        return node;
    }

    // Search a node
    bool searchNode(Node* node, int value) {
        if (node == nullptr)
            return false;

        if (node->data == value)
            return true;

        if (value < node->data)
            return searchNode(node->left, value);

        return searchNode(node->right, value);
    }

    // Find minimum value
    Node* findMin(Node* node) {
        while (node && node->left != nullptr)
            node = node->left;

        return node;
    }

    // Delete a node
    Node* deleteNode(Node* node, int value) {
        if (node == nullptr)
            return nullptr;

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data);
        }

        return node;
    }

    // Inorder Traversal
    void inorder(Node* node) {
        if (node == nullptr)
            return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    // Preorder Traversal
    void preorder(Node* node) {
        if (node == nullptr)
            return;

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    // Postorder Traversal
    void postorder(Node* node) {
        if (node == nullptr)
            return;

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    // Level Order Traversal
    void levelOrder(Node* node) {
        if (node == nullptr)
            return;

        queue<Node*> q;
        q.push(node);

        while (!q.empty()) {
            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != nullptr)
                q.push(current->left);

            if (current->right != nullptr)
                q.push(current->right);
        }
    }

    // Height of Tree
    int height(Node* node) {
        if (node == nullptr)
            return 0;

        return 1 + max(height(node->left),
                       height(node->right));
    }

    // Free memory
    void destroy(Node* node) {
        if (node == nullptr)
            return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() {
        root = nullptr;
    }

    ~BST() {
        destroy(root);
    }

    void insert(int value) {
        root = insertNode(root, value);
        cout << value << " inserted.\n";
    }

    void search(int value) {
        if (searchNode(root, value))
            cout << value << " found in BST.\n";
        else
            cout << value << " not found.\n";
    }

    void remove(int value) {
        if (!searchNode(root, value)) {
            cout << value << " not found. Cannot delete.\n";
            return;
        }

        root = deleteNode(root, value);
        cout << value << " deleted.\n";
    }

    void showTraversals() {
        cout << "\nInorder: ";
        inorder(root);

        cout << "\nPreorder: ";
        preorder(root);

        cout << "\nPostorder: ";
        postorder(root);

        cout << "\nLevel Order: ";
        levelOrder(root);

        cout << "\n";
    }

    void showHeight() {
        cout << "Tree Height: " << height(root) << "\n";
    }
};

int main() {
    BST tree;

    cout << "===== DSA LAB 07 =====\n";
    cout << "Binary Search Tree\n\n";

    // Insert values
    cout << "1. INSERTION\n";

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    // Traversals
    cout << "\n2. TREE TRAVERSALS\n";
    tree.showTraversals();

    // Searching
    cout << "\n3. SEARCHING\n";
    tree.search(40);
    tree.search(90);

    // Deletion
    cout << "\n4. DELETION\n";
    tree.remove(20);
    tree.remove(30);

    cout << "\nTree after deletion:\n";
    tree.showTraversals();

    // Height
    cout << "\n5. TREE HEIGHT\n";
    tree.showHeight();

    cout << "\n";

    return 0;
}
