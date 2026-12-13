/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned short u16;

extern void * target_0220c9b8(u32);

void ov030_0220e088_usa_linear_expressions(u32 arg0) {
    void * result0;
    result0 = target_0220c9b8(0x10u);
    *(u16 *)((((u32)result0) + 0xd16)) = ((*(u16 *)((((u32)result0) + 0xd16))) | (1 << ((((u32)(arg0) > (u32)(0xdu)) ? 0xdu : arg0) - 0x1)));
    return;
}

