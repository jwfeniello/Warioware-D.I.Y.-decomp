/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReenterMakerMatic ov008_021ded40_usa_Function
#define gSound target_020ca010
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define LoadScreenSoundGroup target_0200604c
#define IsSaveFlag2Clear target_02039df4
#define PlayMusicOnce target_02005f30
#define gNoCallback target_020bfc00
#define IsCreationHeaderValid target_0202da58
#define LoadWholeCreation target_0202be60
#define SetMakerSlotEntry target_0202a3dc
#define AdoptMakerSlotCreations target_021e3578
#define gSaveWorkBuffer target_021a5d24
#define gMessageBank target_021a2760
#define SetUpMakerMaticScreen target_021df038
#define GetShelfSlotEntry target_0202a41c
#define ClearCreationHeader target_0202d760
#define PlaySoundEffect target_02005ba4
#define ShowMakerSlotScreen target_021e0e6c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define WriteSaveAndWait target_0202c25c
/* NAMES END */
#include "wwdiy/makermatic.h"
#include "wwdiy/save.h"
typedef int s32;

extern "C" {
/* gSaveManager.workBuffers[0]: a creation the shop hands back to be
 * imported (CreationHeader first). */
extern u8 gSaveWorkBuffer[];
extern SaveManager gSaveManager;
extern u8 gSound[];   /* probably the menu music player */
extern SaveManagerHigh gSaveManagerHigh;
extern u8 gMessageBank[];
/* gGameApp: see EnterSceneMode10WithDefaultRecord. */
extern u8 target_021a2cd4[];
extern SceneCallback gNoCallback;
s32 IsCreationHeaderValid(u8 *);
void LoadWholeCreation(SaveManager *, u8 *, s32, s32, s32);
void LoadScreenSoundGroup(u8 *, s32);
s32 IsSaveFlag2Clear(void);
void PlayMusicOnce(u8 *, s32);
void SetUpMakerMaticScreen(MakerMatic *);
s32 GetShelfSlotEntry(SaveManager *, s32, s32);
void SetMakerSlotEntry(SaveManager *, s32, s32, s32);
void ClearCreationHeader(u8 *);
void PlaySoundEffect(u8 *, s32);
void AdoptMakerSlotCreations(MakerMatic *);
void ShowMakerSlotScreen(MakerMatic *);
u8 *GetMessageString(u8 *, s32);
void SizePromptToText(MakerMatic *, BgLayer *, u8 *, s32, s32, s32, s32, s32);
void ShowPromptSingleA(MakerMatic *, SceneCallback, SceneCallback);
void WriteSaveAndWait(SaveManager *);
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
 * session flags at gGameApp are cleared. */
extern "C" void ReenterMakerMatic(MakerMatic *scene)
{
    s32 i;
    u8 *imported = gSaveWorkBuffer;
    if (IsCreationHeaderValid(imported) == 0) {
        for (i = 0; i < MAKERMATIC_SLOTS; i++)
            LoadWholeCreation(&gSaveManager, scene->slotData[i],
                                   gMakerMaticKind, MAKERMATIC_SAVE_GROUP, i);
    }
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME:
        LoadScreenSoundGroup(gSound, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_GAME);
        if (IsSaveFlag2Clear())
            PlayMusicOnce(gSound, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_GAME);
        break;
    case MAKERMATIC_KIND_RECORD:
        LoadScreenSoundGroup(gSound, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_RECORD);
        if (IsSaveFlag2Clear())
            PlayMusicOnce(gSound, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_RECORD);
        break;
    case MAKERMATIC_KIND_COMIC:
        LoadScreenSoundGroup(gSound, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_COMIC);
        if (IsSaveFlag2Clear())
            PlayMusicOnce(gSound, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_COMIC);
        break;
    }
    SetUpMakerMaticScreen(scene);
    s32 didImport = 0;
    if (IsCreationHeaderValid(imported) != 0) {
        SaveManager *manager = &gSaveManager;
        switch (HIGH_LOAD_SOURCE) {
        case IMPORT_FROM_SAVE: {
            s32 entry = GetShelfSlotEntry(manager, gMakerMaticKind, manager->loadIndex);
            SetMakerSlotEntry(manager, gMakerMaticKind, gMakerMaticSlot, entry);
            break;
        }
        case IMPORT_BUILTIN:
            SetMakerSlotEntry(manager, gMakerMaticKind, gMakerMaticSlot,
                                  (u16)((manager->loadIndex + 1) | SLOT_BUILTIN));
            break;
        }
        gSaveManagerHigh.dirty = 1;
        ClearCreationHeader(imported);
        for (i = 0; i < MAKERMATIC_SLOTS; i++)
            LoadWholeCreation(&gSaveManager, scene->slotData[i],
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
            WriteSaveAndWait(&gSaveManager);
    }
    target_021a2cd4[MAKER_SESSION_OPEN] = 0;
    *(s32 *)(target_021a2cd4 + MAKER_BREAK_FRAMES) = 0;
}
