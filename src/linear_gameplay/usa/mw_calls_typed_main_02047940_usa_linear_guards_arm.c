/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsAnimationFinished main_02047940_usa_linear_guards
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

s32 IsAnimationFinished(void * arg0) {
    u32 value0;
    u32 value1;
    u32 value2;
    u16 value3;
    value0 = *(u32 *)((((u32)arg0) + 0x24));
    value1 = *(u32 *)((((u32)arg0) + 0x20));
    value2 = *(u32 *)(((u32)arg0));
    value3 = *(u16 *)((value1 + ((value0 - 0x1) * 0xcu)));
    if (((s32)(value2) >= (s32)((value3 << 0xcu)))) {
    } else {
    }
    return (((s32)(value2) >= (s32)((value3 << 0xcu))) ? 1 : 0);
}

