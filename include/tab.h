#ifndef TAB_H
#define TAB_H
#include "stack.h"
#include "page.h"

// Tab structure representing one browser tab
typedef struct tab {
    int id;
    struct page *current_page;
    struct stack *backward_stack;
    struct stack *forward_stack;
} Tab;

// Doubly circular linked list of tabs
typedef struct tabNode {
    struct tab *current_tab;
    struct tabNode *next, *prev;
} TabNode;

typedef struct tabsList {
    struct tabNode *sentinel;
} TabsList;

// Tab operations
Tab *init_tab(int id, Page *default_page);
Tab *add_tab(TabsList *list, int global_id, Page *default_page);

#endif
