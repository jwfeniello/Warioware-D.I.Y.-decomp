/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShelfMedia main_0203d6e4_usa_m2c
#define ShowKeyboardRandomButton main_0203cd4c_usa_m2c
#define ReleaseKeyboardKey main_0203c1a4_usa_m2c
#define DestroySoundHandle target_02005b70
#define DoNothing_02009ec8 target_02009ec8
#define DestroyMemberAt20 target_0200cd04
#define SetControlVisibility target_0200ea20
#define DrawKeyboardKey target_0203c304
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DestroySoundHandle();
 DoNothing_02009ec8();
 DestroyMemberAt20();
 SetControlVisibility();
 DrawKeyboardKey();

s32 DestructShelfMedia(s32 arg0) {
    DoNothing_02009ec8(arg0 + 0xC8);
    DestroySoundHandle(arg0 + 0xC0);
    DestroyMemberAt20(arg0 + 0x24);
    return arg0;
}

void ShowKeyboardRandomButton(s32 arg0) {
    SetControlVisibility(arg0 + 0xAF10);
}

void ReleaseKeyboardKey(void *arg0, void *arg1) {
    DrawKeyboardKey(arg0, M2C_FIELD(arg1, u8 *, 0xBC), 0);
}

