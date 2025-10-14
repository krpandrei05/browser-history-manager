#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

// Push a page to the top of the stack
void push(Stack *stack, Page *value) {
    Stack new_node = (Stack)malloc(sizeof(nodeStack));
    new_node->current_page = value;
    new_node->next = *stack;
    *stack = new_node;
}

// Pop the top page from the stack
Page *pop(Stack *stack) {
    if (*stack == NULL) {
        return NULL;
    }
    Stack aux = *stack;
    Page *value = aux->current_page;
    *stack = aux->next;
    free(aux);
    return value;
}

// Free the entire stack
void free_stack(Stack *stack) {
    while (*stack) {
        pop(stack);
    }
}
