// Lab 2: Stacks (array + linked), brackets, postfix, undo
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

template <class T> class ArrayStack {
    T* d = new T[2];
    int n = 0, cap = 2;
public:
    ~ArrayStack() { delete[] d; }
    void push(T x) {
        if (n == cap) {                         // double the array when full
            cap *= 2;
            T* t = new T[cap];
            for (int i = 0; i < n; i++) t[i] = d[i];
            delete[] d; d = t;
        }
        d[n++] = x;
    }
    void pop() { n--; }
    T top() { return d[n - 1]; }
    bool empty() { return n == 0; }
};

template <class T> class LinkedStack {
    struct Node { T v; Node* next; };
    Node* head = nullptr;
public:
    ~LinkedStack() { while (!empty()) pop(); }
    void push(T x) { head = new Node{x, head}; }
    void pop() { Node* t = head; head = head->next; delete t; }
    T top() { return head->v; }
    bool empty() { return head == nullptr; }
};

bool balanced(string s) {
    ArrayStack<char> st;
    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') st.push(c);
        else if (c == ')' || c == '}' || c == ']') {
            if (st.empty()) return false;
            char o = st.top(); st.pop();
            if ((c == ')' && o != '(') || (c == '}' && o != '{') || (c == ']' && o != '[')) return false;
        }
    }
    return st.empty();
}

int prec(char c) { return c == '^' ? 3 : (c == '*' || c == '/') ? 2 : (c == '+' || c == '-') ? 1 : 0; }

string toPostfix(string in) {                   // single-digit operands
    string out; ArrayStack<char> ops;
    for (char c : in) {
        if (c == ' ') continue;
        if (isdigit(c)) out += c;
        else if (c == '(') ops.push(c);
        else if (c == ')') { while (ops.top() != '(') { out += ops.top(); ops.pop(); } ops.pop(); }
        else {                                  // operator: pop higher/equal precedence first
            while (!ops.empty() && ops.top() != '(' &&
                   (prec(ops.top()) > prec(c) || (prec(ops.top()) == prec(c) && c != '^')))
                { out += ops.top(); ops.pop(); }
            ops.push(c);
        }
    }
    while (!ops.empty()) { out += ops.top(); ops.pop(); }
    return out;
}

double evalPostfix(string p) {
    LinkedStack<double> st;
    for (char c : p) {
        if (isdigit(c)) st.push(c - '0');
        else {
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            st.push(c == '+' ? a + b : c == '-' ? a - b : c == '*' ? a * b : c == '/' ? a / b : pow(a, b));
        }
    }
    return st.top();
}

int main() {
    ArrayStack<int> a; LinkedStack<int> l;      // Task 1
    for (int i = 1; i <= 5; i++) { a.push(i); l.push(i); }
    cout << "ArrayStack top=" << a.top() << "  LinkedStack top=" << l.top() << "\n";

    for (string s : {"{[()]}", "(]", "((", "a(b)c"})
        cout << s << " -> " << (balanced(s) ? "balanced" : "not balanced") << "\n";

    cout << "\nTask 2:\n";
    for (string e : {"3+4*2", "(1+2)*(3+4)", "2^3^2", "8/4-1", "(5+3)*2-8/4"})
        cout << e << "  ->  " << toPostfix(e) << "  =  " << evalPostfix(toPostfix(e)) << "\n";

    cout << "\nTask 3: undo\n";                // stack of previous texts
    string text; LinkedStack<string> history;
    history.push(text); text += "Hello";
    history.push(text); text += " World";
    cout << "text: " << text << "\n";
    text = history.top(); history.pop();
    cout << "after undo: " << text << "\n";
    text = history.top(); history.pop();
    cout << "after undo: '" << text << "'\n";
}
