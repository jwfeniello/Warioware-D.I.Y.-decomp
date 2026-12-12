/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLatestDate main_0202d3c4_usa_game_accessor
#define GetCurrentDayNumber target_0202d37c
/* NAMES END */
struct Record { unsigned char reserved[0x26]; unsigned short value; };
extern struct Record target_021a2d24;
unsigned short GetCurrentDayNumber(void);

unsigned int GetLatestDate(void) {
    unsigned int value = target_021a2d24.value;
    unsigned int other = GetCurrentDayNumber();
    if (value <= other) value = other;
    return value;
}
