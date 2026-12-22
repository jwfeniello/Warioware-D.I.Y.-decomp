#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
#include "wwdiy/decls/main_graphics.h"
extern "C" {
extern short gGraphicsLastTool, gGraphicsEditColor;
extern int gGraphicsColorPage, gJobEditorTab, gJobSelectedPart;
/* gSaveManager.selection[0]: the job chosen before this screen. */
extern int target_021cb86c;
/* gSaveManager.workBuffers[1]: the game being worked on. */
extern u8 gWorkCreation[];
extern SaveManager gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;
void FreeSavedCreationCopy(SaveManager *),
    KeepSavedCreationCopy(SaveManager *, u8 *, int),
    LoadWholeCreation(SaveManager *, u8 *, int, int, int),
    StartSceneBase(JobEditor *), SetJobStatus(SaveManager *, int, int, int),
    WriteSaveAndWait(SaveManager *), SetUpJobEditorScreens(JobEditor *),
    ShowJobEditorTab(JobEditor *);
unsigned GetJobStatus(SaveManager *, int, int);
int IsCreationHeaderValid(u8 *);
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
    FreeSavedCreationCopy(&gSaveManager);
    u8 *game = gWorkCreation;
    KeepSavedCreationCopy(&gSaveManager, game, 0);
    if (!IsCreationHeaderValid(game)) {
      /* gSaveManagerHigh + 0xb48: SaveManager.selection[0], the job. */
      LoadWholeCreation(&gSaveManager, game, SAVE_KIND_GAME, JOB_SAVE_GROUP,
                      *(int *)((u8 *)&gSaveManagerHigh + 0xb48));
      for (int part = 0; part < JOB_PARTS; ++part)
        gSaveManager.workBuffers[1][GAME_PART_FLAGS + part] = 1;
    }
  }
  StartSceneBase(editor);
  int *job = &target_021cb86c;
  if (GetJobStatus(&gSaveManager, 0, *job) <= 1) {
    SetJobStatus(&gSaveManager, 0, *job, 2);
    WriteSaveAndWait(&gSaveManager);
  }
  SetUpJobEditorScreens(editor);
  if (resume) {
    ShowJobEditorTab(editor);
    JumpObjectMotionToStart(&editor->widgets130F4[JOB_WIDGET_TAB_TITLE]);
  }
}
