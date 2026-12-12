/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsNetworkEntryValid main_02021f9c_usa_related_entry
#define MemClearWrapper target_02020b8c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

struct EntryTable {
    u8 reserved0[0x8c];
    u32 count;
    u8 reserved90[0x31cc - 0x90];
    u8 (*entries)[12];
};

void MemClearWrapper(int line);
int target_02244e78(const void *entry);

int IsNetworkEntryValid(struct EntryTable *table, u32 index) {
    if (table->entries == 0 || index >= table->count) {
        MemClearWrapper(0x7ff);
    }
    return target_02244e78(table->entries[index]) != 0;
}
