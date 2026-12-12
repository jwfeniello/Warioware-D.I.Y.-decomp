/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartEditorObjectMotionPreview ov019_021f908c_usa_m2c_sweep_sp2p4_natural_s
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define PlaceMicrogameObjectAndUpdate target_01ffd884
#define StartMicrogameBoundedMotion target_01ffd948
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef int s32;
#include "wwdiy/microgame_editor.h"

 PlaceMicrogameObjectAndUpdate();
 StartMicrogameBoundedMotion();
 SubmitMicrogameObjectPosition();
 SetControlVisibility();
s32 ReadRuleBits();
s32 ClampUnsigned_021e389c();

/* Starts the motion preview of the selected object on the rule display. In
 * states 9, 45 and 51 a 3-bit field of the action being edited (at bit 10,
 * 15 or 12) picks whether the object is placed with flag 1: the flag is set
 * when the field, clamped to 0-1, is 0. Nothing is shown unless
 * motionPreview is set. */
void StartEditorObjectMotionPreview(MicrogameEditor *editor) {
    s32 placeFlag;

    placeFlag = 0;
    switch (editor->state.current) {
    case 9:
        if (ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 10, 3), 0, 1) == 0) {
            placeFlag = 1;
        }
        break;
    case 45:
        if (ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 15, 3), 0, 1) == 0) {
            placeFlag = 1;
        }
        break;
    case 51:
        if (ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 12, 3), 0, 1) == 0) {
            placeFlag = 1;
        }
        break;
    }
    if (editor->motionPreview != 0) {
        SetControlVisibility(&editor->ruleDisplay.sprites[editor->object], 1U);
        editor->ruleDisplay.sprites[editor->object].padC = 0;
        PlaceMicrogameObjectAndUpdate(&editor->runtime, editor->object, editor->areaLeft, editor->areaTop, (s32) editor->areaRight, (s32) editor->areaBottom, placeFlag);
        StartMicrogameBoundedMotion(&editor->runtime, editor->object);
        SubmitMicrogameObjectPosition(&editor->runtime, editor->object, editor->previewSpeed, 0);
    }
}
