#ifndef BROWSER_H
#define BROWSER_H
#include <stdio.h>
#include "page.h"
#include "stack.h"
#include "tab.h"

// Browser structure with current tab and list of all tabs
typedef struct browser {
    struct tab *current;
    struct tabsList list;
} Browser;

// Browser setup and cleanup
Browser *init_browser(int global_id, Page *default_page);
void free_memory(Browser *browser, PagesList *pages, Page *defaultPage);

// Browser tab management
void new_tab(Browser *browser, int global_id, Page *defaultPage);
void close_tab(Browser *browser, FILE *out);
void open_tab(Browser *browser, int id, FILE *out);
void next_tab(Browser *browser);
void prev_tab(Browser *browser);

// Page navigation
void page_id(Browser *browser, PagesList pages, int id, FILE *out);
void backward(Browser *browser, FILE *out);
void forward(Browser *browser, FILE *out);

// Printing and history
void print_tab_id_info(Browser *browser, FILE *out);
void print_history_id(Browser *browser, int id, FILE *out);

#endif
