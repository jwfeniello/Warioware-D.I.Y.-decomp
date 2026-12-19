/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsDeliveryLeftward ov005_021fb094_usa_linear_expressions
#define gCenterDeliveries target_02203c80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u8 gCenterDeliveries[];

s32 IsDeliveryLeftward(void * arg0) {
    u32 value0;
    u8 value1;
    u8 value2;
    value0 = *(u32 *)((((u32)arg0) + 0x25fc));
    value1 = *(u8 *)((((u32)arg0) + 0x261d));
    value2 = *(u8 *)((((u32)gCenterDeliveries) + (value0 << 4)));
    return ((u32)(value2) != (u32)(value1));
}

