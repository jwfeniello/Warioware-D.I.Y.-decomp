/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupAndDrawResource ov002_021e8b3c_usa_m2c_abi_sweep_sp2p4_natural_s
#define GetDateTimeFields target_0200131c
#define DrawMenuEntryNumberSprites target_021e8bb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef s32 M2C_UNK;
#define NULL 0

M2C_UNK GetDateTimeFields();
void DrawMenuEntryNumberSprites();

void LookupAndDrawResource(void *arg0, u16 arg1, void *arg2, M2C_UNK *arg3) {
    void *sp14;
    void *sp10;
    void *spC;
    s32 sp8;

    if ((arg2 != NULL) && (arg3 != NULL)) {
        sp14 = NULL;
        sp8 = 0;
        sp10 = (void *)1;
        spC = (void *)1;
        GetDateTimeFields(arg1, &sp14, &sp10, &spC, &sp8);
        DrawMenuEntryNumberSprites(arg0, sp14, sp10, spC, arg2, arg3);
    }
}

