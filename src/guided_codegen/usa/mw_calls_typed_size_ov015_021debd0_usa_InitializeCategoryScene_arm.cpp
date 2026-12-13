/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeJobEditor ov015_021debd0_usa_InitializeCategoryScene
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditColor target_021a2b78
#define gGraphicsColorPage target_021a2bb4
#define FreeSaveDataBuffer target_0202b2c0
#define AllocAndLoadSceneBuffer target_0202b26c
#define LoadSaveRecordToBuffer target_0202be60
#define CallInitializeScenePromptControls target_0203566c
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define CommitSaveWithWorkerSync target_0202c25c
#define SetUpJobEditorScreens target_021dee74
#define ShowJobEditorTab target_021dfb9c
#define EnableButtonAndRefresh target_0200e47c
#define GetMenuSlotStatePrimary target_0202a4d8
#define IsValidArchiveHeader target_0202da58
/* NAMES END */
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
extern "C" {
extern short gGraphicsLastTool, gGraphicsEditColor;
extern int gGraphicsColorPage, gJobEditorTab, gJobSelectedPart;
/* gSaveManager.selection[0]: the job chosen before this screen. */
extern int target_021cb86c;
/* gSaveManager.workBuffers[1]: the game being worked on. */
extern u8 target_021b5d24[];
extern SaveManager gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;
void FreeSaveDataBuffer(SaveManager *), AllocAndLoadSceneBuffer(SaveManager *, u8 *, int),
    LoadSaveRecordToBuffer(SaveManager *, u8 *, int, int, int), CallInitializeScenePromptControls(JobEditor *),
    SetWidgetByteA6DIfPrimary(SaveManager *, int, int, int), CommitSaveWithWorkerSync(SaveManager *),
    SetUpJobEditorScreens(JobEditor *), ShowJobEditorTab(JobEditor *), EnableButtonAndRefresh(SceneSprite *);
unsigned GetMenuSlotStatePrimary(SaveManager *, int, int);
int IsValidArchiveHeader(u8 *);
}
/* The game's part flags: GAME_PART_UNPAINTED of wwdiy/microgame.h, 1 while a
 * part is unpainted. */
#define GAME_PART_FLAGS 0xF680

/* The scene's start. Unless the previous scene mode is JOB_MODE_28, it
 * resets the graphics editor's tool and colour, the tab and the chosen
 * part, and loads the chosen job into the work buffer; a job without a
 * valid game there is loaded from save group JOB_SAVE_GROUP with every
 * part unpainted. Then marks the job's menu entry as started (2) and sets
 * up the screens; in the JOB_MODE_28 case it also shows the tab again. */
extern "C" void InitializeJobEditor(JobEditor *editor) {
  int resume = 1;
  if (*(int *)((u8 *)editor->base.manager + JOB_MANAGER_MODE) != JOB_MODE_28) {
    gGraphicsLastTool = 1;
    resume = 0;
    gGraphicsEditColor = 0;
    gGraphicsColorPage = 0;
    gJobEditorTab = JOB_TAB_PARTS;
    gJobSelectedPart = JOB_NO_PART;
    FreeSaveDataBuffer(&gSaveManager);
    u8 *game = target_021b5d24;
    AllocAndLoadSceneBuffer(&gSaveManager, game, 0);
    if (!IsValidArchiveHeader(game)) {
      /* gSaveManagerHigh + 0xb48: SaveManager.selection[0], the job. */
      LoadSaveRecordToBuffer(&gSaveManager, game, SAVE_KIND_GAME, JOB_SAVE_GROUP,
                      *(int *)((u8 *)&gSaveManagerHigh + 0xb48));
      for (int part = 0; part < JOB_PARTS; ++part)
        gSaveManager.workBuffers[1][GAME_PART_FLAGS + part] = 1;
    }
  }
  CallInitializeScenePromptControls(editor);
  int *job = &target_021cb86c;
  if (GetMenuSlotStatePrimary(&gSaveManager, 0, *job) <= 1) {
    SetWidgetByteA6DIfPrimary(&gSaveManager, 0, *job, 2);
    CommitSaveWithWorkerSync(&gSaveManager);
  }
  SetUpJobEditorScreens(editor);
  if (resume) {
    ShowJobEditorTab(editor);
    EnableButtonAndRefresh(&editor->widgets130F4[JOB_WIDGET_TAB_TITLE]);
  }
}
