/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StoreObjectRule main_0202eca8_usa_typed_values
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define MemCopyAsm target_020956d8
/* NAMES END */
#include "wwdiy/microgame_engine.h"

typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
#define FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

/* The game seen as bytes up to the object order. */
struct GameOrderView {
    u8 bytes[GAME_OBJECT_ORDER];
    u8 order0;  /* GAME_OBJECT_ORDER[0], the front object */
};

s32 IsObjectSlotUsed(s32, s32);
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 CountActiveMicrogameObjects(s32);
void MemCopyAsm(SavedRule *source, u32 destination, u32 size);

/* Stores the packed rule `source` as rule `rule` of `object`, if the object
 * has art. When the object gets its start rule (rule 0) for the first time,
 * it goes to the front of the object order (GAME_OBJECT_ORDER). Returns 1
 * when stored. */
s32 StoreObjectRule(struct GameOrderView *game, s32 object, s32 rule, SavedRule *source) {
    s32 i;
    u8 *place;

    if ((object < 0) || (object >= MICROGAME_OBJECTS)) {
        return 0;
    }
    if (IsObjectSlotUsed((s32) game, object) == 0) {
        return 0;
    }
    if ((rule == 0) && (IsObjectRuleSlotUsed(game, object, 0) == 0)) {
        /* Move every placed object one place back. */
        i = CountActiveMicrogameObjects((s32) game) - 1;
        while (i >= 0) {
            place = &game->bytes[i];
            /* (void *)place: the u8 * sum compiles differently. */
            FIELD((((void *)place) + GAME_OBJECT_ORDER), s8 *, 1) = (s8) FIELD(place, s8 *, GAME_OBJECT_ORDER);
            i -= 1;
        }
        game->order0 = (u8) object;
    }
    /* Destination: the rule in the packed rules at GAME_RULES. */
    MemCopyAsm(source, (rule * GAME_RULE_SIZE) + ((object * GAME_RULES_PER_OBJECT) + (s32) (&game->bytes[GAME_RULES])), GAME_RULE_SIZE);
    return 1;
}
