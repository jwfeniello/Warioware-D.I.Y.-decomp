/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MY_MD5Init ov030_0222880c_usa
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

void ov030_02224f38_usa(void)
{
}

void ov030_0222505c_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u16 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 6u) = 0u;
}

u32 ov030_02225068_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg1 = arg0;
    *(volatile u16 *)(arg1 + 4u) = 1u;
    return 1u;
}

void MY_MD5Init(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)arg0 = 0x67452301u;
    *(volatile u32 *)(arg0 + 4u) = 0xefcdab89u;
    *(volatile u32 *)(arg0 + 8u) = 0x98badcfeu;
    *(volatile u32 *)(arg0 + 0xcu) = 0x10325476u;
}
