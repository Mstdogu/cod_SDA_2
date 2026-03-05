#ifndef COMPUTER_H
#define COMPUTER_H

#include <stdio.h>

#define STR 64

typedef struct {
    char model[STR];
    char procesor[STR];
    int  memoria;     // GB
    double viteza;    // GHz
    double pret;
} Computer;

typedef struct Node {
    Computer info;
    struct Node* next;
} Node;

extern Node* head;

void createList(void);
int  isEmpty(void);

void readComputer(Computer* c);
void printComputer(const Computer* c);

void inputN(int n);
void printListWithAddresses(void);

Node* searchByModel(const char* model);
int   modifyByModel(const char* model);

Node* lastNode(void);
int   lengthList(void);

int   swapByIndex(int i, int j);

void  sortByPrice(int ascending);

void  freeList(void);

// utilitare input
void flushLine(void);
void readLine(const char* prompt, char* out, int cap);

#endif