struct Record { unsigned char reserved[0x26]; unsigned short value; };
extern struct Record target_021a2d24;
unsigned short target_0202d37c(void);

unsigned int main_0202d3c4_usa_game_accessor(void) {
    unsigned int value = target_021a2d24.value;
    unsigned int other = target_0202d37c();
    if (value <= other) value = other;
    return value;
}
