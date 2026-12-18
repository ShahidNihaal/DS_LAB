#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* insertEnd(struct Node* head, int val) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = val; n->next = NULL;
    if (!head) return n;
    struct Node* t = head;
    while (t->next) t = t->next;
    t->next = n;
    return head;
}

void display(struct Node* head) {
    struct Node* t = head;
    while (t) { printf("%d -> ", t->data); t = t->next; }
    printf("NULL\n");
}

void sortList(struct Node* head) {
    for (struct Node* i = head; i && i->next; i = i->next)
        for (struct Node* j = i->next; j; j = j->next)
            if (i->data > j->data) {
                int tmp = i->data; i->data = j->data; j->data = tmp;
            }
}

struct Node* reverseList(struct Node* head) {
    struct Node *prev = NULL, *curr = head, *next = NULL;
    while (curr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

struct Node* concat(struct Node* h1, struct Node* h2) {
    if (!h1) return h2;
    struct Node* t = h1;
    while (t->next) t = t->next;
    t->next = h2;
    return h1;
}

void search(struct Node* head, int key) {
    int pos = 1;
    for (struct Node* t = head; t; t = t->next, pos++) {
        if (t->data == key) { printf("Element %d found at position %d\n", key, pos); return; }
    }
    printf("Element %d not found\n", key);
}

int countNodes(struct Node* head) {
    int cnt = 0;
    for (struct Node* t = head; t; t = t->next) cnt++;
    return cnt;
}

int main() {
    struct Node *l1 = NULL, *l2 = NULL;
    l1 = insertEnd(l1, 30); l1 = insertEnd(l1, 10); l1 = insertEnd(l1, 20);
    l2 = insertEnd(l2, 50); l2 = insertEnd(l2, 40);
    printf("List 1: "); display(l1);
    sortList(l1);
    printf("Sorted List 1: "); display(l1);
    l1 = reverseList(l1);
    printf("Reversed List 1: "); display(l1);
    l1 = concat(l1, l2);
    printf("Concatenated List: "); display(l1);
    search(l1, 20);
    printf("Total nodes: %d\n", countNodes(l1));
    return 0;
}
