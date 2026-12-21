#include "wwdiy/job_editor.h"


/* Old-style declarations (no prototypes), kept as the generated source had
 * them. */
int ConstructImageBuffer();
int ConstructTask();
int ConstructSoundPlayer();
int ConstructTilemap();
int DestructTilemap();
int ConstructDisplayContainerB();
int ConstructRadioButtonContainer();
int ConstructDisplayFade();
int InitTileLayer();
int ConstructSceneBase();
int ConstructSavingWindow();
int ConstructKeyboard();
int ConstructEventProc();
int __cxa_vec_ctor();
int ConstructSpriteB();
int ConstructDisplayButton();
int DestructSprite();
int DestructDisplayButton();
/* The vtables, as in DestructJobEditor. */
extern int target_021e316c;
extern int vtable_CGTBeit_021e3398;
extern int vtable_CGTBeit;
extern int vtable_CGTBeit_021e3468;

/* The constructor of the job editor (JobEditor): builds the scene base and
 * every member in layout order and clears the sprite files, the job and
 * the pointer phase. */
void * ConstructJobEditor(JobEditor *editor) {
    ConstructTask(&editor->vtable21AA8);
    ConstructSceneBase(editor, &target_021e316c);
    editor->base.vtable = &vtable_CGTBeit_021e3398;
    editor->vtable21AA8 = &vtable_CGTBeit_021e3468;
    editor->base.control.vtable = &vtable_CGTBeit;
    ConstructImageBuffer(&editor->messageBackground);
    ConstructImageBuffer(&editor->partCanvas);
    InitTileLayer(&editor->partCanvasView);
    ConstructTilemap(editor->tilemap12534);
    ConstructTilemap(editor->promptFrame);
    ConstructTilemap(editor->deletePromptFrame);
    __cxa_vec_ctor(editor->tabBackgrounds, JOB_TABS, 0x14, ConstructTilemap, DestructTilemap);
    ConstructTilemap(editor->partFrame);
    ConstructSoundPlayer(editor->sound);
    ConstructRadioButtonContainer(&editor->tabGroup);
    __cxa_vec_ctor(editor->tabs, JOB_TABS, sizeof(JobTabButton), ConstructDisplayButton, DestructDisplayButton);
    ConstructDisplayContainerB(&editor->menuList);
    __cxa_vec_ctor(editor->menuButtons, 4, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->list1301C);
    __cxa_vec_ctor(editor->widgets130F4, 4, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->titleList);
    __cxa_vec_ctor(editor->titleWidgets, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->labelPanel);
    __cxa_vec_ctor(editor->labelWidgets, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->partList);
    __cxa_vec_ctor(editor->partWidgets, JOB_PART_WIDGETS, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->titleTabList);
    __cxa_vec_ctor(editor->titleTabWidgets, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->partButtonList);
    __cxa_vec_ctor(editor->partButtons, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructSavingWindow(&editor->savingSprite);
    ConstructDisplayFade(&editor->fade);
    ConstructEventProc(&editor->scriptPanel);
    ConstructKeyboard(&editor->titleEditor);
    editor->sprites.files[0] = 0;
    editor->sprites.files[1] = 0;
    editor->sprites.cells = 0;
    editor->sprites.animations = 0;
    editor->job = 0;
    editor->pointerPhase = 0;
    return editor;
}
