/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetGlobalMask1E8 main_02038dd0_usa
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

u32 ResetGlobalMask1E8(void)
{
    *(volatile u32 *)(0x20c94f4u + 0x1e8u) = (~0x1fu);
    return 0x20c94f4u;
}
