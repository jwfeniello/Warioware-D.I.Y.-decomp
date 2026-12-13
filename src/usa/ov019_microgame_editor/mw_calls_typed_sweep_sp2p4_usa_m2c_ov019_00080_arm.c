/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWinConditionGroups ov019_021efc28_usa_m2c_sweep_sp2p4_byte
#define PlaySoundIfEnabled target_02005b84
#define CheckFileExistsWhenIdle target_0200604c
#define LoadBackgroundDefault target_02007f08
#define gPalettes target_021a0a6c
#define LoadTwoResources target_0200136c
#define AdvanceSequenceCounter target_02001c50
#define CloseControlIfOpen target_0200e4a4
#define OpenWinConditionGroupList target_02202c3c
#define gSound target_020ca010
#define IsSceneEnabled target_02039dbc
/* NAMES END */
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 LoadTwoResources();
 AdvanceSequenceCounter();
 PlaySoundIfEnabled();
 CheckFileExistsWhenIdle();
 LoadBackgroundDefault();
 CloseControlIfOpen();
 OpenWinConditionGroupList();
extern M2C_UNK gSound;
extern M2C_UNK gPalettes;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f31c;
extern M2C_UNK target_0220f328;
s32 IsSceneEnabled();

/* Switches to the win-condition groups (EDITOR_WIN_GROUP) and opens their
 * panel, then CheckFileExistsWhenIdle(data_020ca010, 0x1F),
 * PlaySoundIfEnabled(sound29E8, 0x16F) when the scene is enabled, loads
 * backgrounds 0x34 and 0x18 and closes toolbar control 4 if it is open. */
void OpenWinConditionGroups(MicrogameEditor *editor) {
    editor->state.next = EDITOR_WIN_GROUP;
    AdvanceSequenceCounter(&editor->state, 0);
    OpenWinConditionGroupList(editor, 0);
    CheckFileExistsWhenIdle(&gSound, 0x1F);
    if (IsSceneEnabled() != 0) {
        PlaySoundIfEnabled(editor->sound29E8, 0x16F);
    }
    LoadTwoResources(&target_0220f170);
    LoadBackgroundDefault(&gPalettes, 0x34, &target_0220f31c, 0);
    LoadBackgroundDefault(&gPalettes, 0x18, &target_0220f328, 0);
    CloseControlIfOpen(&editor->controls2AC8[4]);
}
