#ifndef PAGE_H
#define PAGE_H

// Page structure and linked list definition
typedef struct page {
    int id;
    char url[50];
    char *description;
} Page;

typedef struct pageNode {
    struct page current_page;
    struct pageNode *next;
} PageNode, *PagesList;

// Page list operations
Page *default_page();
void add_page(PagesList *list, int id, char *url, char *description);
Page *find_page(PagesList list, int id);
void free_pages(PagesList *list);

#endif
