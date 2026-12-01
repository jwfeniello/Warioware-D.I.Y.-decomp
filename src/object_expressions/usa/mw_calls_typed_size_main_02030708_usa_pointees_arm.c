typedef unsigned char u8;
typedef signed int s32;

void target_0202d610(u8 *data, s32 bitOffset, s32 bitCount, s32 value);

struct CellRows {
    u8 padding[0xE5B9];
    u8 cells[6][6];
};

void main_02030708_usa_pointees(struct CellRows *state, s32 row) {
    s32 column;

    if (row < 0) return;
    if (row >= 6) return;

    for (column = 0; column < 6; ++column) {
        target_0202d610(&state->cells[row][column], 0, 4, 0);
    }
}
