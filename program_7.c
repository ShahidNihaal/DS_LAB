#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev, *next;
};
struct Node* head = NULL;

struct Node* createNode(int val) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = val; n->prev = n->next = NULL;
    return n;
}

void insertBeg(int val) {
    struct Node* n = createNode(val);
    if (head) { n->next = head; head->prev = n; }
    head = n;
}

void insertEnd(int val) {
    struct Node* n = createNode(val);
    if (!head) { head = n; return; }
    struct Node* t = head;
    while (t->next) t = t->next;
    t->next = n; n->prev = t;
}

void insertPos(int val, int pos) {
    if (pos == 1) { insertBeg(val); return; }
    struct Node* t = head;
    for (int i = 1; i < pos - 1 && t; i++) t = t->next;
    if (!t) { printf("Invalid position\n"); return; }
    struct Node* n = createNode(val);
    n->next = t->next;
    n->prev = t;
    if (t->next) t->next->prev = n;
    t->next = n;
}

void deleteBeg() {
    if (!head) { printf("List empty\n"); return; }
    struct Node* t = head;
    head = head->next;
    if (head) head->prev = NULL;
    printf("Deleted %d\n", t->data);
    free(t);
}

void deleteEnd() {
    if (!head) { printf("List empty\n"); return; }
    if (!head->next) { deleteBeg(); return; }
    struct Node* t = head;
    while (t->next) t = t->next;
    t->prev->next = NULL;
    printf("Deleted %d\n", t->data);
    free(t);
}

void deletePos(int pos) {
    if (pos == 1) { deleteBeg(); return; }
    struct Node* t = head;
    for (int i = 1; i < pos && t; i++) t = t->next;
    if (!t) { printf("Invalid position\n"); return; }
    t->prev->next = t->next;
    if (t->next) t->next->prev = t->prev;
    printf("Deleted %d\n", t->data);
    free(t);
}

void searchAll(int key) {
    int pos = 1, found = 0;
    printf("Positions of %d: ", key);
    for (struct Node* t = head; t; t = t->next, pos++) {
        if (t->data == key) { printf("%d ", pos); found = 1; }
    }
    if (!found) printf("Not found");
    printf("\n");
}

void displayForward() {
    struct Node* t = head;
    printf("Forward: ");
    while (t) { printf("%d <-> ", t->data); t = t->next; }
    printf("NULL\n");
}

void displayBackward() {
    if (!head) { printf("Backward: NULL\n"); return; }
    struct Node* t = head;
    while (t->next) t = t->next;
    printf("Backward: ");
    while (t) { printf("%d <-> ", t->data); t = t->prev; }
    printf("NULL\n");
}

int main() {
    insertBeg(20);
    insertBeg(10);
    insertEnd(20);
    insertPos(30, 3);
    displayForward();
    displayBackward();
    searchAll(20);
    deleteBeg();
    deletePos(2);
    deleteEnd();
    displayForward();
    return 0;
}
