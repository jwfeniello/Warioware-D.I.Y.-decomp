/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshAndMarkDirtyA ov012_021e68a4_usa_context
#define RestoreSaveDataBufferSlot0_021e6800 ov012_021e6800_usa_context
#define RefreshCapacityDigitsAndMarkDirty ov012_021e68d8_usa_context
#define ReloadSaveAndReturnToMenu ov012_021e6518_usa_context
#define CopyFromSaveDataBuffer target_0202b2ec
#define gSaveManager target_021a2d24
#define CancelPromptWindow target_020387d4
#define QuitMaker target_021e662c
#define DrawSelectedObjectName_021e7484 target_021e7484
#define ShowMakerObjectCost target_021e85ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_maker.h"

 CopyFromSaveDataBuffer();
 CancelPromptWindow();
 QuitMaker();
 DrawSelectedObjectName_021e7484();
 ShowMakerObjectCost();
extern M2C_UNK target_0219f010;  /* byte 0xD3: song preview playing */
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021b5d24;  /* gSaveManager.workBuffers[1] */
extern s32 gMakerArtItem;

/* Animation callback: for an object, redraws its name, then turns the
 * control's animation back on. */
void RefreshAndMarkDirtyA(MicrogameMaker *scene, MakerList *control) {
    if (gMakerArtItem == MAKER_ART_BACKGROUND) {
        return;
    }
    DrawSelectedObjectName_021e7484(scene);
    control->flags2C = (u8) ((control->flags2C & ~MAKER_ACTIVE) | MAKER_ACTIVE);
}

/* Hides the prompt and copies workBuffers[1] back from the save data
 * (CopyFromSaveDataBuffer, slot 0). */
void RestoreSaveDataBufferSlot0_021e6800(MicrogameMaker *scene) {
    CancelPromptWindow(scene);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    CopyFromSaveDataBuffer(&gSaveManager, &target_021b5d24, 0);
}

/* Animation callback: for an object, redraws the capacity digits, then
 * turns the control's animation back on. */
void RefreshCapacityDigitsAndMarkDirty(MicrogameMaker *scene, MakerList *control) {
    if (gMakerArtItem == MAKER_ART_BACKGROUND) {
        return;
    }
    ShowMakerObjectCost(scene);
    control->flags2C = (u8) ((control->flags2C & ~MAKER_ACTIVE) | MAKER_ACTIVE);
}

/* RestoreSaveDataBufferSlot0_021e6800, then QuitMaker. */
void ReloadSaveAndReturnToMenu(MicrogameMaker *scene) {
    CancelPromptWindow(scene);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    CopyFromSaveDataBuffer(&gSaveManager, &target_021b5d24, 0);
    QuitMaker(scene);
}
