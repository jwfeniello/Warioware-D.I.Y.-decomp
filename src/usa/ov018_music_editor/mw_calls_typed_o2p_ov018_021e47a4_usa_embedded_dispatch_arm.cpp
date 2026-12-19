/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSoundEditorResources_021e47a4 ov018_021e47a4_usa_embedded_dispatch
#define FreeHeapLocked target_0200274c
#define ReleaseTilemapCells target_02008dec
#define gLid target_021a2b3c
#define gMessageBank target_021a2760
#define FreeMessageBank target_0200c390
#define gKeyInput target_020c975c
#define SetDefaultKeyRepeat target_02004f4c
#define StopMicInput target_02018384
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern u8 gLid[];
extern s32 gMessageBank;
extern u8 gKeyInput[];
extern "C" void FreeHeapLocked(int);
extern "C" void SetDefaultKeyRepeat(u8 *);
extern "C" void ReleaseTilemapCells(MusicImage *);
extern "C" void FreeMessageBank(s32 *, s32);
extern "C" void StopMicInput(u8 *);
extern "C" void DestroySceneWidgetResources(void);

/* LidState (wwdiy/scene_manager.h): its flags byte and blankOnClose. */
#define LID_FLAGS 5
#define LID_BLANK_ON_CLOSE 0x20

/* The scene's second base class, whose vtable is NoteEditor.vtable38. */
struct SceneBase38 {
    virtual int method0();
    virtual int method1();
    virtual int method2();
    virtual int method3();
    virtual int method4();
    virtual int method5();
    virtual int method6();
    virtual int method7();
    virtual int method8();
    virtual int releaseChildren();
};

/* Frees the note editor's resources: the scene widgets, the tile buffers of
 * images[0]-[2], the controls attached to the scene's control, the four
 * heap blocks, the mic input and message banks 0x12 and 0x13. Sets the
 * default key repeat and lets closing the lid put the game to sleep again
 * (the playback tab, SelectInstrumentPlaybackTab, makes it only turn the
 * screens off). */
extern "C" void ReleaseSoundEditorResources_021e47a4(NoteEditor *editor) {
    DestroySceneWidgetResources();
    ReleaseTilemapCells(&editor->images[0]);
    ReleaseTilemapCells(&editor->images[1]);
    ReleaseTilemapCells(&editor->images[2]);
    ((SceneBase38 *)&editor->vtable38)->releaseChildren();
    if (editor->paletteHandle != 0) {
        FreeHeapLocked(editor->paletteHandle);
        editor->paletteHandle = 0;
    }
    if (editor->textureHandle != 0) {
        FreeHeapLocked(editor->textureHandle);
        editor->textureHandle = 0;
    }
    if (editor->handles24D8[0] != 0) {
        FreeHeapLocked(editor->handles24D8[0]);
        editor->handles24D8[0] = 0;
    }
    if (editor->handles24D8[1] != 0) {
        FreeHeapLocked(editor->handles24D8[1]);
        editor->handles24D8[1] = 0;
    }
    SetDefaultKeyRepeat(gKeyInput);
    StopMicInput(editor->micInput);
    FreeMessageBank(&gMessageBank, 0x12);
    FreeMessageBank(&gMessageBank, 0x13);
    gLid[LID_FLAGS] = (u8)(gLid[LID_FLAGS] & ~LID_BLANK_ON_CLOSE);
}
