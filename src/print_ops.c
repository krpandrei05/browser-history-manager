#include <stdio.h>
#include <stdlib.h>
#include "browser.h"
#include "stack.h"
#include "page.h"
#include "tab.h"

// ============================
// Operation 9: PRINT
// Print all tab IDs in order and the current page description
// ============================
void print_tab_id_info(Browser *browser, FILE *out) {
    TabNode *sentinel = browser->list.sentinel;
    TabNode *current_tab = sentinel->next;

    while (current_tab != sentinel && current_tab->current_tab != browser->current)
        current_tab = current_tab->next;

    TabNode *start_tab = current_tab;
    do {
        if (current_tab != sentinel)
            fprintf(out, "%d ", current_tab->current_tab->id);
        current_tab = current_tab->next;
    } while (current_tab != start_tab);

    fprintf(out, "\n");
    fprintf(out, "%s", browser->current->current_page->description);
}

// ============================
// Operation 10: PRINT_HISTORY <ID>
// Print browsing history (forward, current, backward)
// ============================
void print_history_id(Browser *browser, int id, FILE *out) {
    TabNode *aux_tab = browser->list.sentinel->next;

    while (aux_tab != browser->list.sentinel) {
        if (aux_tab->current_tab->id == id) {
            Stack forward_stack = aux_tab->current_tab->forward_stack;
            Stack reverse_stack = NULL;

            // Reverse forward stack for correct order
            while (forward_stack) {
                push(&reverse_stack, forward_stack->current_page);
                forward_stack = forward_stack->next;
            }

            while (reverse_stack) {
                fprintf(out, "%s\n", reverse_stack->current_page->url);
                pop(&reverse_stack);
            }

            fprintf(out, "%s\n", aux_tab->current_tab->current_page->url);

            Stack backward_stack = aux_tab->current_tab->backward_stack;
            while (backward_stack) {
                fprintf(out, "%s\n", backward_stack->current_page->url);
                backward_stack = backward_stack->next;
            }
            return;
        }
        aux_tab = aux_tab->next;
    }

    fprintf(out, "403 Forbidden\n");
}
