/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBothScreensBrightness ov000_021e1244_usa
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

u32 SetBothScreensBrightness(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(0x20c94f4u + 0x118u) = 2u;
    *(volatile u32 *)(0x20c94f4u + 0x11cu) = arg1;
    *(volatile u32 *)(0x20c94f4u + 0x12cu) = arg2;
    *(volatile u32 *)(0x20c94f4u + 0x240u) = 2u;
    *(volatile u32 *)(0x20c94f4u + 0x244u) = arg1;
    *(volatile u32 *)(0x20c94f4u + 0x254u) = arg2;
    return 0x20c94f4u;
}
