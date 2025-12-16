#ifndef STACK_H
#define STACK_H

typedef struct {
    int x;
    int y;
    int yon;
} Pozisyon;

typedef struct StackNode {
    Pozisyon veri;
    struct StackNode* next;
} StackNode;

typedef struct {
    StackNode* top;
    int size;
} Stack;

void stackInit(Stack* s);
void push(Stack* s, Pozisyon p);
Pozisyon pop(Stack* s);
Pozisyon peek(Stack* s);
int isEmpty(Stack* s);
int getSize(Stack* s);
void clearStack(Stack* s);

#endif