#ifndef STACK_H
#define STACK_H
#include "page.h"

// Stack structure for navigation history
typedef struct stack {
    struct page *current_page;
    struct stack *next;
} nodeStack, *Stack;

// Stack operations
void push(Stack *stack, Page *value);
Page *pop(Stack *stack);
void free_stack(Stack *stack);

#endif
