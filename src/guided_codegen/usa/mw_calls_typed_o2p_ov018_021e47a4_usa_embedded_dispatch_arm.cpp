/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSoundEditorResources_021e47a4 ov018_021e47a4_usa_embedded_dispatch
#define FreeHeapLocked target_0200274c
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define gKeyInput target_020c975c
#define FreeResourceSlot target_0200c390
#define SetDefaultParams target_02004f4c
#define OpenFileOrPanic target_02018384
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern u8 target_021a2b3c[];
extern s32 gMessageBank;
extern u8 gKeyInput[];
extern "C" void FreeHeapLocked(int);
extern "C" void SetDefaultParams(u8 *);
extern "C" void ReleaseTileBuffer(MusicImage *);
extern "C" void FreeResourceSlot(s32 *, s32);
extern "C" void OpenFileOrPanic(u8 *);
extern "C" void DestroySceneWidgetResources(void);

/* The scene's second base class, whose vtable is NoteEditor.vtable38. */
struct SceneBase38 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };

/* Frees the note editor's resources: the scene widgets, the tile buffers of
 * images[0]-[2], the base object at 0x38 (virtual function 9), the four
 * heap blocks, the mic input file and message banks 0x12 and 0x13; resets
 * gKeyInput and clears bit 5 of byte 5 of target_021a2b3c. */
extern "C" void ReleaseSoundEditorResources_021e47a4(NoteEditor *editor) {
    DestroySceneWidgetResources();
    ReleaseTileBuffer(&editor->images[0]);
    ReleaseTileBuffer(&editor->images[1]);
    ReleaseTileBuffer(&editor->images[2]);
    ((SceneBase38 *)&editor->vtable38)->method9();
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
    SetDefaultParams(gKeyInput);
    OpenFileOrPanic(editor->micInput);
    FreeResourceSlot(&gMessageBank, 0x12);
    FreeResourceSlot(&gMessageBank, 0x13);
    target_021a2b3c[5] = (u8) (target_021a2b3c[5] & ~0x20);
}
