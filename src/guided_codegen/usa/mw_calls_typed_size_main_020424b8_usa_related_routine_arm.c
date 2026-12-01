struct Point { short x; short y; };
struct Entry {
    unsigned char reserved[0x14];
    struct Point point;
    unsigned char padding[0x1c8 - 0x18];
    int index;
};
extern const short target_020b80bc[];
extern const short target_020b8062[];

void main_020424b8_usa_related_routine(struct Entry *entry, struct Entry *out) {
    if (!out) return;
    int i = entry->index;
    out->point.x = target_020b80bc[i];
    out->point.y = target_020b8062[i];
}
