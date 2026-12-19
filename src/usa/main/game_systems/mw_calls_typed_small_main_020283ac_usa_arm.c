/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepGameApp main_020283ac_usa_call
#define DrawGameAppSelf main_020283b0_usa_call
#define DeleteGameApp main_020283b4_usa_call
#define DestructGameApp main_020283d8_usa_call
#define DestructBootScene main_02028500_usa_call
#define DeleteBootScene main_0202851c_usa_call
#define DrawBootScene main_02028560_usa_call
#define GetSaveBlockOffset main_020285b4_usa_body
#define InitSaveDataAndClear main_0202874c_usa_call
#define SwapGameFigures main_02028b58_usa_body
#define CountEarnedMedals main_02028c68_usa_body
#define SetMakerSlotEntry main_0202a3dc_usa_body
#define GetMakerSlotEntry main_0202a3f0_usa_body
#define SetShelfSlotEntry main_0202a404_usa_body
#define GetShelfSlotEntry main_0202a41c_usa_body
#define SetJobSlotEntry main_0202a434_usa_body
#define GetJobSlotEntry main_0202a448_usa_body
#define SetSmallSlotEntry main_0202a460_usa_body
#define SetJobStatus main_0202a4c8_usa_body
#define GetJobStatus main_0202a4d8_usa_body
#define SetTechniqueStatus main_0202a4ec_usa_body
#define GetTechniqueStatus main_0202a4fc_usa_body
#define GetSlotTotalSales main_0202a510_usa_body
#define GetBuiltinTotalSales main_0202a528_usa_body
#define GetSlotSalesToday main_0202a540_usa_body
#define DestructCompositeInPlace target_02002090
#define gGameAppConstructionVtables target_020c0b80
#define gBootSceneBaseVtables target_020c0d58
#define OperatorDelete_02002878 target_02002878
#define InitializeSaveData target_0202862c
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/scene_manager.h"

extern void *const gGameAppConstructionVtables[];      /* the vtables CGameApp's base class is destroyed with */
extern void *const gBootSceneBaseVtables[];      /* the same for CBoot */

void DestructCompositeInPlace(void *object, void *const *baseVtables);
void OperatorDelete_02002878(void *object);
void InitializeSaveData(SaveRecord *save);

/* CGameApp's vtable slots 5 (the frame's work) and 9 (the draw): the app does
 * nothing of its own there; the scene manager in its update list does. */
void StepGameApp(void)
{
}

void DrawGameAppSelf(void)
{
}

/* CGameApp's deleting destructor and destructor. */
GameApp *DeleteGameApp(GameApp *app)
{
    DestructCompositeInPlace(app, gGameAppConstructionVtables);
    OperatorDelete_02002878(app);
    return app;
}

GameApp *DestructGameApp(GameApp *app)
{
    DestructCompositeInPlace(app, gGameAppConstructionVtables);
    return app;
}

/* The destructor and deleting destructor of CBoot, the scene the game starts
 * in (ConstructBootScene). */
SceneObjectBase *DestructBootScene(SceneObjectBase *scene)
{
    DestructCompositeInPlace(scene, gBootSceneBaseVtables);
    return scene;
}

SceneObjectBase *DeleteBootScene(SceneObjectBase *scene)
{
    DestructCompositeInPlace(scene, gBootSceneBaseVtables);
    OperatorDelete_02002878(scene);
    return scene;
}

/* CBoot's draw (vtable slot 9): the boot scene shows nothing. */
void DrawBootScene(void)
{
}

/* Where the cartridge's save memory keeps the creations: one area per kind,
 * with a block per id. */
#define SAVE_GAME_BLOCKS 0x120000
#define SAVE_GAME_BLOCK_SIZE 0x10000
#define SAVE_RECORD_BLOCKS 0x920000
#define SAVE_RECORD_BLOCK_SIZE 0x2000
#define SAVE_COMIC_BLOCKS 0xA20000
#define SAVE_COMIC_BLOCK_SIZE 0x3800

/* The offset in the save memory of creation `id` of a kind (enum SaveKind). */
int GetSaveBlockOffset(int kind, int id)
{
    switch (kind) {
    case SAVE_KIND_GAME:
        return id * SAVE_GAME_BLOCK_SIZE + SAVE_GAME_BLOCKS;
    case SAVE_KIND_RECORD:
        return id * SAVE_RECORD_BLOCK_SIZE + SAVE_RECORD_BLOCKS;
    case SAVE_KIND_COMIC:
        return id * SAVE_COMIC_BLOCK_SIZE + SAVE_COMIC_BLOCKS;
    default:
        return 0;
    }
}

/* Makes a new save record (InitializeSaveData) in which nothing has been
 * shipped yet. */
void InitSaveDataAndClear(SaveRecord *save)
{
    InitializeSaveData(save);
    save->creationsShipped.words[SAVE_KIND_GAME] = 0;
    save->creationsShipped.words[SAVE_KIND_RECORD] = 0;
    save->creationsShipped.words[SAVE_KIND_COMIC] = 0;
}

/* Swaps two scores or sales figures (SwapGroupSlots, when two games change
 * places on the shelf). */
void SwapGameFigures(u16 *a, u16 *b)
{
    u16 old = *a;

    *a = *b;
    *b = old;
}

/* Counts the medals earned, rewarded or not. RateShippedGame rates games
 * better from 60 and 80 of them on. */
int CountEarnedMedals(const SaveRecord *save)
{
    int count = 0;
    int i;

    for (i = 0; i < SAVE_MEDALS; ++i) {
        if (save->medalState[i] != 0) {
            ++count;
        }
    }
    return count;
}

/* The slots of the save record, each a u16 entry (save.h: id + 1 and SLOT_*
 * flags, 0 empty), by kind of creation. First the two slots a kind has in its
 * MakerMatic (groupPairSlots): write and read. */
void SetMakerSlotEntry(SaveRecord *save, int kind, int slot, u16 entry)
{
    save->groupPairSlots[kind][slot] = entry;
}

int GetMakerSlotEntry(const SaveRecord *save, int kind, int slot)
{
    return save->groupPairSlots[kind][slot];
}

/* The player's shelves, 90 slots and an extra one (groupSlots). */
void SetShelfSlotEntry(SaveRecord *save, int kind, int slot, u16 entry)
{
    save->groupSlots[kind][slot] = entry;
}

int GetShelfSlotEntry(const SaveRecord *save, int kind, int slot)
{
    return save->groupSlots[kind][slot];
}

/* The slot of a job's game (extraSlots; only games have them): write and read.
 * The company's job list shows the jobs with an entry as saved. */
void SetJobSlotEntry(SaveRecord *save, int kind, int job, u16 entry)
{
    if (kind == SAVE_KIND_GAME) {
        save->extraSlots[job] = entry;
    }
}

int GetJobSlotEntry(const SaveRecord *save, int kind, int job)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->extraSlots[job];
}

/* Writes one of the three small slots of a kind (their use is not known). */
void SetSmallSlotEntry(SaveRecord *save, int kind, int slot, u16 entry)
{
    save->smallSlots[kind][slot] = entry;
}

/* How far the player is with a job (ENTRY_LOCKED to ENTRY_COMPLETE). All jobs
 * are games; for another kind there is nothing to set and the answer is 0. */
void SetJobStatus(SaveRecord *save, int kind, int job, u8 status)
{
    if (kind == SAVE_KIND_GAME) {
        save->jobStatus[job] = status;
    }
}

int GetJobStatus(const SaveRecord *save, int kind, int job)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->jobStatus[job];
}

/* The same for the techniques of the Assembly Dojo. */
void SetTechniqueStatus(SaveRecord *save, int kind, int technique, u8 status)
{
    if (kind == SAVE_KIND_GAME) {
        save->techniqueStatus[technique] = status;
    }
}

int GetTechniqueStatus(const SaveRecord *save, int kind, int technique)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->techniqueStatus[technique];
}

/* The copies a game has sold in all: the game in a slot of the player's
 * shelves, or a built-in game. Only games are sold; 0 for another kind. */
int GetSlotTotalSales(const SaveRecord *save, int kind, int slot)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->totalSales[slot];
}

int GetBuiltinTotalSales(const SaveRecord *save, int kind, int game)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->totalSalesBuiltin[game];
}

/* The copies a game on the player's shelves sold today (the last day whose
 * sales were rolled). */
int GetSlotSalesToday(const SaveRecord *save, int kind, int slot)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->salesToday[slot];
}
