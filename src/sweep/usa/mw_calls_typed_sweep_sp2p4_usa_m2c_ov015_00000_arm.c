/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructJobEditor ov015_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructTilemap target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define InitSoundHandle target_02005b54
#define DestructTilemap target_02008c44
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define ConstructSceneBase target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructEventProc target_02046ad8
#define ConstructDerivedObject target_02011b58
#define DestructWidget_020129c0 target_020129c0
/* NAMES END */
#include "wwdiy/job_editor.h"

typedef int M2C_UNK;

/* Old-style declarations (no prototypes), kept as the generated source had
 * them. */
 ConstructImageBuffer();
 ConstructResourceHandle();
 InitSoundHandle();
 ConstructTilemap();
 DestructTilemap();
 ConstructMenuControlBaseB();
 InitCallbackWidget();
 ConstructListControl();
 InitWidgetArray();
 ConstructSceneBase();
 ConstructPromptSprite();
 ConstructKeyboard();
 ConstructEventProc();
 ConstructArrayElements();
M2C_UNK ConstructWidgetList_02011758();
M2C_UNK ConstructDerivedObject();
M2C_UNK DestructWidget_02012898();
M2C_UNK DestructWidget_020129c0();
/* The vtables, as in DestructJobEditor. */
extern M2C_UNK target_021e316c;
extern M2C_UNK target_021e3398;
extern M2C_UNK target_021e33f8;
extern M2C_UNK target_021e3468;

/* The constructor of the job editor (JobEditor): builds the scene base and
 * every member in layout order and clears the sprite files, the job and
 * the pointer phase. */
void * ConstructJobEditor(JobEditor *editor) {
    ConstructResourceHandle(&editor->vtable21AA8);
    ConstructSceneBase(editor, &target_021e316c);
    editor->base.vtable = &target_021e3398;
    editor->vtable21AA8 = &target_021e3468;
    editor->base.control.vtable = &target_021e33f8;
    ConstructImageBuffer(&editor->messageBackground);
    ConstructImageBuffer(&editor->partCanvas);
    InitWidgetArray(&editor->partCanvasView);
    ConstructTilemap(editor->tilemap12534);
    ConstructTilemap(editor->promptFrame);
    ConstructTilemap(editor->deletePromptFrame);
    ConstructArrayElements(editor->tabBackgrounds, JOB_TABS, 0x14, ConstructTilemap, DestructTilemap);
    ConstructTilemap(editor->partFrame);
    InitSoundHandle(editor->sound);
    InitCallbackWidget(&editor->tabGroup);
    ConstructArrayElements(editor->tabs, JOB_TABS, sizeof(JobTabButton), ConstructDerivedObject, DestructWidget_020129c0);
    ConstructMenuControlBaseB(&editor->menuList);
    ConstructArrayElements(editor->menuButtons, 4, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->list1301C);
    ConstructArrayElements(editor->widgets130F4, 4, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->titleList);
    ConstructArrayElements(editor->titleWidgets, 2, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->labelPanel);
    ConstructArrayElements(editor->labelWidgets, 2, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->partList);
    ConstructArrayElements(editor->partWidgets, JOB_PART_WIDGETS, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->titleTabList);
    ConstructArrayElements(editor->titleTabWidgets, 2, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&editor->partButtonList);
    ConstructArrayElements(editor->partButtons, 2, sizeof(SceneSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructPromptSprite(&editor->savingSprite);
    ConstructListControl(&editor->fade);
    ConstructEventProc(&editor->scriptPanel);
    ConstructKeyboard(&editor->titleEditor);
    editor->sprites.files[0] = 0;
    editor->sprites.files[1] = 0;
    editor->sprites.palette = 0;
    editor->sprites.characters = 0;
    editor->job = 0;
    editor->pointerPhase = 0;
    return editor;
}
