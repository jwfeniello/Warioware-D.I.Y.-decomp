/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEntryPointFromTableA main_020423c8_usa_coord_state
/* NAMES END */
struct Point { short x; short y; };
struct Entry {
    unsigned char reserved[0x14];
    struct Point point;
    unsigned char padding[0x1c8 - 0x18];
    int index;
};
extern const short target_020b8098[];
extern const short target_020b8074[];

void SetEntryPointFromTableA(struct Entry *entry) {
    int i = entry->index;
    entry->point.x = target_020b8098[i];
    entry->point.y = target_020b8074[i];
}
