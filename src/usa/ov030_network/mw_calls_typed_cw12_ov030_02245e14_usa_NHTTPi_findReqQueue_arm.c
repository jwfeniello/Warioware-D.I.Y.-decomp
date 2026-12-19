

struct Q {
    struct Q *prev, *next;
    int id;
};
extern struct Q *target_0225586c;

struct Q *ov030_02245e14_usa_NHTTPi_findReqQueue(int id) {
    struct Q *p;
    struct Q *head;
    struct Q *found;
    found = 0;
    p = target_0225586c;
    head = p;
    if (head) {
        if (p->id == id)
            found = p;
        else
            for (p = p->next; p != head; p = p->next) {
                if (p->id == id) {
                    found = p;
                    break;
                }
            }
    }
    return found;
}
