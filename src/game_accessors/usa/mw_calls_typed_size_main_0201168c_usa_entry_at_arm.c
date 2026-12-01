struct Entries {
    unsigned char reserved[0xc8];
    void * *items;
    unsigned int count;
};

void * main_0201168c_usa_entry_at(const struct Entries *entries, unsigned int index) {
    if (index >= entries->count) return 0;
    return entries->items[index];
}
