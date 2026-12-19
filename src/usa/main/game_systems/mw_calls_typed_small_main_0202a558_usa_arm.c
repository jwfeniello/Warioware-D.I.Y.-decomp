/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBuiltinSalesToday main_0202a558_usa_body
#define GetSlotSalesYesterday main_0202a570_usa_body
#define GetBuiltinSalesYesterday main_0202a588_usa_body
#define GetSlotSalesLastWeek main_0202a5e0_usa_body
#define GetBuiltinSalesLastWeek main_0202a5f8_usa_body
#define SetItemObtainedDay main_0202a688_usa_body
#define DestructSaveManager main_0202a7f8_usa_call
#define CopyCreationToWorkBuffer main_0202b244_usa_call
#define KeepSavedCreationCopy main_0202b26c_usa_call
#define FreeSavedCreationCopy main_0202b2c0_usa_call
#define UpdateSavedCreationCopy main_0202b2ec_usa_call
#define LoadCreationFile main_0202bcd0_usa_call
#define StartCreationLoad main_0202bff0_usa_call
#define FinishCreationLoad main_0202c1a4_usa_call
#define WriteSaveAndWait main_0202c25c_usa_call
#define StartClearFreeCreationBlock main_0202c4e0_usa_call
#define GetCreationSize main_0202d410_usa_body
#define ClearCreation main_0202d778_usa_call
#define CheckCreationHeaderStub main_0202d8d8_usa_call
#define SetCreationHeaderChecksum main_0202d8dc_usa_call
#define SetCreationBodyChecksum main_0202d914_usa_call
#define ClampRuleField main_0202dcec_usa_body
#define ClearGame main_0202e7c0_usa_call
#define StartGameBackground main_0202ea58_usa_call
#define WaitForDeviceWorker target_02007580
#define ValidateLoadedCreation target_0202d79c
#define MIi_CpuClearFast target_02095568
#define MIi_CpuCopyFast target_020955c4
#define StartCreationLoadFrom target_0202bef8
#define ByteChecksum target_0202d3e8
#define FS_CloseFile target_02098dc0
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define StartBackupClear target_02007188
#define RetryCardOperation target_020076b4
#define GetSaveBlockOffset target_020285b4
#define SwitchSaveCopy target_0202c2e8
#define StartSaveRecordWrite target_0202c364
#define InitGameSongPatterns target_020304f0
#define HasBackgroundPixels target_02030914
#define OS_JoinThread target_020933e0
#define FS_OpenFile target_02098d78
#define FS_WaitAsync target_02098dfc
#define FS_ReadFile target_02098f14
/* NAMES END */
#include "wwdiy/microgame.h"
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920      /* cartridge backup (save) device */
extern int gBackupDevice;

void *AllocWithFlags(unsigned int size, int flags);
void FreeHeapLocked(void *block);
void StartBackupClear(int *device, int offset, int size);
void WaitForDeviceWorker(int *device);
void RetryCardOperation(int *device);
int GetSaveBlockOffset(int kind, int id);
void target_0202b2c0();                    /* FreeSavedCreationCopy, below */
int StartCreationLoadFrom(SaveManager *manager, CreationHeader *creation, int kind, int source, int index,
                          SaveRecord *save);
void SwitchSaveCopy();
void StartSaveRecordWrite(SaveManager *manager);
int ByteChecksum(const void *data, unsigned int size);
int target_0202d410(int kind);             /* GetCreationSize, below */
void target_0202d778(void *creation, int kind);   /* ClearCreation, below */
void ValidateLoadedCreation(void *creation, int kind, void *scratch);
void InitGameSongPatterns(u8 *game);
int HasBackgroundPixels();
void OS_JoinThread(u8 *thread);
void MIi_CpuClearFast(unsigned int value, void *destination, unsigned int size);
void MIi_CpuCopyFast(const void *source, void *destination, unsigned int size);
int FS_OpenFile(u8 *file, const char *path);
void FS_CloseFile(u8 *file);
void FS_WaitAsync(u8 *file);
void FS_ReadFile(u8 *file, void *buffer, int size);

/* More sales figures of games, as GetSlotSalesToday (0 for another kind than
 * games): a built-in game today, */
int GetBuiltinSalesToday(const SaveRecord *save, int kind, int game)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->salesTodayBuiltin[game];
}

/* the day before, for a slot of the player's shelves and for a built-in game, */
int GetSlotSalesYesterday(const SaveRecord *save, int kind, int slot)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->salesYesterday[slot];
}

int GetBuiltinSalesYesterday(const SaveRecord *save, int kind, int game)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->salesYesterdayBuiltin[game];
}

/* and the last whole week. */
int GetSlotSalesLastWeek(const SaveRecord *save, int kind, int slot)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->salesLastWeek[slot];
}

int GetBuiltinSalesLastWeek(const SaveRecord *save, int kind, int game)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->salesLastWeekBuiltin[game];
}

/* Notes the day on which the player got a built-in item. */
void SetItemObtainedDay(SaveRecord *save, int kind, int item, u16 day)
{
    save->obtainedDay[kind][item] = day;
}

/* The save manager's destructor (registered by the static initialiser
 * 0x020b716c): frees the copy of the creation; the manager is still in its
 * register. */
SaveManager *DestructSaveManager(SaveManager *manager)
{
    target_0202b2c0();
    return manager;
}

/* Copies a creation into the second work buffer, the one the makers edit. */
void CopyCreationToWorkBuffer(SaveManager *manager, const CreationHeader *creation, int kind)
{
    int size = target_0202d410(kind);

    MIi_CpuCopyFast(creation, manager->workBuffers[1], size);
}

/* Keeps a copy of a creation whose editing begins, as it is in the save, to
 * see later whether it was changed (SaveManager.savedCopy). A copy already
 * there stays. */
void KeepSavedCreationCopy(SaveManager *manager, const CreationHeader *creation, int kind)
{
    if (manager->savedCopy == 0) {
        int size;

        manager->savedCopy = AllocWithFlags(GAME_SIZE, 0);   /* room for the largest kind */
        size = target_0202d410(kind);
        MIi_CpuCopyFast(creation, manager->savedCopy, size);
    }
}

/* Frees that copy. */
void FreeSavedCreationCopy(SaveManager *manager)
{
    if (manager->savedCopy != 0) {
        FreeHeapLocked(manager->savedCopy);
        manager->savedCopy = 0;
    }
}

/* Renews the copy after the creation was saved. */
void UpdateSavedCreationCopy(SaveManager *manager, const CreationHeader *creation, int kind)
{
    int size = target_0202d410(kind);

    MIi_CpuCopyFast(creation, manager->savedCopy, size);
}

/* Reads a creation from a file of the ROM at once and checks it; the buffer is
 * left empty when the file cannot be opened. */
void LoadCreationFile(SaveManager *manager, CreationHeader *creation, int kind, const char *path)
{
    int size;

    target_0202d778(creation, kind);
    size = target_0202d410(kind);
    if (FS_OpenFile(manager->file, path) != 0) {
        RetryCardOperation(&gBackupDevice);
        FS_ReadFile(manager->file, creation, size);
        FS_CloseFile(manager->file);
    }
    ValidateLoadedCreation(creation, kind, 0);
}

/* Starts loading a creation of the player's own save (StartCreationLoadFrom);
 * UpdateSaveLoad finishes it. Returns 0 when there is no valid one. */
int StartCreationLoad(SaveManager *manager, CreationHeader *creation, int kind, int source, int index)
{
    return StartCreationLoadFrom(manager, creation, kind, source, index, &manager->record);
}

/* Ends a load that is still going on, for a screen that closes: waits for the
 * file or the card and checks the creation, or waits for the worker thread
 * that is checking it. */
void FinishCreationLoad(SaveManager *manager, CreationHeader *creation)
{
    switch (manager->loadState) {
    case SAVE_LOAD_FILE:
        FS_WaitAsync(manager->file);
        FS_CloseFile(manager->file);
        ValidateLoadedCreation(creation, manager->loadKind, 0);
        manager->loadState = SAVE_LOAD_IDLE;
        break;
    case SAVE_LOAD_CARD:
        WaitForDeviceWorker(&gBackupDevice);
        ValidateLoadedCreation(creation, manager->loadKind, 0);
        manager->loadState = SAVE_LOAD_IDLE;
        break;
    case SAVE_LOAD_THREAD:
        OS_JoinThread(manager->thread);
        manager->loadState = SAVE_LOAD_IDLE;
        break;
    }
}

/* Saves the game: writes the save record over the older of its two copies on
 * the cartridge and waits until that is done. */
void WriteSaveAndWait(SaveManager *manager)
{
    SwitchSaveCopy();                      /* (manager), still in its register */
    WaitForDeviceWorker(&gBackupDevice);
    StartSaveRecordWrite(manager);
    WaitForDeviceWorker(&gBackupDevice);
}

/* Clears the free block that FindFreeCreationBlock found for a creation, on
 * the device thread; the creation is written there next. */
void StartClearFreeCreationBlock(SaveManager *manager, int kind)
{
    int id = manager->freeId;

    if (id != -1) {
        int offset = GetSaveBlockOffset(kind, (u8)id);
        int size = target_0202d410(kind);

        StartBackupClear(&gBackupDevice, offset, size);
    }
}

/* The size in bytes of a creation of a kind (enum SaveKind), header
 * included. */
int GetCreationSize(int kind)
{
    switch (kind) {
    case SAVE_KIND_GAME:
        return GAME_SIZE;
    case SAVE_KIND_RECORD:
        return 0x2000;
    case SAVE_KIND_COMIC:
        return 0x3800;
    default:
        return 0;
    }
}

/* Empties a creation, header and all. */
void ClearCreation(void *creation, int kind)
{
    int size = target_0202d410(kind);

    MIi_CpuClearFast(0, creation, size);
}

/* Called on every creation header that was read; probably a check or a
 * conversion that only development versions had. */
void CheckCreationHeaderStub(void)
{
}

/* Sets the checksum over a creation's header. The two checksums and
 * packedSize count as 0 in it. */
void SetCreationHeaderChecksum(CreationHeader *creation)
{
    unsigned int bodyChecksum = creation->bodyChecksum;
    unsigned int packedSize = creation->packedSize;

    creation->headerChecksum = 0;
    creation->bodyChecksum = 0;
    creation->packedSize = 0;
    creation->headerChecksum = ByteChecksum(creation, SAVE_HEADER_SIZE);
    creation->bodyChecksum = bodyChecksum;
    creation->packedSize = packedSize;
}

/* Sets the checksum over all that follows a creation's header. */
void SetCreationBodyChecksum(CreationHeader *creation)
{
    unsigned int headerChecksum = creation->headerChecksum;
    unsigned int packedSize = creation->packedSize;
    int size;

    creation->headerChecksum = 0;
    creation->bodyChecksum = 0;
    creation->packedSize = 0;
    size = target_0202d410(creation->kind);
    creation->bodyChecksum = ByteChecksum(creation + 1, size - SAVE_HEADER_SIZE);
    creation->headerChecksum = headerChecksum;
    creation->packedSize = packedSize;
}

/* `value` kept between `min` and `max`; the readers of the packed rules use it
 * on the kinds and modes they find. */
unsigned int ClampRuleField(unsigned int value, unsigned int min, unsigned int max)
{
    if (value < min) {
        value = min;
    }
    if (value > max) {
        value = max;
    }
    return value;
}

/* Makes the game in the buffer a blank one, with an empty song. */
void ClearGame(u8 *game)
{
    MIi_CpuClearFast(0, game, GAME_SIZE);
    InitGameSongPatterns(game);
}

/* Two pixels of the empty background's colour, 0xe, in every byte. */
#define BLANK_BACKGROUND_PIXELS 0xEEEEEEEE

/* Gives a game a blank background to paint on, when the paint screen opens.
 * Returns 0 and changes nothing when it already has one. */
int StartGameBackground(u8 *game)
{
    if (HasBackgroundPixels() != 0) {      /* (game), still in its register */
        return 0;
    }
    MIi_CpuClearFast(BLANK_BACKGROUND_PIXELS, game + GAME_BACKGROUND, GAME_BACKGROUND_WORDS * 4);
    game[GAME_NO_BACKGROUND] = 0;
    return 1;
}
