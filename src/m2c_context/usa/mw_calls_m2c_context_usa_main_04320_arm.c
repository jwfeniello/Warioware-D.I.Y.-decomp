/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartIrqBroadcastBuffer main_020a4998_usa_context
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
#define IsValidBufferConfig target_020a4928
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetIrqDisableBit();
extern M2C_UNK target_021dd620;
extern s32 DisableIrq();
extern s32 IsValidBufferConfig();

s32 StartIrqBroadcastBuffer(u32 arg0, s16 arg1) {
    s32 temp_r0;

    temp_r0 = DisableIrq();
    if (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u8 *, 0x50D) != 0) {
        SetIrqDisableBit(temp_r0);
        return 0;
    }
    if (IsValidBufferConfig(arg0, 8U, arg1) == 0) {
        SetIrqDisableBit(temp_r0);
        return 0;
    }
    M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s16 *, 0x10) = arg1;
    M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s16 *, 0x500) = (s16) arg0;
    M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s16 *, 0x502) = 8;
    SetIrqDisableBit(temp_r0);
    return 1;
}

