
#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
#include <random>
#include <chrono>
#include <cmath>
using namespace std;

struct Node {
    int key;
    int h;
    Node* left;
    Node* right;

    Node(int value) {
        key = value;
        h = 1;
        left = right = nullptr;
    }
};

int height(Node* n) {
    return n ? n->h : 0;
}

int balanceFactor(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

void updateHeight(Node* n) {
    n->h = 1 + max(height(n->left), height(n->right));
}

// Right rotation (LL case)
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// Left rotation (RR case)
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    updateHeight(x);
    updateHeight(y);

    return y;
}

Node* insertAVL(Node* root, int key) {
    if (!root)
        return new Node(key);

    if (key < root->key)
        root->left = insertAVL(root->left, key);
    else if (key > root->key)
        root->right = insertAVL(root->right, key);
    else
        return root;

    updateHeight(root);

    int bf = balanceFactor(root);

    // LL Case
    if (bf > 1 && key < root->left->key) {
        return rotateRight(root);
    }

    // RR Case
    if (bf < -1 && key > root->right->key) {
        return rotateLeft(root);
    }

    // LR Case
    if (bf > 1 && key > root->left->key) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // RL Case
    if (bf < -1 && key < root->right->key) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

// Normal BST insertion
Node* insertBST(Node* root, int key) {
    if (!root)
        return new Node(key);

    if (key < root->key)
        root->left = insertBST(root->left, key);
    else if (key > root->key)
        root->right = insertBST(root->right, key);

    return root;
}

// Search in BST / AVL
bool searchTree(Node* root, int key) {
    while (root) {
        if (root->key == key)
            return true;

        if (key < root->key)
            root = root->left;
        else
            root = root->right;
    }
    return false;
}

// Verify AVL balance property
bool verifyAVL(Node* root) {
    if (!root)
        return true;

    int bf = balanceFactor(root);

    if (abs(bf) > 1)
        return false;

    return verifyAVL(root->left) &&
           verifyAVL(root->right);
}

// Delete tree memory
void deleteTree(Node* root) {
    if (!root)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    cout << "========== LAB 09 ==========\n";
    cout << "BALANCED SEARCH TREES - AVL\n\n";

    // Task 1: Demonstrate rotations
    cout << "TASK 1: AVL ROTATIONS\n";

    Node* demo = nullptr;
    vector<int> sequence = {30, 20, 10, 40, 50, 25};

    for (int value : sequence) {
        cout << "Inserting " << value << endl;
        demo = insertAVL(demo, value);

        cout << "AVL Balanced: "
             << (verifyAVL(demo) ? "YES" : "NO") << "\n\n";
    }

    deleteTree(demo);

    // Task 2: Compare BST and AVL heights
    cout << "\nTASK 2: HEIGHT COMPARISON\n";

    Node* bst = nullptr;
    Node* avl = nullptr;

    for (int i = 1; i <= 1000; i++) {
        bst = insertBST(bst, i);
        avl = insertAVL(avl, i);
    }

    cout << "Number of keys: 1000\n";
    cout << "Normal BST Height: " << height(bst) << endl;
    cout << "AVL Tree Height: " << height(avl) << endl;
    cout << "AVL Balanced: "
         << (verifyAVL(avl) ? "YES" : "NO") << endl;

    deleteTree(bst);
    deleteTree(avl);

    // Task 3: Search time comparison
    cout << "\nTASK 3: SEARCH TIME COMPARISON\n";

    const int N = 1000000;

    vector<int> keys(N);
    for (int i = 0; i < N; i++)
        keys[i] = i + 1;

    mt19937 rng(42);
    shuffle(keys.begin(), keys.end(), rng);

    Node* bst2 = nullptr;
    Node* avl2 = nullptr;
    map<int, int> mp;
    set<int> st;

    cout << "Building trees with 1 million keys...\n";

    for (int key : keys) {
        bst2 = insertBST(bst2, key);
        avl2 = insertAVL(avl2, key);
        mp[key] = key;
        st.insert(key);
    }

    cout << "Building completed!\n";

    auto start = chrono::high_resolution_clock::now();

    int found = 0;
    for (int key : keys)
        found += searchTree(bst2, key);

    auto end = chrono::high_resolution_clock::now();

    double bstTime =
        chrono::duration<double, milli>(end - start).count();

    start = chrono::high_resolution_clock::now();

    found = 0;
    for (int key : keys)
        found += searchTree(avl2, key);

    end = chrono::high_resolution_clock::now();

    double avlTime =
        chrono::duration<double, milli>(end - start).count();

    start = chrono::high_resolution_clock::now();

    found = 0;
    for (int key : keys)
        found += (mp.find(key) != mp.end());

    end = chrono::high_resolution_clock::now();

    double mapTime =
        chrono::duration<double, milli>(end - start).count();

    cout << "\nSearch Time Results (1 million searches)\n";
    cout << "BST:     " << bstTime << " ms\n";
    cout << "AVL:     " << avlTime << " ms\n";
    cout << "std::map:" << mapTime << " ms\n";

    cout << "\nAll searches completed.\n";

    // std::set demonstration
    cout << "\nTASK 4: STD::SET DEMONSTRATION\n";

    set<int> numbers = {40, 10, 30, 20, 50};

    cout << "Elements in set: ";
    for (int x : numbers)
        cout << x << " ";

    cout << "\nSearching 30: "
         << (numbers.count(30) ? "Found" : "Not Found")
         << endl;

    deleteTree(bst2);
    deleteTree(avl2);

    cout << "\n";

    return 0;
}
