/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_0225585c[];
extern u8 target_0225586c[];
extern void target_02245f6c(void);
extern void target_02245f80(void);

void ov030_022472b8_usa_linear_guards(void * arg0, void * arg1) {
    u32 value0;
    u32 value1;
    u32 value2;
    u32 value3;
    u32 value4;
    u32 value5;
    u32 value6;
    u32 value7;
    u32 value8;
    u32 value9;
    u32 value10;
    u32 value11;
    *(u32 *)(((u32)arg0)) = 0;
    *(u32 *)(((u32)arg1)) = 0;
    target_02245f6c();
    value0 = *(u32 *)(((u32)target_0225585c));
    if (((u32)(value0) != (u32)(0))) {
        if (((u32)((*(u32 *)(((*(u32 *)((value0 + 0xc))) + 0x14)))) != (u32)(0))) {
            *(u32 *)(((u32)arg0)) = (*(u32 *)(((*(u32 *)(((*(u32 *)((value0 + 0xc))) + 0x30))) + 0x4)));
            value6 = *(u32 *)(((u32)target_0225585c));
            value8 = *(u32 *)(((*(u32 *)((value6 + 0xc))) + 0x14));
            if (((u32)(value8) == (u32)(0xffffffffu))) {
            } else {
                value10 = *(u32 *)(((*(u32 *)((value6 + 0xc))) + 0x14));
            }
            *(u32 *)(((u32)arg1)) = (((u32)(value8) == (u32)(0xffffffffu)) ? 0 : value10);
        }
    } else {
        if (((u32)((*(u32 *)(((u32)target_0225586c)))) != (u32)(0))) {
        } else {
        }
    }
    target_02245f80();
    return;
}

