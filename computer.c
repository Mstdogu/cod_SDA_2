#include "computer.h"
#include <stdlib.h>
#include <string.h>

Node* head = NULL;

// ---------- utilitare ----------
void flushLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static void trimNewline(char* s) {
    if (!s) return;
    size_t n = strlen(s);
    if (n && s[n - 1] == '\n') s[n - 1] = '\0';
}

void readLine(const char* prompt, char* out, int cap) {
    if (prompt) printf("%s", prompt);
    if (!fgets(out, cap, stdin)) {
        out[0] = '\0';
        return;
    }
    trimNewline(out);
}

// ---------- baza ----------
void createList(void) {
    head = NULL;
}

int isEmpty(void) {
    return head == NULL;
}

static Node* newNode(Computer c) {
    Node* p = (Node*)malloc(sizeof(Node));
    if (!p) return NULL;
    p->info = c;
    p->next = NULL;
    return p;
}

void readComputer(Computer* c) {
    readLine("Model: ", c->model, STR);
    readLine("Procesor: ", c->procesor, STR);

    printf("Memoria (GB): ");
    while (scanf("%d", &c->memoria) != 1) { flushLine(); printf("Reincearca: "); }
    flushLine();

    printf("Viteza (GHz): ");
    while (scanf("%lf", &c->viteza) != 1) { flushLine(); printf("Reincearca: "); }
    flushLine();

    printf("Pret: ");
    while (scanf("%lf", &c->pret) != 1) { flushLine(); printf("Reincearca: "); }
    flushLine();
}

void printComputer(const Computer* c) {
    printf("%s | %s | %dGB | %.2fGHz | %.2f\n",
           c->model, c->procesor, c->memoria, c->viteza, c->pret);
}

static int pushBack(Computer c) {
    Node* p = newNode(c);
    if (!p) return 0;

    if (!head) { head = p; return 1; }

    Node* t = head;
    while (t->next) t = t->next;
    t->next = p;
    return 1;
}

void inputN(int n) {
    for (int i = 0; i < n; i++) {
        printf("\n--- Element #%d ---\n", i + 1);
        Computer c;
        readComputer(&c);
        if (!pushBack(c)) {
            printf("Eroare: nu s-a putut aloca memorie!\n");
            return;
        }
    }
}

void printListWithAddresses(void) {
    if (!head) {
        printf("Lista este goala.\n");
        return;
    }
    int idx = 0;
    for (Node* p = head; p; p = p->next) {
        printf("[%d] cur=%p next=%p | ",
               idx, (void*)p, (void*)p->next);
        printComputer(&p->info);
        idx++;
    }
}

Node* searchByModel(const char* model) {
    for (Node* p = head; p; p = p->next) {
        if (strcmp(p->info.model, model) == 0) return p;
    }
    return NULL;
}

int modifyByModel(const char* model) {
    Node* p = searchByModel(model);
    if (!p) return 0;

    printf("Introdu noile valori pentru '%s':\n", model);
    readComputer(&p->info);
    return 1;
}

Node* lastNode(void) {
    if (!head) return NULL;
    Node* p = head;
    while (p->next) p = p->next;
    return p;
}

int lengthList(void) {
    int n = 0;
    for (Node* p = head; p; p = p->next) n++;
    return n;
}

int swapByIndex(int i, int j) {
    if (i == j) return 1;
    int n = lengthList();
    if (i < 0 || j < 0 || i >= n || j >= n) return 0;

    if (i > j) { int t = i; i = j; j = t; }

    Node* pi = head;
    for (int k = 0; k < i; k++) pi = pi->next;

    Node* pj = head;
    for (int k = 0; k < j; k++) pj = pj->next;

    Computer tmp = pi->info;
    pi->info = pj->info;
    pj->info = tmp;

    return 1;
}

void sortByPrice(int ascending) {
    int n = lengthList();
    if (n < 2) return;

    for (int pass = 0; pass < n - 1; pass++) {
        Node* p = head;
        while (p && p->next) {
            int cond = ascending
                ? (p->info.pret > p->next->info.pret)
                : (p->info.pret < p->next->info.pret);

            if (cond) {
                Computer tmp = p->info;
                p->info = p->next->info;
                p->next->info = tmp;
            }
            p = p->next;
        }
    }
}

void freeList(void) {
    Node* p = head;
    while (p) {
        Node* nxt = p->next;
        free(p);
        p = nxt;
    }
    head = NULL;
}