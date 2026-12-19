/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdFinishWork main_0204a69c_usa_Function
#define gSaveManager target_021a2d24
#define RestoreEditedRule target_021e0270
#define LoadSaveRecordSlot target_021ea050
#define GetItemStatus target_0202a48c
#define SetItemStatus target_0202a478
#define RestoreEditedWinConditions target_021e029c
#define LoadMicrogameArchiveEntry_021ea0c0 target_021ea0c0
#define GetLatestDate target_0202d3c4
#define gTypeInfoCGTCEditor target_020c27b0
#define gTypeInfoCGTHome target_020c2798
#define ScriptCmdFinishWork_data_020b8398 target_020b8398
#define CopyWorkGameRules target_021ea0a0
#define SetItemObtainedDay target_0202a688
#define gSaveRecord2000 target_021a4d24
#define gSaveManagerHigh target_021cad24
#define WriteSaveAndWait target_0202c25c
#define gJobDemoPictures target_020b83c8
#define gRandom target_01ffe200
#define gSaveFlags target_021a5850
#define gSaveWriteRecord target_021cb850
#define WriteCanvasToEditTarget target_021f51f4
#define LoadUpperScoreBackground target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define RestoreEditedRuleAction target_021e02bc
#define RestoreEditedObjectOrder target_021e0250
#define CopyMicrogameObjectData target_021ff720
#define GetLessonProgress target_0202a4b4
#define SetLessonProgress target_0202a4a0
#define SetJobStatus target_0202a4c8
#define CountShippedJobGame target_0202b3e8
#define FreeSavedCreationCopy target_0202b2c0
#define SaveCreationToSlotAndWait target_0202c288
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawScaledObjectFrame target_0202ce24
#define DrawCanvasIntoObjectFrame target_0202cf38
#define NextMicrogameRandomValue target_01ff8024
#define StampShippedGame target_020307fc
#define RefreshShopAfterScript target_021ed180
#define gWorkCreationCode target_021b5df3
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define ReadScriptU8 target_0204c6d4
#define gScriptOperands target_021cc99c
#define gTypeInfoCGTGEditor target_020c27f8
#define gTypeInfoCGTSEditor target_020c27c8
#define gTypeInfoCRTEditor target_020c2840
#define gTutorialScript target_021cc990
#define gTypeInfoCGTOEditor target_020c27e0
#define gTypeInfoCShop target_020c2828
/* NAMES END */
#include "wwdiy/canvas.h"
#include "wwdiy/graphics_editor.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/music_editor.h"
#include "wwdiy/save.h"
#include "wwdiy/script_commands.h"

/* gSaveManager.record.flags bits: the shop's demos that were seen. */
#define SAVE_FLAG_NAME_DEMO 0x2000
#define SAVE_FLAG_PLAY_DEMO 0x4000
#define SAVE_FLAG_JOB_DEMO 0x8000
/* Places in gSaveManager that the code addresses directly. */
#define SAVE_2000(field) (((u8 *)&gSaveRecord2000)[OFFSET_OF(SaveRecord, field) - SAVE_RECORD_2000])
#define SAVE_HIGH(type, field) (*(type *)(gSaveManagerHigh + OFFSET_OF(SaveManagerHigh, field)))
#define gLessonWorkCode gWorkCreationCode      /* CreationHeader.code of the second work buffer */
#define CODE_LETTERS 4
#define SHOP_ITEM_90 90                      /* a game after the five rows of 18 */
#define COMMIT_SAVE() \
  { \
    SAVE_HIGH(u8, dirty) = 1; \
    if (SAVE_HIGH(u8, dirty)) \
      WriteSaveAndWait(gSaveManager); \
  }

/* What the demo of the first job does, at ScriptCmdFinishWork_data_020b8398. */
struct JobPicture {                          /* a drawing put into the job's game */
  int object;                                /* -1 ends the list's use */
  int animation;
  int frame;
  short x, y;
};
#define JOB_PICTURES 9
struct JobDemo {
  u8 pad0[0x18];
  const signed char *code;                   /* 0x18 "wari", the package code of jobs */
};
struct JobPictures {
  u8 pad0[0x18];
  JobPicture pictures[JOB_PICTURES];         /* 0x18 */
};

extern "C" {
extern JobPictures gJobDemoPictures;
extern JobDemo ScriptCmdFinishWork_data_020b8398;
extern u8 gLessonWorkCode[], gSaveManager[], gRandom[];
extern u8 gSaveRecord2000[];
extern u8 gSaveManagerHigh[];                /* SaveManagerHigh; as bytes, the struct orders the code otherwise */
extern unsigned gSaveFlags;                  /* SaveRecord.flags */
extern void *gSaveWriteRecord;               /* SaveManager.writeRecord */

void WriteCanvasToEditTarget(GraphicsEditor *);
void LoadUpperScoreBackground(NoteEditor *), OpenScriptTextWindow(NoteEditor *, int show);
/* Each puts a part of the lesson's kept copy back: (editor, object, rule, action). */
void RestoreEditedRuleAction(MicrogameEditor *, int, int, int), RestoreEditedRule(MicrogameEditor *, int, int),
    RestoreEditedWinConditions(MicrogameEditor *), RestoreEditedObjectOrder(MicrogameEditor *);
void CopyMicrogameObjectData(void *objectEditor, int);
void LoadSaveRecordSlot(void *maker, int object), target_021ea080(void *maker), CopyWorkGameRules(void *maker),
    LoadMicrogameArchiveEntry_021ea0c0(void *maker, int, int), target_021ea0ec(void *maker);
int GetItemStatus(void *save, int kind, int item);
void SetItemStatus(void *save, int kind, int item, int status);
void SetItemObtainedDay(void *save, int kind, int item, int day);
int GetLessonProgress(void *save, int kind, int series);
void SetLessonProgress(void *save, int kind, int series, int progress);
void SetJobStatus(void *save, int, int job, int status);
void WriteSaveAndWait(void *save), CountShippedJobGame(void *save), FreeSavedCreationCopy(void *save);
void SaveCreationToSlotAndWait(void *save, int kind, int slot);
void ConstructImageBuffer(CanvasSurface *), DestructImageBuffer(CanvasSurface *);
void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles), FillCanvas(CanvasSurface *, int color);
void DrawScaledObjectFrame(void *game, CanvasSurface *, int, int, int, int, int, int, int, int);
void DrawCanvasIntoObjectFrame(void *game, CanvasSurface *, int object, int animation, int frame, int x, int y);
int GetLatestDate(void);
int NextMicrogameRandomValue(void *random);
void StampShippedGame(unsigned game, unsigned number, int seed, int day);
void RefreshShopAfterScript(void *shop);
}

#pragma always_inline on
/* dynamic_cast of the scene to one of the screens' classes; null for another. */
static inline void *CAST(void *scene, void *typeInfo)
{
    if (scene)
        scene = __dynamic_cast(scene, gTypeInfoCDisplayObject, typeInfo, DYNAMIC_CAST_NO_HINT);
    return scene;
}
#pragma always_inline off

/* Draft, not matching yet. SCRIPT_OP_FINISH_WORK: ends the player's work in a lesson.
 * The editor that is open writes the drawing back, the music editors take their
 * panels away, and what the player did not make is filled in from the copy kept by
 * ScriptCmdPrepareWork (the cases are the script files). The shop's demos also note
 * in the save that they are done and give the first items; with the operand set
 * the first game is stamped and shipped. Operand: [ship it]. */
extern "C" int ScriptCmdFinishWork(EventProc *proc)
{
    u8 ship;
    CanvasSurface canvas;
    void *screen;
    SaveRecord *save;
    int i;

    if (proc->waiting != 0)
        goto end;
    ship = 0;
    ReadScriptU8(proc, &ship, gScriptOperands);
    screen = CAST(proc->list.parent, gTypeInfoCGTGEditor);
    if (screen)
        WriteCanvasToEditTarget((GraphicsEditor *)screen);
    screen = CAST(proc->list.parent, gTypeInfoCGTSEditor);
    if (screen) {
        LoadUpperScoreBackground((NoteEditor *)screen);
        OpenScriptTextWindow((NoteEditor *)screen, 0);
    }
    screen = CAST(proc->list.parent, gTypeInfoCRTEditor);
    if (screen)
        ((ArrangementScene *)screen)->flags22458[0] = 0;

    switch (gTutorialScript.file) {
    case 4: /* TutG1_5 */
        screen = CAST(proc->list.parent, gTypeInfoCGTCEditor);
        if (screen) {
            RestoreEditedRuleAction((MicrogameEditor *)screen, 0, 1, 2);
            RestoreEditedWinConditions((MicrogameEditor *)screen);
        }
        break;
    case 7: /* TutG2_2 */
        screen = CAST(proc->list.parent, gTypeInfoCGTOEditor);
        if (screen)
            CopyMicrogameObjectData(screen, 1);
        break;
    case 10: /* TutG2_5 */
        screen = CAST(proc->list.parent, gTypeInfoCGTCEditor);
        if (screen) {
            RestoreEditedRule((MicrogameEditor *)screen, 0, 2);
            RestoreEditedRule((MicrogameEditor *)screen, 1, 0);
            RestoreEditedRule((MicrogameEditor *)screen, 1, 1);
            RestoreEditedObjectOrder((MicrogameEditor *)screen);
            RestoreEditedWinConditions((MicrogameEditor *)screen);
        }
        break;
    case 11: /* TutG2_6 */
        screen = CAST(proc->list.parent, gTypeInfoCGTCEditor);
        if (screen) {
            RestoreEditedRule((MicrogameEditor *)screen, 0, 2);
            RestoreEditedRule((MicrogameEditor *)screen, 1, 1);
            RestoreEditedWinConditions((MicrogameEditor *)screen);
        }
        break;
    case 12: /* TutG2_7 */
        screen = CAST(proc->list.parent, gTypeInfoCGTCEditor);
        if (screen)
            RestoreEditedRule((MicrogameEditor *)screen, 1, 1);
        break;
    case 15: /* TutG3_2 */
        screen = CAST(proc->list.parent, gTypeInfoCGTHome);
        if (screen) {
            LoadSaveRecordSlot(screen, 0);
            LoadSaveRecordSlot(screen, 1);
            LoadSaveRecordSlot(screen, 2);
            target_021ea080(screen);
            CopyWorkGameRules(screen);
        }
        break;
    case 16: /* TutG3_3 */
    case 17: /* TutG3_4 */
        screen = CAST(proc->list.parent, gTypeInfoCGTHome);
        if (screen) {
            LoadSaveRecordSlot(screen, 2);
            CopyWorkGameRules(screen);
        }
        break;
    case 18: /* TutG3_5 */
        screen = CAST(proc->list.parent, gTypeInfoCGTHome);
        if (screen) {
            LoadSaveRecordSlot(screen, 2);
            LoadMicrogameArchiveEntry_021ea0c0(screen, 0, 1);
            LoadMicrogameArchiveEntry_021ea0c0(screen, 2, 0);
            LoadMicrogameArchiveEntry_021ea0c0(screen, 2, 1);
            target_021ea0ec(screen);
        }
        break;
    case 19: /* TutG3_6 */
        screen = CAST(proc->list.parent, gTypeInfoCGTHome);
        if (screen)
            target_021ea0ec(screen);
        break;
    case 65: /* TutSDemoCName */
        save = (SaveRecord *)gSaveManager;
        if (SAVE_2000(stageState) == 0) {
            save->stageState[0] = 1;
            for (i = 0; i < SAVE_ITEM_ROW; i++) {
                if (!GetItemStatus(save, SAVE_KIND_GAME, i))
                    SetItemStatus(save, SAVE_KIND_GAME, i, ITEM_ARRIVED);
            }
            if (!GetItemStatus(save, SAVE_KIND_GAME, SHOP_ITEM_90))
                SetItemStatus(save, SAVE_KIND_GAME, SHOP_ITEM_90, ITEM_ARRIVED);
        }
        save->flags |= SAVE_FLAG_NAME_DEMO;
        COMMIT_SAVE()
        break;
    case 66: /* TutSDemoPlay */
        gSaveFlags |= SAVE_FLAG_PLAY_DEMO;
        COMMIT_SAVE()
        break;
    case 67: /* TutSDemoBeit, the demo of the first job */
        if (ship == 0) {
            u8 *list = (u8 *)&gJobDemoPictures;
            ConstructImageBuffer(&canvas);
            InitCanvasSurface(&canvas, 8, 8);
            FillCanvas(&canvas, 0);
            void **game = &gSaveWriteRecord;
            DrawScaledObjectFrame(*game, &canvas, 0, 0, 0, 0, 0, 64, 64, 1);
            for (int j = 0; j < JOB_PICTURES; j++) {
                JobPictures *shifted = (JobPictures *)(list + j * sizeof(JobPicture));
                if (shifted->pictures[0].object >= 0)
                    DrawCanvasIntoObjectFrame(*game, &canvas, shifted->pictures[0].object, shifted->pictures[0].animation,
                                    shifted->pictures[0].frame, shifted->pictures[0].x, shifted->pictures[0].y);
            }
            DestructImageBuffer(&canvas);
        } else {
            unsigned number, game;
            int seed;
            save = (SaveRecord *)gSaveManager;
            if (SAVE_2000(medalState) == 0)
                save->medalState[0] = 1;
            if (!GetItemStatus(save, SAVE_KIND_RECORD, 0)) {
                save->medalState[0] = 5;
                SetItemStatus(save, SAVE_KIND_RECORD, 0, ITEM_OBTAINED);
                SetItemObtainedDay(save, SAVE_KIND_RECORD, 0, GetLatestDate());
            }
            if (!GetItemStatus(save, SAVE_KIND_COMIC, 0)) {
                for (i = 0; i < SAVE_ITEM_ROWS * SAVE_ITEM_ROW; i += SAVE_ITEM_ROW) {
                    SetItemStatus(save, SAVE_KIND_COMIC, i, ITEM_OBTAINED);
                    SetItemObtainedDay(save, SAVE_KIND_COMIC, i, GetLatestDate());
                }
            }
            if (save->progressFlags[1] == 0)
                save->progressFlags[1] = 1;
            if (save->progressFlags[2] == 0)
                save->progressFlags[2] = 1;
            if (save->progressFlags[3] == 0)
                save->progressFlags[3] = 1;
            if (!GetLessonProgress(save, 0, 0))
                SetLessonProgress(save, 0, 0, 1);
            save->flags |= SAVE_FLAG_JOB_DEMO;
            number = save->jobsShipped.words[0];
            game = SAVE_HIGH(unsigned, writeRecord);
            seed = NextMicrogameRandomValue(gRandom);
            StampShippedGame(game, number, seed, GetLatestDate());
            {
                const signed char *code = ScriptCmdFinishWork_data_020b8398.code;
                u8 *workCode = gLessonWorkCode;
                for (i = 0; i < CODE_LETTERS; i++)
                    *workCode++ = code[i];
            }
            CountShippedJobGame(gSaveManager);
            SetJobStatus(gSaveManager, 0, 0, ENTRY_COMPLETE);
            SaveCreationToSlotAndWait(gSaveManager, 0, 0);
            COMMIT_SAVE()
            screen = CAST(proc->list.parent, gTypeInfoCShop);
            if (screen)
                RefreshShopAfterScript(screen);
        }
        break;
    }
    FreeSavedCreationCopy(gSaveManager);
end:
    return 0;
}
