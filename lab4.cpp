// Lab 4: Linked lists (singly, doubly with sentinel, circular playlist)
// Build for leak check: g++ -g -fsanitize=address lab4.cpp -o lab4
#include <iostream>
#include <string>
using namespace std;

struct Node { int val; Node* next; };

Node* insertHead(Node* h, int v) { return new Node{v, h}; }
Node* insertTail(Node* h, int v) {
    Node* n = new Node{v, nullptr};
    if (!h) return n;
    Node* c = h; while (c->next) c = c->next;
    c->next = n; return h;
}
Node* insertAt(Node* h, int pos, int v) {            // pos 0 = head
    if (pos == 0 || !h) return insertHead(h, v);
    Node* c = h;
    for (int i = 1; i < pos && c->next; i++) c = c->next;
    c->next = new Node{v, c->next};
    return h;
}
Node* removeValue(Node* h, int v) {
    if (!h) return h;
    if (h->val == v) { Node* n = h->next; delete h; return n; }
    Node* c = h;
    while (c->next && c->next->val != v) c = c->next;
    if (c->next) { Node* d = c->next; c->next = d->next; delete d; }
    return h;
}
Node* reverseIter(Node* h) {
    Node* prev = nullptr;
    while (h) { Node* nx = h->next; h->next = prev; prev = h; h = nx; }
    return prev;
}
Node* reverseRec(Node* h) {
    if (!h || !h->next) return h;
    Node* r = reverseRec(h->next);
    h->next->next = h; h->next = nullptr;
    return r;
}
Node* mergeSorted(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->val <= b->val) { a->next = mergeSorted(a->next, b); return a; }
    b->next = mergeSorted(a, b->next); return b;
}
bool hasCycle(Node* h) {                             // Floyd: slow 1 step, fast 2 steps
    Node *s = h, *f = h;
    while (f && f->next) { s = s->next; f = f->next->next; if (s == f) return true; }
    return false;
}
void print(Node* h) { for (; h; h = h->next) cout << h->val << " "; cout << "\n"; }
void freeList(Node* h) { while (h) { Node* n = h->next; delete h; h = n; } }

// Doubly linked list with ONE circular sentinel node (no special cases for ends)
struct DNode { int val; DNode *prev, *next; };
DNode* newDList() { DNode* s = new DNode{0, nullptr, nullptr}; s->prev = s->next = s; return s; }
void dInsertBefore(DNode* pos, int v) {
    DNode* n = new DNode{v, pos->prev, pos};
    pos->prev->next = n; pos->prev = n;
}
void dRemove(DNode* n) { n->prev->next = n->next; n->next->prev = n->prev; delete n; }
void dPrint(DNode* s) { for (DNode* c = s->next; c != s; c = c->next) cout << c->val << " "; cout << "\n"; }
void dFree(DNode* s) { while (s->next != s) dRemove(s->next); delete s; }

// Circular playlist: last song points back to the first
struct Song { string name; Song* next; };

int main() {
    Node* h = nullptr;
    h = insertTail(h, 2); h = insertTail(h, 3); h = insertHead(h, 1); h = insertAt(h, 2, 99);
    cout << "list: "; print(h);
    h = removeValue(h, 99);
    h = reverseIter(h);  cout << "reversed (iter): "; print(h);
    h = reverseRec(h);   cout << "reversed (rec):  "; print(h);
    cout << "has cycle? " << hasCycle(h) << "\n";
    h->next->next->next = h;                         // make a cycle: 3 -> 1
    cout << "after making a loop, has cycle? " << hasCycle(h) << "\n";
    h->next->next->next = nullptr;                   // break it again
    freeList(h);

    Node *a = nullptr, *b = nullptr;
    for (int v : {1, 4, 7}) a = insertTail(a, v);
    for (int v : {2, 3, 8, 9}) b = insertTail(b, v);
    Node* m = mergeSorted(a, b);
    cout << "merged: "; print(m); freeList(m);

    DNode* d = newDList();
    dInsertBefore(d, 10); dInsertBefore(d, 20); dInsertBefore(d->next, 5);
    cout << "doubly: "; dPrint(d);
    dRemove(d->next->next); cout << "after remove: "; dPrint(d); dFree(d);

    Song* s3 = new Song{"Song C", nullptr};
    Song* s2 = new Song{"Song B", s3};
    Song* s1 = new Song{"Song A", s2};
    s3->next = s1;
    cout << "playlist: ";
    Song* cur = s1;
    for (int i = 0; i < 7; i++, cur = cur->next) cout << cur->name << " | ";
    cout << "...\n";
    delete s1; delete s2; delete s3;
}
