/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u32 strncmp(u32, u32, u32);
extern u32 target_0220c9b8(u32);
extern u8 target_0224bc2c[];

s32 ov030_0220db74_usa_recovered_types(s32 arg0) {
    u32 result0;
    u8 value1;
    u32 result2;
    result0 = target_0220c9b8(0x10u);
    value1 = ((struct { unsigned char mode:4; unsigned char unused:4; } *)(result0 + 0xd0c))->mode;
    if (((u32)(value1) != (u32)(0))) {
    }
    if ((!(((u32)(value1) != (u32)(0))) || ((u32)(value1) == (u32)(6)))) {
        result2 = strncmp((arg0 + 0xc), ((u32)target_0224bc2c), 8);
        if (((u32)(result2) == (u32)(0))) {
            return 8;
        }
    }
    return 0;
}
