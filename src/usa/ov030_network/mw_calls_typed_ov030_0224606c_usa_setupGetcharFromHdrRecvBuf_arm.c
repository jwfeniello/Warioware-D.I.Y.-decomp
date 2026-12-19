

struct Block {
    struct Block *next;
};

struct Response {
    int padding[7];
    struct Block *first;
};

void ov030_0224606c_usa_setupGetcharFromHdrRecvBuf(struct Response *res, int i, struct Block **out,
                                                   int *index) {
    if (i < 1024) {
        *out = 0;
        *index = i;
    } else {
        int n = (i - 1024) >> 9;
        struct Block *p = res->first;
        while (n--)
            p = p->next;
        *out = p;
        *index = (i - 1024) & 511;
    }
}
