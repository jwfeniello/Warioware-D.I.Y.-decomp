/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteDtcmMagicValues main_020928a8_usa_angr
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;

extern char target_027e0000[];
extern char target_00000800[];

void WriteDtcmMagicValues(void)
{
    *(u32 *)((u32)target_027e0000 + 0x3f7c) = 4259010941u;
    *(u32 *)((u32)target_027e0000 + 0x3f80 - (u32)target_00000800) = 2079972699u;
}
