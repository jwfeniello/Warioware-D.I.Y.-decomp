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
