struct Point { short x; short y; };
struct Entry {
    unsigned char reserved[0x14];
    struct Point point;
    unsigned char padding[0x1c8 - 0x18];
    int index;
};
extern const short target_020b8050[];
extern const short target_020b8068[];

void main_0204246c_usa_related_routine(struct Entry *entry, struct Entry *out) {
    if (!out) return;
    int i = entry->index;
    out->point.x = target_020b8050[i];
    out->point.y = target_020b8068[i];
}
