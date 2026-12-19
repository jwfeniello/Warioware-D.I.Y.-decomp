/* WarioWare D.I.Y., ARM946E-S. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceKeyboardCells main_0203c7e0_usa_angr
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

typedef struct Entry_203c7e0 {
    u8 pad_0[0x14];
    s16 x;
    s16 y;
    u8 pad_18[0x170 - 0x18];
} Entry_203c7e0;

typedef struct st_203c7e0_0 {
    u8 pad_0[0x7870];
    Entry_203c7e0 entries[36];
    u8 pad_ac30[0xb4d0 - 0xac30];
    u32 field_b4d0;
    u8 pad_b4d4[4];
    s32 field_b4d8;
} st_203c7e0_0;

extern int SetControlVisibility();

/* Places the keyboard's text cells from (a1, a2) and shows the ones in use
 * (`length`, 0xB4D8): in the full layout two rows of 18 cells 11 pixels
 * apart, in the number layout one row 16 pixels apart with a gap after
 * every four. */
void PlaceKeyboardCells(st_203c7e0_0 *a0, unsigned short a1, short a2, unsigned int a3)
{
    int i;
    Entry_203c7e0 *e;
    s16 y2;
    s16 y;

    i = 0;
    do {
        SetControlVisibility(&a0->entries[i], 0);
        i++;
    } while (i < 36);
    y = a2;
    y2 = a2 + 16;
    e = a0->entries;
    for (i = 0; i < a0->field_b4d8; i++) {
        if (a0->field_b4d0 == 0) {
            if (i < 18) {
                a0->entries[i].x = a1 + i * 11;
                a0->entries[i].y = y;
            } else {
                a0->entries[i].x = a1 + (i - 18) * 11;
                a0->entries[i].y = y2;
            }
        } else {
            a0->entries[i].x = a1 + i * 16 + (i / 4) * 16;
            a0->entries[i].y = y;
        }
        SetControlVisibility(&e[i], 1);
    }
}
