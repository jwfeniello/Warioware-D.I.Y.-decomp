/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectAnimationList ov012_021e5764_usa_context
#define ResetAnimationIfActive target_0200e460
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define ShowCreationObjectPreviewPrompt target_021e45a8
#define gSaveManagerHigh target_021cad24
#define CountObjectAnimations target_02031408
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ResetAnimationIfActive();
 CloseControlIfOpen();
 SetAnimationActive();
 ShowCreationObjectPreviewPrompt();
 target_021e4c38();
extern M2C_UNK gSaveManagerHigh;
extern s32 CountObjectAnimations();
extern s32 target_021a2c98;

void RefreshObjectAnimationList(s32 arg0) {
    if (CountObjectAnimations(M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB2C), target_021a2c98) >= 2) {
        target_021e4c38((void *) arg0);
        CloseControlIfOpen(arg0 + 0x8CE4);
        SetAnimationActive(arg0 + 0x8CE4, 1);
        ResetAnimationIfActive(arg0 + 0x8CE4);
        CloseControlIfOpen(arg0 + 0x8E54);
        SetAnimationActive(arg0 + 0x8E54, 1);
        ResetAnimationIfActive(arg0 + 0x8E54);
        return;
    }
    ShowCreationObjectPreviewPrompt((void *) arg0);
    CloseControlIfOpen(arg0 + 0x60EC);
    SetAnimationActive(arg0 + 0x60EC, 1);
    ResetAnimationIfActive(arg0 + 0x60EC);
    CloseControlIfOpen(arg0 + 0x625C);
    SetAnimationActive(arg0 + 0x625C, 1);
    ResetAnimationIfActive(arg0 + 0x625C);
}

