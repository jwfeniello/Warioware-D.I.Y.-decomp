/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCaseShippedDay main_02042cfc_usa_m2c_consensus_control_sweep_sp2p4_default_last_4
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define GetItemObtainedDay target_0202a6a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gSaveManagerHigh;
extern s32 gSaveManager;
u16 GetItemObtainedDay(M2C_UNK *, s32, s32);

u16 GetCaseShippedDay(void *arg0, void *arg1) {
    u8 temp_r2;

    temp_r2 = M2C_FIELD(arg1, u8 *, 0xA5);
    switch (temp_r2) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        return M2C_FIELD(arg1, u16 *, 0xEE);
    case 1:
        return GetItemObtainedDay(&gSaveManager, M2C_FIELD(arg0, s32 *, 0x1C8), M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB14));
    default:
        return M2C_FIELD(arg1, u16 *, 0xAC);
    }
}

