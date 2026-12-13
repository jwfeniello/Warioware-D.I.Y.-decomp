/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRankableItem ov002_021ebd1c_usa_recovered_types
#define GetSaveRecordTableEntry target_0202a41c
#define GetItemStatus target_0202a48c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

s32 GetSaveRecordTableEntry();
s32 GetItemStatus();

/* Whether item `item` of group `group` takes part in the ranking
 * (CollectScoredMenuEntries): for group 0 (own) when the save's slot holds
 * a creation (GetSaveRecordTableEntry), for group 1 (built-in) when the
 * item's status is 1 or 2 (obtained); else 0. `kind` is passed on as the
 * SaveKind. */
s32 IsRankableItem(s32 save, s32 group, u32 kind, s32 item) {
    s32 result;

    switch (group) {
    case 0:
        if (GetSaveRecordTableEntry(save, kind, item) != 0) {
            result = 1;
        } else {
            result = 0;
        }
        return result;
    case 1:
        if (GetItemStatus(save, kind, item) == 1) {
            return 1;
        }
        if (GetItemStatus(save, kind, item) == 2) {
            return 1;
        }
    default:
        return 0;
    }
}
