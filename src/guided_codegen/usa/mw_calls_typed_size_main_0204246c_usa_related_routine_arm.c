/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTextControlPos224 main_0204246c_usa_related_routine
/* NAMES END */
struct Point { short x; short y; };
struct Entry {
    unsigned char reserved[0x14];
    struct Point point;
    unsigned char padding[0x1c8 - 0x18];
    int index;
};
extern const short target_020b8050[];
extern const short target_020b8068[];

void GetTextControlPos224(struct Entry *entry, struct Entry *out) {
    if (!out) return;
    int i = entry->index;
    out->point.x = target_020b8050[i];
    out->point.y = target_020b8068[i];
}
