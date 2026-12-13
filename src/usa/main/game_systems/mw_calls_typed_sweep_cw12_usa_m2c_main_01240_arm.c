/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneRuntimeFieldsA main_020282f0_usa_m2c_sweep_cw12_natural
#define gCompanyDoor target_021a2b5c
#define gShipShowIntro target_020c0b54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gShipShowIntro;
extern M2C_UNK gCompanyDoor;

void ResetSceneRuntimeFieldsA(void) {
    M2C_FIELD(&gShipShowIntro, s32 *, 0x24) = 3;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x7C) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x24) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x74) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x28) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x6C) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 3) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 9) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x34) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x5C) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x54) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0x18) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xB8) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xD0) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xE0) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xFC) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x118) = 0;
}

