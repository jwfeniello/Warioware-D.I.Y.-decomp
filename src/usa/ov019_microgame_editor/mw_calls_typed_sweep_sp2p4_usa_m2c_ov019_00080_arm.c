/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWinConditionGroups ov019_021efc28_usa_m2c_sweep_sp2p4_byte
#define PlaySoundIfEnabled target_02005b84
#define LoadScreenSoundGroup target_0200604c
#define LoadPaletteFileForTarget target_02007f08
#define gPalettes target_021a0a6c
#define SetRomDirectory target_0200136c
#define AdvanceStepSequence target_02001c50
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define OpenWinConditionGroupList target_02202c3c
#define gSound target_020ca010
#define gMicrogameEditorFolder target_0220f170
#define str_GTCEB1_NCLR target_0220f31c
#define str_GTCEO1_NCLR target_0220f328
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

s32 SetRomDirectory();
s32 AdvanceStepSequence();
s32 PlaySoundIfEnabled();
s32 LoadScreenSoundGroup();
s32 LoadPaletteFileForTarget();
s32 JumpObjectMotionToForwardEnd();
s32 OpenWinConditionGroupList();
extern u8 gSound[];
extern u8 gPalettes[];
extern u8 gMicrogameEditorFolder[];  /* Menu/GTC */
extern u8 str_GTCEB1_NCLR[];  /* GTCEB1.NCLR */
extern u8 str_GTCEO1_NCLR[];  /* GTCEO1.NCLR */
s32 IsSaveFlag2ClearOrEditLocked();

/* Switches to the win-condition groups (EDITOR_WIN_GROUP) and opens their
 * panel, then LoadScreenSoundGroup(data_020ca010, 0x1F),
 * PlaySoundIfEnabled(sound29E8, 0x16F) when the scene is enabled, loads
 * backgrounds 0x34 and 0x18 and closes toolbar control 4 if it is open. */
void OpenWinConditionGroups(MicrogameEditor *editor) {
    editor->state.next = EDITOR_WIN_GROUP;
    AdvanceStepSequence(&editor->state, 0);
    OpenWinConditionGroupList(editor, 0);
    LoadScreenSoundGroup(gSound, 0x1F);
    if (IsSaveFlag2ClearOrEditLocked() != 0) {
        PlaySoundIfEnabled(editor->sound29E8, 0x16F);
    }
    SetRomDirectory(gMicrogameEditorFolder);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_GTCEB1_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x18, str_GTCEO1_NCLR, 0);
    JumpObjectMotionToForwardEnd(&editor->controls2AC8[TOOLBAR_WIN_CONDITIONS]);
}
