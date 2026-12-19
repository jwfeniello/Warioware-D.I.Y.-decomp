typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

u32 ov030_0220fd04_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 2u;
    return 0x2252738u;
}

u32 ov030_0220fd18_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 4u;
    return 0x2252738u;
}

u32 ov030_0220fd2c_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 7u;
    return 0x2252738u;
}

u32 ov030_0220fd40_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 9u;
    return 0x2252738u;
}

u32 ov030_0220fd54_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 0xbu;
    return 0x2252738u;
}

void ov030_02215bb4_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(0x2252848u + 4u) = arg0;
    *(volatile u32 *)0x2252848u = arg1;
}

u32 ov030_022198dc_usa(void)
{
    *(volatile u32 *)(0x2252a08u + 0xcu) = 0u;
    return 0x2252a08u;
}

u32 ov030_0221a7bc_usa(void)
{
    *(volatile u32 *)(0x2252a08u + 0x10u) = 1u;
    return 0x2252a08u;
}

u32 ov030_0221a7d0_usa(void)
{
    *(volatile u32 *)(0x2252a08u + 0x10u) = 0u;
    return 0x2252a08u;
}

u32 ov030_0222def4_usa(void)
{
    *(volatile u8 *)(0x22556ccu + 1u) = 1u;
    return 0x22556ccu;
}
