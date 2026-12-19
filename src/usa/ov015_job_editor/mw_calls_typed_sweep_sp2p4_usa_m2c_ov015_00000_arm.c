/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructJobEditor ov015_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructTask target_0200138c
#define ConstructSoundPlayer target_02005b54
#define DestructTilemap target_02008c44
#define ConstructRadioButtonContainer target_02011bc0
#define ConstructDisplayFade target_02011f90
#define InitTileLayer target_0201683c
#define ConstructSceneBase target_02035084
#define ConstructSavingWindow target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructEventProc target_02046ad8
#define ConstructDisplayButton target_02011b58
#define DestructDisplayButton target_020129c0
#define vtable_CGTBeit_021e3398 target_021e3398
#define vtable_CGTBeit target_021e33f8
#define vtable_CGTBeit_021e3468 target_021e3468
/* NAMES END */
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
int ConstructArrayElements();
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
    ConstructArrayElements(editor->tabBackgrounds, JOB_TABS, 0x14, ConstructTilemap, DestructTilemap);
    ConstructTilemap(editor->partFrame);
    ConstructSoundPlayer(editor->sound);
    ConstructRadioButtonContainer(&editor->tabGroup);
    ConstructArrayElements(editor->tabs, JOB_TABS, sizeof(JobTabButton), ConstructDisplayButton, DestructDisplayButton);
    ConstructDisplayContainerB(&editor->menuList);
    ConstructArrayElements(editor->menuButtons, 4, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->list1301C);
    ConstructArrayElements(editor->widgets130F4, 4, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->titleList);
    ConstructArrayElements(editor->titleWidgets, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->labelPanel);
    ConstructArrayElements(editor->labelWidgets, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->partList);
    ConstructArrayElements(editor->partWidgets, JOB_PART_WIDGETS, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->titleTabList);
    ConstructArrayElements(editor->titleTabWidgets, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&editor->partButtonList);
    ConstructArrayElements(editor->partButtons, 2, sizeof(SceneSprite), ConstructSpriteB, DestructSprite);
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
