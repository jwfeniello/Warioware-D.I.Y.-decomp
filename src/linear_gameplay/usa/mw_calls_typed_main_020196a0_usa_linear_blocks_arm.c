/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyChannelRecord main_020196a0_usa_linear_blocks
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct { u32 words[3]; } GameWords3;

void * CopyChannelRecord(void * arg0, void * arg1) {
    u8 value0 = *(u8 *)(((u32)arg1));
    *(u8 *)(((u32)arg0)) = value0;
    GameWords3 value1 = *(GameWords3 *)((((u32)arg1) + 0x4));
    *(GameWords3 *)((((u32)arg0) + 0x4)) = value1;
    u8 value2 = *(u8 *)((((u32)arg1) + 0x10));
    *(u8 *)((((u32)arg0) + 0x10)) = value2;
    u16 value3 = *(u16 *)((((u32)arg1) + 0x12));
    *(u16 *)((((u32)arg0) + 0x12)) = value3;
    u16 value4 = *(u16 *)((((u32)arg1) + 0x14));
    *(u16 *)((((u32)arg0) + 0x14)) = value4;
    return (void *)(((u32)arg0));
}

