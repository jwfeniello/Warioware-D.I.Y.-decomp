/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEntryPointFromTableB main_020423f4_usa_coord_state
/* NAMES END */
struct Point { short x; short y; };
struct Entry {
    unsigned char reserved[0x14];
    struct Point point;
    unsigned char padding[0x1c8 - 0x18];
    int index;
};
extern const short target_020b80b6[];
extern const short target_020b809e[];

void SetEntryPointFromTableB(struct Entry *entry) {
    int i = entry->index;
    entry->point.x = target_020b80b6[i];
    entry->point.y = target_020b809e[i];
}
