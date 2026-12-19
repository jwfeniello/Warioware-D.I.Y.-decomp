/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
#define DWCi_AC_GetMemPtr target_0220c9b8
#define str_FREESPOTNINTENDOWFC target_0224bc2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u32 strncmp(u32, u32, u32);
extern u32 DWCi_AC_GetMemPtr(u32);
extern u8 str_FREESPOTNINTENDOWFC[];

s32 ov030_0220db74_usa_recovered_types(s32 arg0) {
    u32 result0;
    u8 value1;
    u32 result2;
    result0 = DWCi_AC_GetMemPtr(0x10u);
    value1 = ((struct { unsigned char mode:4; unsigned char unused:4; } *)(result0 + 0xd0c))->mode;
    if (((u32)(value1) != (u32)(0))) {
    }
    if ((!(((u32)(value1) != (u32)(0))) || ((u32)(value1) == (u32)(6)))) {
        result2 = strncmp((arg0 + 0xc), ((u32)str_FREESPOTNINTENDOWFC), 8);
        if (((u32)(result2) == (u32)(0))) {
            return 8;
        }
    }
    return 0;
}
