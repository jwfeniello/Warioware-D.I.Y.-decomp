/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReenterMakerMatic ov008_021ded40_usa_Function
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define CheckFileExistsWhenIdle target_0200604c
#define IsStorageFlag2Clear target_02039df4
#define StartScreenFadeOnce target_02005f30
#define gNoCallback target_020bfc00
#define IsValidArchiveHeader target_0202da58
#define LoadSaveRecordToBuffer target_0202be60
#define SetRecordSlotHalfword target_0202a3dc
#define AdoptMakerSlotCreations target_021e3578
#define gSaveWorkBuffer target_021a5d24
#define gMessageBank target_021a2760
#define SetUpMakerMaticScreen target_021df038
#define GetSaveRecordTableEntry target_0202a41c
#define ClearBuffer100 target_0202d760
#define PlaySoundEffect target_02005ba4
#define ShowMakerSlotScreen target_021e0e6c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define CommitSaveWithWorkerSync target_0202c25c
/* NAMES END */
#include "wwdiy/makermatic.h"
#include "wwdiy/save.h"
typedef int s32;

extern "C" {
/* gSaveManager.workBuffers[0]: a creation the shop hands back to be
 * imported (CreationHeader first). */
extern u8 gSaveWorkBuffer[];
extern SaveManager gSaveManager;
extern u8 target_020ca010[];   /* probably the menu music player */
extern SaveManagerHigh gSaveManagerHigh;
extern u8 gMessageBank[];
/* data_021a2cd4: see EnterSceneMode10WithDefaultRecord. */
extern u8 target_021a2cd4[];
extern SceneCallback gNoCallback;
s32 IsValidArchiveHeader(u8 *);
void LoadSaveRecordToBuffer(SaveManager *, u8 *, s32, s32, s32);
void CheckFileExistsWhenIdle(u8 *, s32);
s32 IsStorageFlag2Clear(void);
void StartScreenFadeOnce(u8 *, s32);
void SetUpMakerMaticScreen(MakerMatic *);
s32 GetSaveRecordTableEntry(SaveManager *, s32, s32);
void SetRecordSlotHalfword(SaveManager *, s32, s32, s32);
void ClearBuffer100(u8 *);
void PlaySoundEffect(u8 *, s32);
void AdoptMakerSlotCreations(MakerMatic *);
void ShowMakerSlotScreen(MakerMatic *);
u8 *GetMessageString(u8 *, s32);
void SizePromptToText(MakerMatic *, BgLayer *, u8 *, s32, s32, s32, s32, s32);
void ShowPromptSingleA(MakerMatic *, SceneCallback, SceneCallback);
void CommitSaveWithWorkerSync(SaveManager *);
}

/* SaveManager.loadSource, read through gSaveManagerHigh as the retail code
 * does (SaveManagerHigh of wwdiy/save.h does not name it yet). */
#define HIGH_LOAD_SOURCE     (*(s32 *)((u8 *)&gSaveManagerHigh + OFFSET_OF(SaveManager, loadSource) - SAVE_MANAGER_HIGH))

/* SaveManager.loadSource of the creation the shop handed back. */
#define IMPORT_FROM_SAVE 0     /* a saved creation: its slot entry is copied */
#define IMPORT_BUILTIN 1       /* a built-in one: SLOT_BUILTIN | id + 1 */
#define MAKER_SESSION_OPEN 0x1C
#define MAKER_BREAK_FRAMES 0x18

/* The scene's entry when the screen comes back from a maker or the shop:
 * loads the two slots of the kind, starts the slot screen's music and sets
 * the screen up. If the shop handed back a creation in workBuffers[0], it is
 * put in the chosen slot (the slot entry is set from the creation's
 * source), the save is marked dirty, the slots are loaded again and
 * "You imported a game!" is shown. Then the slots' creations are made this
 * save's (AdoptMakerSlotCreations), the slot screen opens, and the maker
 * session flags at data_021a2cd4 are cleared. */
extern "C" void ReenterMakerMatic(MakerMatic *scene)
{
    s32 i;
    u8 *imported = gSaveWorkBuffer;
    if (IsValidArchiveHeader(imported) == 0) {
        for (i = 0; i < MAKERMATIC_SLOTS; i++)
            LoadSaveRecordToBuffer(&gSaveManager, scene->slotData[i],
                                   gMakerMaticKind, MAKERMATIC_SAVE_GROUP, i);
    }
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME:
        CheckFileExistsWhenIdle(target_020ca010, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_GAME);
        if (IsStorageFlag2Clear())
            StartScreenFadeOnce(target_020ca010, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_GAME);
        break;
    case MAKERMATIC_KIND_RECORD:
        CheckFileExistsWhenIdle(target_020ca010, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_RECORD);
        if (IsStorageFlag2Clear())
            StartScreenFadeOnce(target_020ca010, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_RECORD);
        break;
    case MAKERMATIC_KIND_COMIC:
        CheckFileExistsWhenIdle(target_020ca010, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_COMIC);
        if (IsStorageFlag2Clear())
            StartScreenFadeOnce(target_020ca010, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_COMIC);
        break;
    }
    SetUpMakerMaticScreen(scene);
    s32 didImport = 0;
    if (IsValidArchiveHeader(imported) != 0) {
        SaveManager *manager = &gSaveManager;
        switch (HIGH_LOAD_SOURCE) {
        case IMPORT_FROM_SAVE: {
            s32 entry = GetSaveRecordTableEntry(manager, gMakerMaticKind, manager->loadIndex);
            SetRecordSlotHalfword(manager, gMakerMaticKind, gMakerMaticSlot, entry);
            break;
        }
        case IMPORT_BUILTIN:
            SetRecordSlotHalfword(manager, gMakerMaticKind, gMakerMaticSlot,
                                  (u16)((manager->loadIndex + 1) | SLOT_BUILTIN));
            break;
        }
        gSaveManagerHigh.dirty = 1;
        ClearBuffer100(imported);
        for (i = 0; i < MAKERMATIC_SLOTS; i++)
            LoadSaveRecordToBuffer(&gSaveManager, scene->slotData[i],
                                   gMakerMaticKind, MAKERMATIC_SAVE_GROUP, i);
        PlaySoundEffect(scene->sounds[0], MAKERMATIC_SOUND_STORED);
        didImport = 1;
    }
    AdoptMakerSlotCreations(scene);
    ShowMakerSlotScreen(scene);
    if (didImport) {
        u8 *text = GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_MSG_IMPORTED);
        SizePromptToText(scene, &scene->windowFrames[1], text, MAKERMATIC_PROMPT_WIDTH, 1,
                         MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, MAKERMATIC_PROMPT_ROW);
        ShowPromptSingleA(scene, gNoCallback, gNoCallback);
        if (gSaveManagerHigh.dirty != 0)
            CommitSaveWithWorkerSync(&gSaveManager);
    }
    target_021a2cd4[MAKER_SESSION_OPEN] = 0;
    *(s32 *)(target_021a2cd4 + MAKER_BREAK_FRAMES) = 0;
}
