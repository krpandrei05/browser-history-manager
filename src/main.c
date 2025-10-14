#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "browser.h"
#include "page.h"
#include "tab.h"
#include "stack.h"

// Entry point of the Browser History Manager
int main() {
    // Open input and output files
    FILE *in = fopen("data/input.txt", "r");
    if (in == NULL) {
        fprintf(stderr, "Error: Could not open input.txt for reading.\n");
        return 1;
    }

    FILE *out = fopen("data/output.txt", "w");
    if (out == NULL) {
        fprintf(stderr, "Error: Could not open output.txt for writing.\n");
        fclose(in);
        return 1;
    }

    // ============================
    // Load all pages from input
    // ============================
    int nr_pages;
    fscanf(in, "%d\n", &nr_pages);
    PagesList pages = NULL;

    for (int i = 0; i < nr_pages; i++) {
        int id;
        char url[50];
        char *description = (char *)malloc(256 * sizeof(char));

        fscanf(in, "%d\n", &id);
        fgets(url, sizeof(url), in);

        // Remove newline from URL
        if (url[strlen(url) - 1] == '\n')
            url[strlen(url) - 1] = '\0';

        // Keep newline in description
        fgets(description, 256, in);
        description = (char *)realloc(description, (strlen(description) + 1) * sizeof(char));

        add_page(&pages, id, url, description);

        free(description);
        description = NULL;
    }

    // ============================
    // Initialize browser and default tab
    // ============================
    int global_id = 0;
    Page *defaultPage = default_page();
    Browser *browser = init_browser(global_id, defaultPage);

    // ============================
    // Process all operations
    // ============================
    int nr_operations;
    fscanf(in, "%d\n", &nr_operations);

    for (int i = 0; i < nr_operations; i++) {
        char *line = (char *)malloc(256 * sizeof(char));
        fgets(line, 256, in);
        line = (char *)realloc(line, (strlen(line) + 1) * sizeof(char));

        // Remove newline
        if (line[strlen(line) - 1] == '\n')
            line[strlen(line) - 1] = '\0';

        // Execute browser operations
        if (strcmp(line, "NEW_TAB") == 0) {
            global_id++;
            new_tab(browser, global_id, defaultPage);
        } else if (strcmp(line, "CLOSE") == 0) {
            close_tab(browser, out);
        } else if (strncmp(line, "OPEN", 4) == 0) {
            int id;
            sscanf(line + 5, "%d", &id);
            open_tab(browser, id, out);
        } else if (strcmp(line, "NEXT") == 0) {
            next_tab(browser);
        } else if (strcmp(line, "PREV") == 0) {
            prev_tab(browser);
        } else if (strncmp(line, "PAGE", 4) == 0) {
            int id;
            sscanf(line + 5, "%d", &id);
            page_id(browser, pages, id, out);
        } else if (strcmp(line, "BACKWARD") == 0) {
            backward(browser, out);
        } else if (strcmp(line, "FORWARD") == 0) {
            forward(browser, out);
        } else if (strcmp(line, "PRINT") == 0) {
            print_tab_id_info(browser, out);
        } else if (strncmp(line, "PRINT_HISTORY", 13) == 0) {
            int id;
            sscanf(line + 14, "%d", &id);
            print_history_id(browser, id, out);
        }

        free(line);
        line = NULL;
    }

    // ============================
    // Free all memory and close files
    // ============================
    free_memory(browser, &pages, defaultPage);
    fclose(in);
    fclose(out);

    return 0;
}
