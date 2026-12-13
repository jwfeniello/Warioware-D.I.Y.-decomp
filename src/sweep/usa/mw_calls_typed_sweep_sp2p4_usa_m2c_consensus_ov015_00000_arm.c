/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructJobEditor ov015_021de788_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructJobEditorDeleting ov015_021de9a8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestructTilemap target_02008c44
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructMenuWidget target_0203aa6c
#define DestructTextPanel target_02046c20
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_020129c0 target_020129c0
#define DestructWidgetBase_02012a18 target_02012a18
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneBase target_0203553c
#define ReleaseJobEditorResources target_021dfa90
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/job_editor.h"

typedef int s32;
typedef int M2C_UNK;

M2C_UNK ** DestructWidgetList_02012908(void *);
M2C_UNK ** DestructMenuWidget(void *);
M2C_UNK ** DestructTextPanel(void *);
/* The vtables of the scene: the base-class table passed to the scene base,
 * and the scene's own tables for offset 0, its control (0x38) and its
 * second base class (0x21AA8). */
extern M2C_UNK target_021e316c;
extern M2C_UNK target_021e3398;
extern M2C_UNK target_021e33f8;
extern M2C_UNK target_021e3468;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_020129c0(void *);
s32 DestructWidgetBase_02012a18(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseJobEditorResources(void *);

/* The destructor of the job editor: releases the screen's resources, then
 * destroys the members in the reverse order of ConstructJobEditor and
 * the scene base last. */
void * DestructJobEditor(JobEditor *editor) {
    editor->base.vtable = &target_021e3398;
    editor->vtable21AA8 = &target_021e3468;
    editor->base.control.vtable = &target_021e33f8;
    ReleaseJobEditorResources(editor);
    DestructMenuWidget(&editor->titleEditor);
    DestructTextPanel(&editor->scriptPanel);
    DestroySoundHandle(editor->fade.sound);
    DestroyMemberAt20(editor->fade.motion);
    DestructWidget_0203a420(&editor->savingSprite);
    DestroyArray(editor->partButtons, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->partButtonList);
    DestroyArray(editor->titleTabWidgets, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->titleTabList);
    DestroyArray(editor->partWidgets, JOB_PART_WIDGETS, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->partList);
    DestroyArray(editor->labelWidgets, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->labelPanel);
    DestroyArray(editor->titleWidgets, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->titleList);
    DestroyArray(editor->widgets130F4, 4, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1301C);
    DestroyArray(editor->menuButtons, 4, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->menuList);
    DestroyArray(editor->tabs, JOB_TABS, sizeof(JobTabButton), DestructWidget_020129c0);
    DestructWidgetBase_02012a18(&editor->tabGroup);
    DestroySoundHandle(editor->sound);
    DestructTilemap(editor->partFrame);
    DestroyArray(editor->tabBackgrounds, JOB_TABS, 0x14, DestructTilemap);
    DestructTilemap(editor->deletePromptFrame);
    DestructTilemap(editor->promptFrame);
    DestructTilemap(editor->tilemap12534);
    DestructImageBuffer(&editor->partCanvas);
    DestructImageBuffer(&editor->messageBackground);
    DestructSceneBase(editor, &target_021e316c);
    return editor;
}

/* The deleting destructor: the same, then frees the scene. */
void * DestructJobEditorDeleting(JobEditor *editor) {
    editor->base.vtable = &target_021e3398;
    editor->vtable21AA8 = &target_021e3468;
    editor->base.control.vtable = &target_021e33f8;
    ReleaseJobEditorResources(editor);
    DestructMenuWidget(&editor->titleEditor);
    DestructTextPanel(&editor->scriptPanel);
    DestroySoundHandle(editor->fade.sound);
    DestroyMemberAt20(editor->fade.motion);
    DestructWidget_0203a420(&editor->savingSprite);
    DestroyArray(editor->partButtons, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->partButtonList);
    DestroyArray(editor->titleTabWidgets, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->titleTabList);
    DestroyArray(editor->partWidgets, JOB_PART_WIDGETS, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->partList);
    DestroyArray(editor->labelWidgets, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->labelPanel);
    DestroyArray(editor->titleWidgets, 2, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->titleList);
    DestroyArray(editor->widgets130F4, 4, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1301C);
    DestroyArray(editor->menuButtons, 4, sizeof(SceneSprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->menuList);
    DestroyArray(editor->tabs, JOB_TABS, sizeof(JobTabButton), DestructWidget_020129c0);
    DestructWidgetBase_02012a18(&editor->tabGroup);
    DestroySoundHandle(editor->sound);
    DestructTilemap(editor->partFrame);
    DestroyArray(editor->tabBackgrounds, JOB_TABS, 0x14, DestructTilemap);
    DestructTilemap(editor->deletePromptFrame);
    DestructTilemap(editor->promptFrame);
    DestructTilemap(editor->tilemap12534);
    DestructImageBuffer(&editor->partCanvas);
    DestructImageBuffer(&editor->messageBackground);
    DestructSceneBase(editor, &target_021e316c);
    OperatorDelete_02002878(editor);
    return editor;
}
