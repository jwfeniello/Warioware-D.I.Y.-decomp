/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecoveredRoutine_0220dbc0 ov030_0220dbc0_usa_RecoveredRoutine
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_0224bc2c;
u8 target_0220dd0c(void *);
void MemCopyAsm(void *, u32, u32);

typedef struct Entry { u8 a; u8 b; u8 c; u8 d; u8 data[0x20]; } Entry;
u8 RecoveredRoutine_0220dbc0(void *arg0) {
    Entry *entry = (Entry *)((u8 *)arg0 + 0x300);
    u8 index = target_0220dd0c(arg0);
    u32 mode;
    entry += index;
    mode = (u32)(M2C_FIELD(arg0, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if (mode == 0 || mode == 6) {
        MemCopyAsm(&target_0224bc2c, (u32)entry->data, 8U);
        entry->d = 8;
        entry->b = 8;
        index += 1;
    }
    return index;
}