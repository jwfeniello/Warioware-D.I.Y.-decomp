/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Copy32 target_02095540
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern void Copy32(u32, u32, u32);

void ov030_0220d028_usa_linear_guards(u8 arg0, void * arg1, u8 arg2, void * arg3) {
    u16 value0;
    u8 value1;
    *(u8 *)((((u32)arg3) + 0x46d)) = arg0;
    value0 = *(u16 *)((((u32)arg1) + 0x2));
    if (((u32)((value0 & 2)) == (u32)(0))) {
    }
    *(u8 *)((((u32)arg3) + 0x46e)) = ((((u32)((value0 & 2)) == (u32)(0)) ? (((s32)(value0) >> 2) + 0x19) : ((s32)(value0) >> 2)) & 0xffu);
    value1 = *(u8 *)((((u32)arg3) + 0x46f));
    *(u8 *)((((u32)arg3) + 0x46f)) = ((value1 & ~ 0x7fu) | (arg2 & 0x7fu));
    Copy32(((u32)arg1), (((u32)arg3) + 0xbf0), 0xc0u);
    return;
}

