/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveMatchesMacAddress main_02028870_usa_call
#define IsShelfFull main_0202966c_usa_call
#define GetSlotWeeklySales main_0202a5a0_usa_call
#define GetBuiltinWeeklySales main_0202a5c0_usa_call
#define GetSlotBestScore main_0202a610_usa_call
#define GetSlotBestScores main_0202a630_usa_call
#define GetBuiltinBestScore main_0202a64c_usa_call
#define GetBuiltinBestScores main_0202a66c_usa_call
#define ConstructSaveManager main_0202a788_usa_call
#define StartSaveRecordWrite main_0202c364_usa_call
#define ByteChecksum main_0202d3e8_usa_call
#define IsSameCreation main_0202daa4_usa_call
#define CountRuleConditions main_0202dde8_usa_call
#define HasObjectLessonEntries main_0202e370_usa_call
#define MarkGamePartPainted main_0202ed64_usa_call
#define OS_GetMacAddress target_02094c8c
#define StartBackupWrite target_020074dc
#define ReadRuleBits target_0202d690
#define ClampRuleField target_0202dcec
#define RuleHasLessonEntries target_0202e3b4
#define IsGamePartPainted target_02030b08
#define DC_FlushRange target_02093e28
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920      /* cartridge backup (save) device */
extern int gBackupDevice;

void StartBackupWrite(int *device, int offset, const void *data, int size);
int target_0202d3e8(const void *data, unsigned int size);   /* ByteChecksum, below */
int ReadRuleBits(const u8 *data, int bit, int width);
int ClampRuleField(unsigned int value, unsigned int min, unsigned int max);
int RuleHasLessonEntries(const u8 *rules, int object, int rule);
int IsGamePartPainted();
void DC_FlushRange(void *start, unsigned int size);
void OS_GetMacAddress(u8 *address);

#define MAC_BYTES 6

/* Whether the save was last written on this console. */
int SaveMatchesMacAddress(const SaveRecord *save)
{
    int i;
    u8 mac[8];

    OS_GetMacAddress(mac);
    for (i = 0; i < MAC_BYTES; ++i) {
        if (mac[i] != save->lastMac[i]) {
            return 0;
        }
    }
    return 1;
}

#define SHELF_SLOTS 90

/* Whether all 90 places on the player's shelves of a kind are taken; the
 * company then has no room for what a lesson makes. */
int IsShelfFull(const SaveRecord *save, int kind)
{
    int slot;

    for (slot = 0; slot < SHELF_SLOTS; ++slot) {
        if (save->groupSlots[kind][slot] == 0) {
            return 0;
        }
    }
    return 1;
}

/* Figures of one game, for the shop and for the chart on the back of a case:
 * the copies sold in a week (0-11) since it came to the shelf, and its best
 * scores, of the game in a slot of the player's shelves and of a built-in
 * game. Only games have them: 0 for another kind. */
int GetSlotWeeklySales(const SaveRecord *save, int kind, int slot, int week)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->weeklySales[slot][week];
}

int GetBuiltinWeeklySales(const SaveRecord *save, int kind, int game, int week)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->weeklySalesBuiltin[game][week];
}

/* Best score number `rank` (0-2) of a game. */
int GetSlotBestScore(const SaveRecord *save, int kind, int slot, int rank)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->bestScores[slot][rank];
}

/* The three best scores of a game; the play screen writes a new one there. */
u16 *GetSlotBestScores(SaveRecord *save, int kind, int slot)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->bestScores[slot];
}

/* The same two for a built-in game. */
int GetBuiltinBestScore(const SaveRecord *save, int kind, int game, int rank)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->bestScoresBuiltin[game][rank];
}

u16 *GetBuiltinBestScores(SaveRecord *save, int kind, int game)
{
    if (kind != SAVE_KIND_GAME) {
        return 0;
    }
    return save->bestScoresBuiltin[game];
}

/* The save manager's constructor (called by the static initialiser
 * 0x020b716c): nothing loaded, no copy of a creation, nothing selected. */
SaveManager *ConstructSaveManager(SaveManager *manager)
{
    int kind;

    manager->copyIndex = 0;
    manager->dirty = 0;
    manager->loadKind = 0;
    manager->loadSource = 0;
    manager->loadIndex = 0;
    manager->loadState = SAVE_LOAD_IDLE;
    manager->newestVersion = 0;
    manager->writeKind = 0;
    manager->freeId = 0;
    manager->dayWentBack = 0;
    manager->savedLaterElsewhere = 0;
    manager->savedCopy = 0;
    manager->writeRecord = 0;
    for (kind = 0; kind < SAVE_KINDS; ++kind) {
        manager->pairSlot[kind] = 0;
        manager->unknown28b3c[kind] = 0;
        manager->selection[kind] = 0;
    }
    manager->unknown28b54 = 0;
    return manager;
}

#define EXTRA_SHELF_SLOT 90

/* Starts writing the save record over the copy on the cartridge that
 * SwitchSaveCopy chose: the extra slot of each shelf is emptied first, the
 * write counter goes up and the checksum, over the whole record with the
 * checksum itself as 0, is made anew. */
void StartSaveRecordWrite(SaveManager *manager)
{
    SaveRecord *save = &manager->record;
    int kind;

    for (kind = 0; kind < SAVE_KINDS; ++kind) {
        save->groupSlots[kind][EXTRA_SHELF_SLOT] = 0;
    }
    ++save->sequence;
    save->version = SAVE_VERSION;
    OS_GetMacAddress(save->lastMac);
    save->checksum = 0;                 /* the checksum */
    save->checksum = target_0202d3e8(save, SAVE_RECORD_SIZE);
    DC_FlushRange(save, SAVE_RECORD_SIZE);
    StartBackupWrite(&gBackupDevice, manager->copyIndex * SAVE_RECORD_SIZE, save, SAVE_RECORD_SIZE);
    manager->dirty = 0;
}

/* The sum of all bytes, the checksum of saves and creations. */
int ByteChecksum(const u8 *data, unsigned int size)
{
    int sum = 0;
    unsigned int i;

    for (i = 0; i < size; ++i) {
        sum += data[i];
    }
    return sum;
}

/* Whether two headers are of the same creation, judging by who made it and
 * when, its package number and the console it was shipped on. */
int IsSameCreation(const CreationHeader *a, const CreationHeader *b)
{
    int i;

    if (a->origin != b->origin) {
        return 0;
    }
    if (a->authorCreatedDay != b->authorCreatedDay) {
        return 0;
    }
    if (a->authorSaveId != b->authorSaveId) {
        return 0;
    }
    if (a->number != b->number) {
        return 0;
    }
    if (a->previewSeed != b->previewSeed) {
        return 0;
    }
    for (i = 0; i < 4; ++i) {
        if (a->deviceId[i] != b->deviceId[i]) {
            return 0;
        }
    }
    for (i = 0; i < SAVE_NAME_BYTES; ++i) {
        if (a->author[i] != b->author[i]) {
            return 0;
        }
    }
    for (i = 0; i < MAC_BYTES; ++i) {
        if (a->authorMac[i] != b->authorMac[i]) {
            return 0;
        }
    }
    return 1;
}

/* The number of conditions of a saved rule: the first empty one ends them. */
int CountRuleConditions(const SavedRule *rule)
{
    int i;

    for (i = 0; i < MICROGAME_RULE_ITEMS; ++i) {
        if (ClampRuleField(ReadRuleBits(rule->conditions[i].bits, RULE_KIND_BIT, RULE_KIND_WIDTH),
                                   CONDITION_NONE, CONDITION_OUTCOME) == CONDITION_NONE) {
            break;
        }
    }
    return i;
}

/* Whether any rule of an object has a condition or action that belongs to a
 * lesson. `rules` is the game's rule table (game + GAME_RULES). */
int HasObjectLessonEntries(const u8 *rules, int object)
{
    int rule;

    for (rule = 0; rule < MICROGAME_RULES; ++rule) {
        if (RuleHasLessonEntries(rules, object, rule) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Marks a part of a job's game as painted, when the job editor opens it for
 * the first time. Returns 0 when it already was. */
int MarkGamePartPainted(u8 *game, int part)
{
    if (IsGamePartPainted() != 0) {        /* (game, part), still in their registers */
        return 0;
    }
    (game + part)[GAME_PART_UNPAINTED] = 0;
    return 1;
}
