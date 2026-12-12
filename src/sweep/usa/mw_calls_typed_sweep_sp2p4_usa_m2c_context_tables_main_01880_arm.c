/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuSlotWidthFromTable main_02042604_usa_m2c_context_tables_sweep_sp2p4_array0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020b80dc;

void SetMenuSlotWidthFromTable(s32 arg0, void *arg1, s32 arg2) {
    if (arg2 == 0) {
        return;
    }
    if ((s32) arg1 < 0) {
        return;
    }
    if ((s32) arg1 >= 6) {
        return;
    }
    M2C_FIELD(arg2, s16 *, 0x14) = (s16) *(s16 *)((u8 *)&target_020b80dc + (((s32) arg1 * 2)));
    M2C_FIELD(arg2, s16 *, 0x16) = 0x10;
}

