/* WarioWare D.I.Y., ARM946E-S. */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

typedef struct KeyboardCell {
    u8 pad_0[0x14];
    s16 x;
    s16 y;
    u8 pad_18[0x170 - 0x18];
} KeyboardCell;

typedef struct KeyboardCells {
    u8 pad_0[0x7870];
    KeyboardCell cells[36];
    u8 pad_ac30[0xb4d0 - 0xac30];
    u32 numberLayout; /* 0xB4D0 */
    u8 pad_b4d4[4];
    s32 length; /* 0xB4D8 */
} KeyboardCells;

extern int SetControlVisibility();

#pragma always_inline on
static inline void SetCellPosition(KeyboardCell *cell, s16 x, s16 y)
{
    cell->x = x;
    cell->y = y;
}

/* Places the keyboard's text cells from (x, y) and shows the ones in use:
 * in the full layout two rows of 18 cells 11 pixels apart, in the number
 * layout one row 16 pixels apart with a gap after every four. */
void PlaceKeyboardCells(KeyboardCells *keyboard, int x, int y)
{
    int i;

    for (i = 0; i < 36; i++)
        SetControlVisibility(&keyboard->cells[i], 0);
    for (i = 0; i < keyboard->length; i++) {
        if (keyboard->numberLayout == 0) {
            if (i < 18)
                SetCellPosition(&keyboard->cells[i], x + i * 11, y);
            else
                SetCellPosition(&keyboard->cells[i], x + (i - 18) * 11, y + 16);
        } else
            SetCellPosition(&keyboard->cells[i], x + i * 16 + (i / 4) * 16, y);
        SetControlVisibility(&keyboard->cells[i], 1);
    }
}
