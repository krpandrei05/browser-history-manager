#include <stdio.h>
#include <stdlib.h>
#include "browser.h"
#include "stack.h"
#include "page.h"
#include "tab.h"

// ============================
// Operation 6: PAGE <ID>
// Open a new page by ID inside the current tab
// ============================
void page_id(Browser *browser, PagesList pages, int id, FILE *out) {
    Page *target_page = find_page(pages, id);

    if (target_page == NULL) {
        fprintf(out, "403 Forbidden\n");
        return;
    }

    Tab *current_tab = browser->current;

    push(&current_tab->backward_stack, current_tab->current_page);
    free_stack(&current_tab->forward_stack);
    current_tab->current_page = target_page;
}

// ============================
// Operation 7: BACKWARD
// Move to the previous page in history
// ============================
void backward(Browser *browser, FILE *out) {
    Tab *current_tab = browser->current;

    if (current_tab->backward_stack == NULL) {
        fprintf(out, "403 Forbidden\n");
        return;
    }

    Page *previous_page = pop(&current_tab->backward_stack);
    push(&current_tab->forward_stack, current_tab->current_page);
    current_tab->current_page = previous_page;
}

// ============================
// Operation 8: FORWARD
// Move forward to the next page in history
// ============================
void forward(Browser *browser, FILE *out) {
    Tab *current_tab = browser->current;

    if (current_tab->forward_stack == NULL) {
        fprintf(out, "403 Forbidden\n");
        return;
    }

    Page *next_page = pop(&current_tab->forward_stack);
    push(&current_tab->backward_stack, current_tab->current_page);
    current_tab->current_page = next_page;
}