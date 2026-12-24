#include "wwdiy/saved_microgame.h"

#define MESSAGE_OBJECT_NAME 0x25 /* "OBJECT", the default object name */
#define OBJECT_SIZES 4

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
extern u8 gMessageBank[];
int IsObjectSlotUsed(SavedMicrogame *, int object),
    IsMicrogameObjectNameTaken(SavedMicrogame *, u8 *name, int object);
unsigned GetFreeObjectTileCount(SavedMicrogame *);
char *GetMessageString(void *, int);
void CopyNameWithCyclingSuffix(SavedMicrogame *, char *from, u8 *to, int addSuffix),
    WriteRuleBits(u8 *, unsigned bit, unsigned width, unsigned value);
}

static inline int IsObjectSize(int size) {
    int valid = 0;
    if (size < 0)
        return valid;
    if (size < OBJECT_SIZES)
        valid = 1;
    return valid;
}

/* Makes an empty object of size `size` (0-3) in the free slot `object`: named
 * "OBJECT" + a letter (the next free one), without rules or arts. Fails
 * (returns 0) when the slot is in use or the free art blocks do not hold
 * one frame of that size. */
extern "C" int CreateMicrogameObject(SavedMicrogame *game, int object, int size) {
    if (object < 0 || object >= MICROGAME_OBJECTS)
        return 0;
    if (!IsObjectSize(size))
        return 0;
    if (IsObjectSlotUsed(game, object))
        return 0;
    int side = size + 1;
    if (GetFreeObjectTileCount(game) < (u16)(side * side))
        return 0;
    SavedObject *record = &GAME_OBJECT(game, object);
    record->used = 1;
    record->size = size;
    CopyNameWithCyclingSuffix(game, GetMessageString(gMessageBank, MESSAGE_OBJECT_NAME),
                              record->name, 1);
    for (int i = 0; i < MICROGAME_OBJECTS; ++i) {
        if (!IsMicrogameObjectNameTaken(game, record->name, object))
            break;
        NextObjectNameLetter(GetRecord(game, object));
    }
    for (int rule = 0; rule < MICROGAME_RULES; ++rule) {
        for (int i = 0; i < MICROGAME_RULE_ITEMS; ++i) {
            WriteRuleBits(CONDITION_BITS(game, object, rule, i), RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
            WriteRuleBits(CONDITION_BITS(game, object, rule, i), RULE_CONDITION_LOCK_BIT,
                          RULE_LOCK_WIDTH, RULE_LOCK_NONE);
        }
        for (int i = 0; i < MICROGAME_RULE_ITEMS; ++i) {
            WriteRuleBits(ACTION_BITS(game, object, rule, i), RULE_KIND_BIT, RULE_KIND_WIDTH, 0);
            WriteRuleBits(ACTION_BITS(game, object, rule, i), RULE_ACTION_LOCK_BIT, RULE_LOCK_WIDTH,
                          RULE_LOCK_NONE);
        }
    }
    for (int art = 0; art < MICROGAME_ARTS; ++art)
        GAME_OBJECT(game, object).arts[art].frameCount = 0;
    return 1;
}
