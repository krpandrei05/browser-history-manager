#include <stdio.h>
#include <stdlib.h>
#include "browser.h"
#include "stack.h"
#include "page.h"
#include "tab.h"

// ============================
// Operation 1: NEW_TAB
// Create a new tab and make it the current one
// ============================
void new_tab(Browser *browser, int global_id, Page *default_page) {
    Tab *new_tab = add_tab(&browser->list, global_id, default_page);
    browser->current = new_tab;
}

// ============================
// Operation 2: CLOSE
// Close the current tab (except the default one)
// ============================
void close_tab(Browser *browser, FILE *out) {
    TabNode *aux_tab = browser->list.sentinel->next;

    while (aux_tab != browser->list.sentinel) {
        if (aux_tab->current_tab == browser->current)
            break;
        aux_tab = aux_tab->next;
    }

    if (aux_tab->current_tab->id == 0) {
        fprintf(out, "403 Forbidden\n");
        return;
    }

    browser->current = aux_tab->prev->current_tab;
    aux_tab->prev->next = aux_tab->next;
    aux_tab->next->prev = aux_tab->prev;

    free_stack(&aux_tab->current_tab->forward_stack);
    free_stack(&aux_tab->current_tab->backward_stack);
    free(aux_tab->current_tab);
    free(aux_tab);
}

// ============================
// Operation 3: OPEN <ID>
// Switch to a tab by its ID
// ============================
void open_tab(Browser *browser, int id, FILE *out) {
    TabNode *aux_tab = browser->list.sentinel->next;

    while (aux_tab != browser->list.sentinel) {
        if (aux_tab->current_tab->id == id) {
            browser->current = aux_tab->current_tab;
            return;
        }
        aux_tab = aux_tab->next;
    }

    fprintf(out, "403 Forbidden\n");
}

// ============================
// Operation 4: NEXT
// Move to the next tab in the circular list
// ============================
void next_tab(Browser *browser) {
    TabNode *aux_tab = browser->list.sentinel->next;

    while (aux_tab != browser->list.sentinel) {
        if (aux_tab->current_tab == browser->current)
            break;
        aux_tab = aux_tab->next;
    }

    aux_tab = aux_tab->next;
    if (aux_tab == browser->list.sentinel)
        aux_tab = aux_tab->next;

    browser->current = aux_tab->current_tab;
}

// ============================
// Operation 5: PREV
// Move to the previous tab in the circular list
// ============================
void prev_tab(Browser *browser) {
    TabNode *aux_tab = browser->list.sentinel->next;

    while (aux_tab != browser->list.sentinel) {
        if (aux_tab->current_tab == browser->current)
            break;
        aux_tab = aux_tab->next;
    }

    aux_tab = aux_tab->prev;
    if (aux_tab == browser->list.sentinel)
        aux_tab = aux_tab->prev;

    browser->current = aux_tab->current_tab;
}