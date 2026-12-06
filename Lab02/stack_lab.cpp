
#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <memory>
#include <sstream>
#include <cctype>
using namespace std;

// TASK 1: Array Stack
template <typename T>
class ArrayStack {
    vector<T> arr;

public:
    void push(T value) {
        arr.push_back(value);
    }

    void pop() {
        if (!arr.empty())
            arr.pop_back();
    }

    T top() {
        return arr.back();
    }

    bool isEmpty() {
        return arr.empty();
    }

    int size() {
        return arr.size();
    }
};

// TASK 1: Linked Stack
template <typename T>
class LinkedStack {
    struct Node {
        T data;
        Node* next;

        Node(T value) : data(value), next(nullptr) {}
    };

    Node* head = nullptr;
    int count = 0;

public:
    void push(T value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        count++;
    }

    void pop() {
        if (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
            count--;
        }
    }

    T top() {
        return head->data;
    }

    bool isEmpty() {
        return head == nullptr;
    }

    int size() {
        return count;
    }

    ~LinkedStack() {
        while (!isEmpty())
            pop();
    }
};

// TASK 2: Balanced Brackets
bool balanced(string expression) {
    stack<char> st;

    for (char c : expression) {
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        }
        else if (c == ')' || c == '}' || c == ']') {
            if (st.empty())
                return false;

            char open = st.top();
            st.pop();

            if ((c == ')' && open != '(') ||
                (c == '}' && open != '{') ||
                (c == ']' && open != '['))
                return false;
        }
    }

    return st.empty();
}

// Operator Precedence
int precedence(char op) {
    if (op == '+' || op == '-')
        return 1;

    if (op == '*' || op == '/')
        return 2;

    return 0;
}

// TASK 2: Infix to Postfix
string infixToPostfix(string infix) {
    stack<char> st;
    string postfix;

    for (int i = 0; i < (int)infix.size(); i++) {
        char c = infix[i];

        if (isspace(c))
            continue;

        if (isdigit(c)) {
            while (i < (int)infix.size() &&
                   (isdigit(infix[i]) || infix[i] == '.')) {
                postfix += infix[i];
                i++;
            }
            postfix += ' ';
            i--;
        }
        else if (c == '(') {
            st.push(c);
        }
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                postfix += ' ';
                st.pop();
            }
            if (!st.empty())
                st.pop();
        }
        else {
            while (!st.empty() && st.top() != '(' &&
                   precedence(st.top()) >= precedence(c)) {
                postfix += st.top();
                postfix += ' ';
                st.pop();
            }

            st.push(c);
        }
    }

    while (!st.empty()) {
        postfix += st.top();
        postfix += ' ';
        st.pop();
    }

    return postfix;
}

// TASK 2: Postfix Evaluation
double evaluatePostfix(string postfix) {
    stack<double> st;
    stringstream ss(postfix);
    string token;

    while (ss >> token) {
        if (isdigit(token[0]) ||
            (token.size() > 1 && token[0] == '-')) {
            st.push(stod(token));
        }
        else {
            double b = st.top();
            st.pop();

            double a = st.top();
            st.pop();

            switch (token[0]) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/':
                    if (b == 0)
                        throw runtime_error("Division by zero");
                    st.push(a / b);
                    break;
            }
        }
    }

    return st.top();
}

// TASK 3: Undo Feature
void undoDemo() {
    stack<string> history;
    string text = "";

    cout << "\nInitial Text: " << text << endl;

    history.push(text);
    text = "Hello";
    cout << "After typing: " << text << endl;

    history.push(text);
    text = "Hello DSA";
    cout << "After typing: " << text << endl;

    history.push(text);
    text = "Hello DSA Lab";
    cout << "After typing: " << text << endl;

    cout << "\nUndo Operations:\n";

    text = history.top();
    history.pop();
    cout << "Undo 1: " << text << endl;

    text = history.top();
    history.pop();
    cout << "Undo 2: " << text << endl;
}

int main() {

    // TASK 1
    cout << "===== TASK 1: STACK IMPLEMENTATIONS =====\n";

    ArrayStack<int> arrayStack;
    LinkedStack<int> linkedStack;

    arrayStack.push(10);
    arrayStack.push(20);
    arrayStack.push(30);

    linkedStack.push(10);
    linkedStack.push(20);
    linkedStack.push(30);

    cout << "Array Stack Top: " << arrayStack.top() << endl;
    cout << "Linked Stack Top: " << linkedStack.top() << endl;

    arrayStack.pop();
    linkedStack.pop();

    cout << "Array Stack Size: " << arrayStack.size() << endl;
    cout << "Linked Stack Size: " << linkedStack.size() << endl;

    // TASK 2
    cout << "\n===== TASK 2: BRACKET MATCHING =====\n";

    cout << "(A+B): "
         << (balanced("(A+B)") ? "Balanced" : "Not Balanced") << endl;

    cout << "{A+[B*C]}: "
         << (balanced("{A+[B*C]}") ? "Balanced" : "Not Balanced") << endl;

    cout << "(A+B]: "
         << (balanced("(A+B]") ? "Balanced" : "Not Balanced") << endl;

    // Five expressions
    cout << "\n===== INFIX TO POSTFIX =====\n";

    vector<string> expressions = {
        "2+3",
        "5+2*3",
        "(4+6)*2",
        "20/5+3",
        "8+4*2-6"
    };

    for (string exp : expressions) {
        string postfix = infixToPostfix(exp);

        cout << "\nInfix: " << exp;
        cout << "\nPostfix: " << postfix;
        cout << "\nResult: " << evaluatePostfix(postfix) << endl;
    }

    // TASK 3
    cout << "\n===== TASK 3: UNDO FEATURE =====\n";

    undoDemo();

    return 0;
}
