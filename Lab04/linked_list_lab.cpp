
#include <iostream>
#include <vector>
using namespace std;

// SINGLY LINKED LIST
class SinglyList {
    struct Node {
        int data;
        Node* next;
        Node(int x) : data(x), next(nullptr) {}
    };

    Node* head = nullptr;

public:
    void insertHead(int x) {
        Node* n = new Node(x);
        n->next = head;
        head = n;
    }

    void insertTail(int x) {
        Node* n = new Node(x);

        if (!head) {
            head = n;
            return;
        }

        Node* temp = head;
        while (temp->next)
            temp = temp->next;

        temp->next = n;
    }

    void insertPosition(int x, int pos) {
        if (pos <= 0) {
            insertHead(x);
            return;
        }

        Node* temp = head;

        for (int i = 0; temp && i < pos - 1; i++)
            temp = temp->next;

        if (!temp) return;

        Node* n = new Node(x);
        n->next = temp->next;
        temp->next = n;
    }

    void deleteValue(int x) {
        if (!head) return;

        if (head->data == x) {
            Node* t = head;
            head = head->next;
            delete t;
            return;
        }

        Node* temp = head;

        while (temp->next && temp->next->data != x)
            temp = temp->next;

        if (temp->next) {
            Node* t = temp->next;
            temp->next = t->next;
            delete t;
        }
    }

    bool search(int x) {
        Node* temp = head;

        while (temp) {
            if (temp->data == x) return true;
            temp = temp->next;
        }

        return false;
    }

    void display() {
        Node* temp = head;

        while (temp) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }

    void reverse() {
        Node* prev = nullptr;
        Node* current = head;

        while (current) {
            Node* next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }

        head = prev;
    }

    ~SinglyList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// DOUBLY LINKED LIST
class DoublyList {
    struct Node {
        int data;
        Node* prev;
        Node* next;

        Node(int x) : data(x), prev(nullptr), next(nullptr) {}
    };

    Node* head = nullptr;

public:
    void insert(int x) {
        Node* n = new Node(x);

        if (!head) {
            head = n;
            return;
        }

        Node* temp = head;

        while (temp->next)
            temp = temp->next;

        temp->next = n;
        n->prev = temp;
    }

    void deleteValue(int x) {
        Node* temp = head;

        while (temp && temp->data != x)
            temp = temp->next;

        if (!temp) return;

        if (temp->prev)
            temp->prev->next = temp->next;
        else
            head = temp->next;

        if (temp->next)
            temp->next->prev = temp->prev;

        delete temp;
    }

    void display() {
        Node* temp = head;

        while (temp) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }

    ~DoublyList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// MERGE TWO SORTED LISTS
vector<int> mergeLists(vector<int> a, vector<int> b) {
    vector<int> result;
    int i = 0, j = 0;

    while (i < (int)a.size() && j < (int)b.size()) {
        if (a[i] < b[j])
            result.push_back(a[i++]);
        else
            result.push_back(b[j++]);
    }

    while (i < (int)a.size())
        result.push_back(a[i++]);

    while (j < (int)b.size())
        result.push_back(b[j++]);

    return result;
}

// CIRCULAR MUSIC PLAYLIST
class Playlist {
    struct Node {
        string song;
        Node* next;

        Node(string s) : song(s), next(nullptr) {}
    };

    Node* tail = nullptr;

public:
    void addSong(string s) {
        Node* n = new Node(s);

        if (!tail) {
            tail = n;
            tail->next = tail;
        } else {
            n->next = tail->next;
            tail->next = n;
            tail = n;
        }
    }

    void playSongs(int count) {
        if (!tail) return;

        Node* temp = tail->next;

        for (int i = 0; i < count; i++) {
            cout << "Playing: " << temp->song << endl;
            temp = temp->next;
        }
    }

    ~Playlist() {
        if (!tail) return;

        Node* head = tail->next;
        tail->next = nullptr;

        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {

    cout << "===== TASK 1: SINGLY LINKED LIST =====\n";

    SinglyList s;

    s.insertHead(20);
    s.insertHead(10);
    s.insertTail(30);
    s.insertPosition(25, 2);

    cout << "List: ";
    s.display();

    cout << "Search 25: " << s.search(25) << endl;

    s.deleteValue(20);
    cout << "After Delete: ";
    s.display();

    s.reverse();
    cout << "Reversed: ";
    s.display();

    cout << "\n===== DOUBLY LINKED LIST =====\n";

    DoublyList d;
    d.insert(10);
    d.insert(20);
    d.insert(30);

    cout << "List: ";
    d.display();

    d.deleteValue(20);
    cout << "After Delete: ";
    d.display();

    cout << "\n===== TASK 2: MERGE SORTED LISTS =====\n";

    vector<int> a = {1, 3, 5, 7};
    vector<int> b = {2, 4, 6, 8};

    vector<int> merged = mergeLists(a, b);

    for (int x : merged)
        cout << x << " ";

    cout << "\n\n===== TASK 3: MUSIC PLAYLIST =====\n";

    Playlist p;

    p.addSong("Song A");
    p.addSong("Song B");
    p.addSong("Song C");

    p.playSongs(7);

    cout << "\n";

    return 0;
}
