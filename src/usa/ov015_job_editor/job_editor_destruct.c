#include "wwdiy/job_editor.h"

typedef int s32;

s32 ** DestructDisplayContainer(void *);
s32 ** DestructKeyboard(void *);
s32 ** DestructEventProc(void *);
/* The vtables of the scene: the base-class table passed to the scene base,
 * and the scene's own tables for offset 0, its control (0x38) and its
 * second base class (0x21AA8). */
extern s32 target_021e316c;
extern s32 vtable_CGTBeit_021e3398;
extern s32 vtable_CGTBeit;
extern s32 vtable_CGTBeit_021e3468;
s32 DestructSoundPlayer(void *);
s32 DestructMotion(void *);
s32 DestructSprite(void *);
s32 DestructDisplayButton(void *);
s32 DestructRadioButtonContainer(void *);
s32 DestructSavingWindow(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, s32, s32, void *);
void ReleaseJobEditorResources(void *);

/* The destructor of the job editor: releases the screen's resources, then
 * destroys the members in the reverse order of ConstructJobEditor and
 * the scene base last. */
void * DestructJobEditor(JobEditor *editor) {
    editor->base.vtable = &vtable_CGTBeit_021e3398;
    editor->vtable21AA8 = &vtable_CGTBeit_021e3468;
    editor->base.control.vtable = &vtable_CGTBeit;
    ReleaseJobEditorResources(editor);
    DestructKeyboard(&editor->titleEditor);
    DestructEventProc(&editor->scriptPanel);
    DestructSoundPlayer(editor->fade.sound);
    DestructMotion(editor->fade.motion);
    DestructSavingWindow(&editor->savingSprite);
    __cxa_vec_cleanup(editor->partButtons, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->partButtonList);
    __cxa_vec_cleanup(editor->titleTabWidgets, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->titleTabList);
    __cxa_vec_cleanup(editor->partWidgets, JOB_PART_WIDGETS, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->partList);
    __cxa_vec_cleanup(editor->labelWidgets, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->labelPanel);
    __cxa_vec_cleanup(editor->titleWidgets, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->titleList);
    __cxa_vec_cleanup(editor->widgets130F4, 4, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->list1301C);
    __cxa_vec_cleanup(editor->menuButtons, 4, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->menuList);
    __cxa_vec_cleanup(editor->tabs, JOB_TABS, sizeof(JobTabButton), DestructDisplayButton);
    DestructRadioButtonContainer(&editor->tabGroup);
    DestructSoundPlayer(editor->sound);
    DestructTilemap(editor->partFrame);
    __cxa_vec_cleanup(editor->tabBackgrounds, JOB_TABS, 0x14, DestructTilemap);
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
    editor->base.vtable = &vtable_CGTBeit_021e3398;
    editor->vtable21AA8 = &vtable_CGTBeit_021e3468;
    editor->base.control.vtable = &vtable_CGTBeit;
    ReleaseJobEditorResources(editor);
    DestructKeyboard(&editor->titleEditor);
    DestructEventProc(&editor->scriptPanel);
    DestructSoundPlayer(editor->fade.sound);
    DestructMotion(editor->fade.motion);
    DestructSavingWindow(&editor->savingSprite);
    __cxa_vec_cleanup(editor->partButtons, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->partButtonList);
    __cxa_vec_cleanup(editor->titleTabWidgets, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->titleTabList);
    __cxa_vec_cleanup(editor->partWidgets, JOB_PART_WIDGETS, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->partList);
    __cxa_vec_cleanup(editor->labelWidgets, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->labelPanel);
    __cxa_vec_cleanup(editor->titleWidgets, 2, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->titleList);
    __cxa_vec_cleanup(editor->widgets130F4, 4, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->list1301C);
    __cxa_vec_cleanup(editor->menuButtons, 4, sizeof(SceneSprite), DestructSprite);
    DestructDisplayContainer(&editor->menuList);
    __cxa_vec_cleanup(editor->tabs, JOB_TABS, sizeof(JobTabButton), DestructDisplayButton);
    DestructRadioButtonContainer(&editor->tabGroup);
    DestructSoundPlayer(editor->sound);
    DestructTilemap(editor->partFrame);
    __cxa_vec_cleanup(editor->tabBackgrounds, JOB_TABS, 0x14, DestructTilemap);
    DestructTilemap(editor->deletePromptFrame);
    DestructTilemap(editor->promptFrame);
    DestructTilemap(editor->tilemap12534);
    DestructImageBuffer(&editor->partCanvas);
    DestructImageBuffer(&editor->messageBackground);
    DestructSceneBase(editor, &target_021e316c);
    OperatorDelete_02002878(editor);
    return editor;
}
