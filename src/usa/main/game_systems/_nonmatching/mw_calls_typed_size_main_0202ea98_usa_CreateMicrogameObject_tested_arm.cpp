/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateMicrogameObject main_0202ea98_usa_CreateMicrogameObject
#define WriteRuleBits target_0202d610
#define gMessageBank target_021a2760
#define IsObjectSlotUsed target_02030964
#define IsMicrogameObjectNameTaken target_0203187c
#define GetFreeObjectTileCount target_0203135c
#define Strlen_020ab40c target_020ab40c
#define GetMessageString target_0200c3cc
#define CopyNameWithCyclingSuffix target_02031964
/* NAMES END */
#include "wwdiy/saved_game_view.h"

#define MESSAGE_OBJECT_NAME 0x25 /* "OBJECT", the default object name */

/* The packed condition and action `i` of a rule (SavedRules). Written as one
 * byte sum each: through the structs the compiler shares the address
 * between the two loops. */
#define RULE_OFFSET(object, rule) (object) * GAME_RULES_PER_OBJECT + (rule) * GAME_RULE_SIZE
#define GAME_RULE_ACTIONS (GAME_RULES + MICROGAME_RULE_ITEMS * GAME_CONDITION_SIZE)
#define CONDITION_BITS(game, object, rule, i)                                                      \
    (((u8 *)(game) + GAME_RULES + RULE_OFFSET(object, rule)) + (i) * GAME_CONDITION_SIZE)
#define ACTION_BITS(game, object, rule, i)                                                         \
    ((u8 *)(game) + GAME_RULE_ACTIONS + RULE_OFFSET(object, rule) + (i) * GAME_ACTION_SIZE)

extern "C" {
extern char gMessageBank[];
int IsObjectSlotUsed(SavedGameView *, signed char object),
    IsMicrogameObjectNameTaken(SavedGameView *, char *name, int object);
unsigned GetFreeObjectTileCount(SavedGameView *), Strlen_020ab40c(const char *);
char *GetMessageString(void *, int);
void CopyNameWithCyclingSuffix(SavedGameView *, char *from, char *to, int addSuffix),
    WriteRuleBits(u8 *, unsigned bit, unsigned width, unsigned value);
}

/* Makes an empty object of size `size` (0-3) in the free slot `object`: named
 * "OBJECT" + a letter (the next free one), without rules or arts. Fails
 * (returns 0) when the slot is in use or the free art blocks do not hold
 * one frame of that size. */
extern "C" int CreateMicrogameObject(SavedGameView *game, int object, int size) {
    if (object < 0 || object >= MICROGAME_OBJECTS)
        return 0;
    u8 valid = size >= 0 && size < 4 ? 1 : 0;
    if (!(valid == 1))
        return 0;
    if (IsObjectSlotUsed(game, object))
        return 0;
    int side = size + 1;
    if (GetFreeObjectTileCount(game) < (u16)(side * side))
        return 0;
    SavedObjectView &record = game->objects[object];
    record.used = 1;
    record.size = size;
    CopyNameWithCyclingSuffix(game, GetMessageString(gMessageBank, MESSAGE_OBJECT_NAME),
                              record.name, 1);
    for (int i = 0; i < MICROGAME_OBJECTS; ++i) {
        if (!IsMicrogameObjectNameTaken(game, record.name, object))
            break;
        /* The suffix letter, reached from the record's start (+ 1, the
         * name's offset less one). */
        SavedObjectView *named = game->objects + object;
        ((u8 *)named)[Strlen_020ab40c(named->name) + 1]++;
    }
    for (int rule = 0; rule < MICROGAME_RULES; ++rule) {
        for (int i = 0; i < MICROGAME_RULE_ITEMS; ++i) {
            WriteRuleBits(CONDITION_BITS(game, object, rule, i), RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
            WriteRuleBits(CONDITION_BITS(game, object, rule, i), RULE_CONDITION_LOCK_BIT,
                          RULE_LOCK_WIDTH, RULE_LOCK_NONE);
        }
        for (int i = 0; i < MICROGAME_RULE_ITEMS; ++i) {
            u8 *action = ACTION_BITS(game, object, rule, i);
            WriteRuleBits(action, RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
            WriteRuleBits(action, RULE_ACTION_LOCK_BIT, RULE_LOCK_WIDTH, RULE_LOCK_NONE);
        }
    }
    for (int art = 0; art < MICROGAME_ARTS; ++art)
        record.arts[art].frameCount = 0;
    return 1;
}
