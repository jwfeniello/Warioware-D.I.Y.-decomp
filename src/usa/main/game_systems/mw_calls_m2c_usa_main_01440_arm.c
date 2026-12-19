/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearAllObjectRules main_0203064c_usa_m2c
#define HasObjectAnimationFrames main_0203099c_usa_m2c
#define CopyGameRules main_0202fec0_usa_m2c
#define IsMicrogameObjectInUse main_02030d0c_usa_m2c
#define RemoveWinCondition main_02030784_usa_m2c
#define IsObjectUsedInRules main_02030d4c_usa_m2c
#define RemoveRuleActionChecked main_020306b0_usa_m2c
#define IsGamePartPainted main_02030b08_usa_m2c
#define IsWinConditionGroupUsed main_02030ad8_usa_m2c
#define IsObjectSlotUsed main_02030964_usa_m2c
#define CopyGameSong main_0202fe9c_usa_m2c
#define CopyGameWinConditions main_0202fee4_usa_m2c
#define MIi_CpuCopyFast target_020955c4
#define IsMicrogameObjectReferenced target_0202df5c
#define RemoveRuleAction target_0202dd00
#define ShiftOutWinCondition target_0202dee0
#define ClearObjectRule target_02030520
#define ReadRuleBits target_0202d690
#define IsObjectInWinConditions target_02030d60
#define GetObjectArtFrameCount target_02031458
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void RemoveRuleAction();
void ShiftOutWinCondition();
int IsMicrogameObjectReferenced();
void ClearObjectRule();
void MIi_CpuCopyFast();
int ReadRuleBits();
int target_02030964();                     /* IsObjectSlotUsed, below */
int IsObjectInWinConditions();
int GetObjectArtFrameCount();

#define SAVED_RULES(game) ((SavedRules *)((game) + GAME_RULES))
/* From the rules to the editing statistics: the rules, the win conditions,
 * the command text, the object order and the lesson settings. */
#define GAME_RULES_BLOCK_SIZE 0x2EE0
#define GAME_WIN_CONDITIONS_SIZE 0x24

/* Clears every rule of an object, the start position (rule 0) included. */
void ClearAllObjectRules(u8 *game, int object) {
    int rule;

    if (object < 0) {
        return;
    }
    if (object >= MICROGAME_OBJECTS) {
        return;
    }
    rule = 0;
    do {
        ClearObjectRule(game, object, rule);
        rule += 1;
    } while (rule < MICROGAME_RULES);
}

/* Whether the object exists and its art `art` has at least one frame. */
int HasObjectAnimationFrames(u8 *game, int object, int art) {
    int hasFrames;

    if (target_02030964() == 0) {          /* (game, object), still in their registers */
        return 0;
    }
    if ((art >= 0) && (art < MICROGAME_ARTS)) {
        if (GetObjectArtFrameCount(game, object, art) >= 1) {
            hasFrames = 1;
        } else {
            hasFrames = 0;
        }
        return hasFrames;
    }
    return 0;
}

/* Copies the rules, and all that follows them up to the editing statistics,
 * from `source` to `dest`. MIi_CpuCopyFast takes the source first. */
void CopyGameRules(u8 *dest, u8 *source) {
    MIi_CpuCopyFast(source + GAME_RULES, dest + GAME_RULES, GAME_RULES_BLOCK_SIZE);
}

/* Whether a rule of the game or a win condition refers to the object. */
int IsMicrogameObjectInUse(u8 *game, int object) {
    int used;

    used = 1;
    if ((IsMicrogameObjectReferenced(game + GAME_RULES) == 0) && (IsObjectInWinConditions(game, object) == 0)) {
        used = 0;
    }
    return used;
}

/* Deletes one win condition of a group; the ones after it move up. */
void RemoveWinCondition(u8 *game, int group, int item) {
    if (group < 0) {
        return;
    }
    if (group >= MICROGAME_WIN_GROUPS) {
        return;
    }
    if (item < 0) {
        return;
    }
    if (item >= MICROGAME_RULE_ITEMS) {
        return;
    }
    ShiftOutWinCondition(&((SavedWinConditionGroup *)(game + GAME_WIN_CONDITIONS))[group], item);
}

/* Whether a rule refers to an object; the object, the second argument,
 * passes through in its register. */
void IsObjectUsedInRules(u8 *game) {
    IsMicrogameObjectReferenced(game + GAME_RULES);
}

/* Deletes one action of a rule; the ones after it move up. */
void RemoveRuleActionChecked(u8 *game, int object, int rule, int action) {
    if (object < 0) {
        return;
    }
    if (object >= MICROGAME_OBJECTS) {
        return;
    }
    if (rule < 0) {
        return;
    }
    if (rule >= MICROGAME_RULES) {
        return;
    }
    if (action < 0) {
        return;
    }
    if (action >= MICROGAME_RULE_ITEMS) {
        return;
    }
    RemoveRuleAction(&SAVED_RULES(game)->objects[object].rules[rule], action);
}

/* Whether part `part` of a job's game has been painted. */
int IsGamePartPainted(u8 *game, int part) {
    int painted;

    if ((part >= 0) && (part < GAME_PARTS)) {
        if ((game + part)[GAME_PART_UNPAINTED] == 0) {
            painted = 1;
        } else {
            painted = 0;
        }
        return painted;
    }
    return 0;
}

/* Whether win-condition group `group` has a condition. */
int IsWinConditionGroupUsed(u8 *game, int group) {
    if (ReadRuleBits(&((SavedWinConditionGroup *)(game + GAME_WIN_CONDITIONS))[group], RULE_KIND_BIT, RULE_KIND_WIDTH) != 0) {
        return 1;
    }
    return 0;
}

/* Whether object `object` of the game exists. */
int IsObjectSlotUsed(u8 *game, int object) {
    int used;

    if ((object >= 0) && (object < MICROGAME_OBJECTS)) {
        if (((SavedObject *)(game + object * GAME_OBJECT_RECORD_SIZE + GAME_OBJECT_RECORDS))->used != 0) {
            used = 1;
        } else {
            used = 0;
        }
        return used;
    }
    return 0;
}

/* Copies the song of a game. */
void CopyGameSong(u8 *dest, u8 *source) {
    MIi_CpuCopyFast(source + GAME_SONG, dest + GAME_SONG, GAME_SONG_SIZE);
}

/* Copies the win conditions of a game. */
void CopyGameWinConditions(u8 *dest, u8 *source) {
    MIi_CpuCopyFast(source + GAME_WIN_CONDITIONS, dest + GAME_WIN_CONDITIONS, GAME_WIN_CONDITIONS_SIZE);
}
