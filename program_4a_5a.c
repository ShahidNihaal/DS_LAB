#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};
struct Node* head = NULL;

struct Node* createNode(int val) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = val;
    n->next = NULL;
    return n;
}

void insertFirst(int val) {
    struct Node* n = createNode(val);
    n->next = head;
    head = n;
}

void insertEnd(int val) {
    struct Node* n = createNode(val);
    if (!head) { head = n; return; }
    struct Node* t = head;
    while (t->next) t = t->next;
    t->next = n;
}

void insertPos(int val, int pos) {
    if (pos == 1) { insertFirst(val); return; }
    struct Node* t = head;
    for (int i = 1; i < pos - 1 && t; i++) t = t->next;
    if (!t) { printf("Invalid position\n"); return; }
    struct Node* n = createNode(val);
    n->next = t->next;
    t->next = n;
}

void deleteFirst() {
    if (!head) { printf("List is empty\n"); return; }
    struct Node* t = head;
    head = head->next;
    printf("Deleted %d\n", t->data);
    free(t);
}

void deleteEnd() {
    if (!head) { printf("List is empty\n"); return; }
    if (!head->next) { printf("Deleted %d\n", head->data); free(head); head = NULL; return; }
    struct Node* t = head;
    while (t->next->next) t = t->next;
    printf("Deleted %d\n", t->next->data);
    free(t->next);
    t->next = NULL;
}

void deleteValue(int val) {
    if (!head) { printf("List is empty\n"); return; }
    if (head->data == val) { deleteFirst(); return; }
    struct Node* t = head;
    while (t->next && t->next->data != val) t = t->next;
    if (!t->next) { printf("Element not found\n"); return; }
    struct Node* del = t->next;
    t->next = del->next;
    printf("Deleted %d\n", del->data);
    free(del);
}

void display() {
    if (!head) { printf("List is empty\n"); return; }
    struct Node* t = head;
    printf("List: ");
    while (t) { printf("%d -> ", t->data); t = t->next; }
    printf("NULL\n");
}

int main() {
    int ch, val, pos;
    while (1) {
        printf("\n1.InsFirst 2.InsPos 3.InsEnd 4.DelFirst 5.DelVal 6.DelEnd 7.Display 8.Exit\nChoice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: printf("Val: "); scanf("%d", &val); insertFirst(val); break;
            case 2: printf("Val Pos: "); scanf("%d%d", &val, &pos); insertPos(val, pos); break;
            case 3: printf("Val: "); scanf("%d", &val); insertEnd(val); break;
            case 4: deleteFirst(); break;
            case 5: printf("Val: "); scanf("%d", &val); deleteValue(val); break;
            case 6: deleteEnd(); break;
            case 7: display(); break;
            case 8: exit(0);
            default: printf("Invalid\n");
        }
    }
    return 0;
}
