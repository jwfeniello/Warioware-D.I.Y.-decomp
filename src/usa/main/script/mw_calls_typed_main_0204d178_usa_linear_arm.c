/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetGlobalState1 main_0204d178_usa_linear
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021cc9dc[];

void SetGlobalState1(void) {
    *(u32 *)(((u32)target_021cc9dc)) = 0;
    *(u32 *)((((u32)target_021cc9dc) + 0x4)) = 1;
}

