#include <stdio.h>
#include <stdlib.h>
#include "browser.h"
#include "stack.h"
#include "page.h"
#include "tab.h"

// Initialize the browser and create the first tab (ID = 0)
Browser *init_browser(int global_id, Page *defaultPage) {
    Browser *browser = (Browser *)malloc(sizeof(Browser));

    // Create the sentinel node for the circular doubly linked list
    TabNode *sentinel = (TabNode *)malloc(sizeof(TabNode));
    sentinel->current_tab = (Tab *)malloc(sizeof(Tab));
    sentinel->next = sentinel;
    sentinel->prev = sentinel;

    browser->list.sentinel = sentinel;

    // Add the first tab (ID = 0)
    Tab *tab0 = add_tab(&browser->list, global_id, defaultPage);
    browser->current = tab0;

    return browser;
}

// Free all memory (pages, default page, browser, tabs, stacks)
void free_memory(Browser *browser, PagesList *pages, Page *defaultPage) {
    // Free all pages
    free_pages(pages);

    // Free default page
    free(defaultPage->description);
    free(defaultPage);

    // Free all tabs and stacks
    TabNode *sentinel = browser->list.sentinel;
    TabNode *current = sentinel->next;

    while (current != sentinel) {
        TabNode *to_delete = current;
        Tab *tab = current->current_tab;
        current = current->next;

        free_stack(&tab->forward_stack);
        free_stack(&tab->backward_stack);
        free(tab);
        free(to_delete);
    }

    // Free sentinel and browser
    free(sentinel->current_tab);
    free(sentinel);
    free(browser);
}
