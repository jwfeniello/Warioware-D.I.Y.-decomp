/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGridCellTable ov007_021deea0_usa_m2c_callsite_sweep_sp2p4_byte
#define CallInitializeScenePromptControls target_0203566c_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void  CallInitializeScenePromptControls(s32, s32, s32, s32);
void target_021defec(void *);

void InitGridCellTable(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xF360) = 0;
    M2C_FIELD(arg0, s32 *, 0xF364) = 0;
    M2C_FIELD(arg0, s32 *, 0xF36C) = 0;
    M2C_FIELD(arg0, s32 *, 0xF370) = 1;
    M2C_FIELD(arg0, s32 *, 0xF378) = 0;
    M2C_FIELD(arg0, s32 *, 0xF37C) = 2;
    M2C_FIELD(arg0, s32 *, 0xF384) = 0;
    M2C_FIELD(arg0, s32 *, 0xF388) = 3;
    M2C_FIELD(arg0, s32 *, 0xF390) = 0;
    M2C_FIELD(arg0, s32 *, 0xF394) = 4;
    M2C_FIELD(arg0, s32 *, 0xF39C) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3A0) = 0;
    M2C_FIELD(arg0, s32 *, 0xF3A8) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3AC) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3B4) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3B8) = 2;
    M2C_FIELD(arg0, s32 *, 0xF3C0) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3C4) = 3;
    M2C_FIELD(arg0, s32 *, 0xF3CC) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3D0) = 4;
    CallInitializeScenePromptControls((s32) arg0, (s32) (((void *)arg0) + 0xF000), 4, 3);
    target_021defec(arg0);
}

