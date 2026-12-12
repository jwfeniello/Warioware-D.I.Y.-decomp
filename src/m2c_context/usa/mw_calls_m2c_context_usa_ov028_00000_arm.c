/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBgScrollFromControlY ov028_021df478_usa_context
#define HandleTouchIfEnabled ov028_021df240_usa_context
#define gScreens target_020c94f4
#define GetAbsoluteY target_0200eeec
#define UpdateProfileSceneControls target_021df270
#define gKeyInput target_020c975c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 UpdateProfileSceneControls();
extern M2C_UNK gScreens;
extern M2C_UNK gKeyInput;
extern s32 GetAbsoluteY();

void SetBgScrollFromControlY(s32 arg0, s32 arg1) {
    M2C_FIELD(&gScreens, s32 *, 0x1F0) = (s32) (0 - GetAbsoluteY((void *) arg1));
    M2C_FIELD(&gScreens, s32 *, 0xC8) = (s32) (0 - (GetAbsoluteY((void *) arg1) - 0xC0));
}

void HandleTouchIfEnabled(void *arg0, s32 arg1) {
    if (((u32) (M2C_FIELD(arg1, u8 *, 0x20) << 0x1C) >> 0x1F) == 0) {
        return;
    }
    if (!(M2C_FIELD(&gKeyInput, s32 *, 4) & 1)) {
        return;
    }
    UpdateProfileSceneControls(arg0, (void *) arg1);
}

