

struct Node {
    struct Node *prev;
};
extern void (*target_02255858)(void *);

void ov030_02246a78_usa_deleteStrList(struct Node *list) {
    if (!list)
        return;
    do {
        struct Node *item = list->prev;
        if (list != item) {
            struct Node *prev = item->prev;
            target_02255858(item);
            list->prev = prev;
        } else {
            target_02255858(list);
            list = 0;
        }
    } while (list);
}
