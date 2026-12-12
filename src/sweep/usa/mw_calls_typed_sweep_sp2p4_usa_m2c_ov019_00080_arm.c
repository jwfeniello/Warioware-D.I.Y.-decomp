/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterEditorState40AndLoadGraphics ov019_021efc28_usa_m2c_sweep_sp2p4_byte
#define LoadBackgroundDefault target_02007f08
#define LoadTwoResources target_0200136c
#define AdvanceSequenceCounter target_02001c50
#define ApplySpriteIfEnabled target_02005b84
#define CheckFileExistsWhenIdle target_0200604c
#define CloseControlIfOpen target_0200e4a4
#define OpenEditorObjectSlotPanel target_02202c3c
#define IsSceneEnabled target_02039dbc
/* NAMES END */
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 LoadTwoResources();
 AdvanceSequenceCounter();
 ApplySpriteIfEnabled();
 CheckFileExistsWhenIdle();
 LoadBackgroundDefault();
 CloseControlIfOpen();
 OpenEditorObjectSlotPanel();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f31c;
extern M2C_UNK target_0220f328;
s32 IsSceneEnabled();

/* Switches to the win-condition groups (EDITOR_WIN_GROUP) and opens their
 * panel, then CheckFileExistsWhenIdle(data_020ca010, 0x1F),
 * ApplySpriteIfEnabled(sound29E8, 0x16F) when the scene is enabled, loads
 * backgrounds 0x34 and 0x18 and closes toolbar control 4 if it is open. */
void EnterEditorState40AndLoadGraphics(MicrogameEditor *editor) {
    editor->state.next = EDITOR_WIN_GROUP;
    AdvanceSequenceCounter(&editor->state, 0);
    OpenEditorObjectSlotPanel(editor, 0);
    CheckFileExistsWhenIdle(&target_020ca010, 0x1F);
    if (IsSceneEnabled() != 0) {
        ApplySpriteIfEnabled(editor->sound29E8, 0x16F);
    }
    LoadTwoResources(&target_0220f170);
    LoadBackgroundDefault(&target_021a0a6c, 0x34, &target_0220f31c, 0);
    LoadBackgroundDefault(&target_021a0a6c, 0x18, &target_0220f328, 0);
    CloseControlIfOpen(&editor->controls2AC8[4]);
}
