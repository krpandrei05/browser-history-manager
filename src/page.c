#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "page.h"

// Create the default page (ID = 0)
Page *default_page() {
    Page *page = (Page *)malloc(sizeof(Page));
    page->id = 0;
    strcpy(page->url, "https://acs.pub.ro/");
    page->description = strdup("Computer Science\n");
    return page;
}

// Add a page to the linked list
void add_page(PagesList *list, int id, char *url, char *description) {
    PageNode *new_node = (PageNode *)malloc(sizeof(PageNode));
    new_node->current_page.id = id;
    strcpy(new_node->current_page.url, url);
    new_node->current_page.description = strdup(description);
    new_node->next = NULL;

    if (*list == NULL) {
        *list = new_node;
        return;
    }

    PagesList aux = *list;
    while (aux->next) {
        aux = aux->next;
    }
    aux->next = new_node;
}

// Find a page by ID
Page *find_page(PagesList list, int id) {
    while (list) {
        if (list->current_page.id == id) {
            return &list->current_page;
        }
        list = list->next;
    }
    return NULL;
}

// Free all pages from the list
void free_pages(PagesList *list) {
    while (*list) {
        PagesList aux = *list;
        *list = (*list)->next;
        free(aux->current_page.description);
        free(aux);
    }
}
