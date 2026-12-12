/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEntryAt main_0201168c_usa_entry_at
/* NAMES END */
struct Entries {
    unsigned char reserved[0xc8];
    void * *items;
    unsigned int count;
};

void * GetEntryAt(const struct Entries *entries, unsigned int index) {
    if (index >= entries->count) return 0;
    return entries->items[index];
}
