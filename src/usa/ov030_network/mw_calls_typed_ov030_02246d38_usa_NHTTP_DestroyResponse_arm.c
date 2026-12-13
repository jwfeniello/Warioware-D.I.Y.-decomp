

struct Node {
    struct Node *next;
};
struct Response {
    int pad[4];
    void *all, *found, *reserved;
    struct Node *head;
};
extern void (*target_02255858)(void *);

void ov030_02246d38_usa_NHTTP_DestroyResponse(struct Response *res) {
    while (res->head) {
        struct Node *next = res->head->next;
        target_02255858(res->head);
        res->head = next;
    }
    if (res->all)
        target_02255858(res->all);
    if (res->found)
        target_02255858(res->found);
    target_02255858(res);
}
