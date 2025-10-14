#include <stdio.h>
#include <stdlib.h>
#include "tab.h"

// Initialize a new tab
Tab *init_tab(int id, Page *default_page) {
    Tab *tab = (Tab *)malloc(sizeof(Tab));
    tab->id = id;
    tab->current_page = default_page;
    tab->forward_stack = NULL;
    tab->backward_stack = NULL;
    return tab;
}

// Add a new tab node to the circular doubly linked list
Tab *add_tab(TabsList *list, int global_id, Page *default_page) {
    // Create tab
    Tab *new_tab = init_tab(global_id, default_page);

    // Create node in the list
    TabNode *new_node = (TabNode *)malloc(sizeof(TabNode));
    new_node->current_tab = new_tab;

    new_node->next = list->sentinel;
    new_node->prev = list->sentinel->prev;
    list->sentinel->prev->next = new_node;
    list->sentinel->prev = new_node;

    return new_tab;
}
