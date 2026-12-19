/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorInputMode1 ov019_022043bc_usa
#define SetEditorInputMode2 ov019_02204418_usa
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

u32 SetEditorInputMode1(void)
{
    *(volatile u32 *)(0x20c94f4u + 0xb4u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xb8u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xccu) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xd0u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0x14u) = 1u;
    *(volatile u32 *)(0x20c94f4u + 0x4cu) = 1u;
    return 0x20c94f4u;
}

u32 SetEditorInputMode2(void)
{
    *(volatile u32 *)(0x20c94f4u + 0xb4u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xb8u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xccu) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xd0u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0x14u) = 2u;
    *(volatile u32 *)(0x20c94f4u + 0x4cu) = 2u;
    return 0x20c94f4u;
}
