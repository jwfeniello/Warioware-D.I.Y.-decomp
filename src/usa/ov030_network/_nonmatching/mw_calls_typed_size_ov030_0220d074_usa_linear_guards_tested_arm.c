/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Copy32 target_02095540
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern void Copy32(u32, u32, u32);

typedef struct Entry {
    u8 a;
    u8 b;
    u8 level;
    u8 kind : 7;
    u8 flag : 1;
} Entry;

typedef struct Obj {
    u8 pad[0x444];
    Entry entries[11];
    u8 data[16][0xc0];
} Obj;

#pragma always_inline on
static inline u8 GetLevel(u16 v) {
    return ((v & 2) == 0) ? (u8)((v >> 2) + 0x19) : (u8)(v >> 2);
}

void ov030_0220d074_usa_linear_guards(s32 arg0, void * arg1, u8 arg2, Obj * arg3) {
    u16 value0 = *(u16 *)((u8 *)arg1 + 2);
    Entry *e = &arg3->entries[arg0];
    u8 *dst = arg3->data[0];
    u32 off = arg0 * 0xc0;
    u8 level = GetLevel(value0);
    if (level > e->level) {
        e->level = level;
        e->kind = arg2;
    }
    Copy32((u32)arg1, (u32)(dst + off), 0xc0);
}
