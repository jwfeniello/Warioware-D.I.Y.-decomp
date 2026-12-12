/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearRuleRow main_02030708_usa_pointees
#define WriteRuleBits target_0202d610
/* NAMES END */
typedef unsigned char u8;
typedef signed int s32;

void WriteRuleBits(u8 *data, s32 bitOffset, s32 bitCount, s32 value);

struct CellRows {
    u8 padding[0xE5B9];
    u8 cells[6][6];
};

void ClearRuleRow(struct CellRows *state, s32 row) {
    s32 column;

    if (row < 0) return;
    if (row >= 6) return;

    for (column = 0; column < 6; ++column) {
        WriteRuleBits(&state->cells[row][column], 0, 4, 0);
    }
}
