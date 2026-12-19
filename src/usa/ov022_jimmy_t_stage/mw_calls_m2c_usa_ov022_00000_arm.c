/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_OnCommand ov022_021e9bdc_usa_m2c
#define gScreens target_020c94f4
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetPrimarySceneFrame();
 SetSecondarySceneFrame();
extern M2C_UNK gScreens;

void JimmyTStage_OnCommand(void *arg0) {
    M2C_FIELD(&gScreens, s32 *, 0x6C) = 1;
    M2C_FIELD(&gScreens, s32 *, 0x194) = 1;
    SetPrimarySceneFrame(arg0, 0xA);
    SetSecondarySceneFrame(arg0, 0x42, 1, 0);
}

