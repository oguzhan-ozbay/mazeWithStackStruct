#include "Stack.h"
#include <stdlib.h>

void stackInit(Stack* s) {
    s->top = NULL;
    s->size = 0;
}

void push(Stack* s, Pozisyon p) {
    StackNode* node = (StackNode*)malloc(sizeof(StackNode));
    node->veri = p;
    node->next = s->top;
    s->top = node;
    s->size++;
}

Pozisyon pop(Stack* s) {
    Pozisyon bos = {-1, -1, -1};
    if (isEmpty(s)) return bos;
    
    StackNode* temp = s->top;
    Pozisyon p = temp->veri;
    s->top = temp->next;
    free(temp);
    s->size--;
    return p;
}

Pozisyon peek(Stack* s) {
    Pozisyon bos = {-1, -1, -1};
    if (isEmpty(s)) return bos;
    return s->top->veri;
}

int isEmpty(Stack* s) {
    return s->top == NULL;
}

int getSize(Stack* s) {
    return s->size;
}

void clearStack(Stack* s) {
    while (!isEmpty(s)) {
        pop(s);
    }
}