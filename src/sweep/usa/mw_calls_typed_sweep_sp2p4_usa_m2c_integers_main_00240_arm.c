/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFromBuffer main_02007b0c_usa_m2c_integers_sweep_sp2p4_args_implicit
#define FreeHeapLocked target_0200274c
#define FindBlockPLTTAndInit target_02088554
#define CopyHalfwords target_020954f0
#define MemCopy32 target_020955c4
#define AllocDynamicBuffer target_02007994
#define AllocWithFlags target_02002730
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK FreeHeapLocked();
M2C_UNK FindBlockPLTTAndInit();
M2C_UNK CopyHalfwords();
M2C_UNK MemCopy32();
extern s32 AllocDynamicBuffer();
s32 AllocWithFlags();

u32 LoadPaletteFromBuffer(void *arg0, void *arg1, s32 arg2) {
    void *sp0;
    s32 temp_r0;
    s32 temp_r7_2;
    u32 temp_r7;

    temp_r7_2 = M2C_FIELD(arg1, s32 *, 8);
    temp_r0 = AllocWithFlags(temp_r7_2, 0);
    MemCopy32(arg1, temp_r0, temp_r7_2);
    sp0 = NULL;
    FindBlockPLTTAndInit(temp_r0, &sp0);
    temp_r7 = M2C_FIELD(sp0, u32 *, 8);
    if (M2C_FIELD(arg0, s32 *, 4) == 0) {
        AllocDynamicBuffer(arg0, temp_r7 >> 1);
    }
    CopyHalfwords(M2C_FIELD(sp0, s32 *, 0xC), M2C_FIELD(arg0, s32 *, 4) + arg2, temp_r7);
    if (temp_r0 != 0) {
        FreeHeapLocked(temp_r0);
    }
    return temp_r7;
}

