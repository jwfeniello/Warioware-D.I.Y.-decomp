/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseJobEditorResources ov015_021dfa90_usa_embedded_dispatch
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeHeapLocked target_0200274c
#define FreeResourceSlot target_0200c390
#define ReleaseImageBuffer target_01ff8364
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseKeyboardSprites target_0203b2e8
/* NAMES END */
#include "wwdiy/job_editor.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u32 gMessageBank;
extern "C" void ReleaseImageBuffer(CanvasSurface *);
extern "C" void FreeHeapLocked(void);
extern "C" void ReleaseTileBuffer(u8 *);
extern "C" void FreeResourceSlot(s32 *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ReleaseKeyboardSprites(JobTitleEditor *);

/* The scene's control (SceneBase.control) seen through its vtable: slot 9
 * releases the controls attached to it. */
struct ControlTable { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int releaseChildren(); };

/* Releases what SetUpJobEditorScreens loaded: the scene base's
 * resources, the images and tilemaps, the controls attached to the scene's
 * control, the two sprite files, the title editor's buffers and the job
 * editor's message banks. */
extern "C" void ReleaseJobEditorResources(JobEditor *editor) {
    s32 i;

    DestroySceneWidgetResources();
    ReleaseImageBuffer(&editor->messageBackground);
    ReleaseTileBuffer(editor->tilemap12534);
    ReleaseTileBuffer(editor->promptFrame);
    ReleaseTileBuffer(editor->deletePromptFrame);
    i = 0;
    do {
        ReleaseTileBuffer(editor->tabBackgrounds[i]);
        i += 1;
    } while (i < JOB_TABS);
    ReleaseTileBuffer(editor->partFrame);
    ((ControlTable *)&editor->base.control)->releaseChildren();
    if (editor->sprites.files[0] != 0) {
        FreeHeapLocked();
        editor->sprites.files[0] = 0;
    }
    if (editor->sprites.files[1] != 0) {
        FreeHeapLocked();
        editor->sprites.files[1] = 0;
    }
    ReleaseKeyboardSprites(&editor->titleEditor);
    FreeResourceSlot((s32 *) &gMessageBank, JOB_MESSAGE_BANK);
    FreeResourceSlot((s32 *) &gMessageBank, JOB_HELP_BANK);
}
