typedef int s32;

#include "wwdiy/decls/main_data.h"
s32 IsItemRowObtained(void *, s32, s32);

/* For stages 0-4, whether every built-in game of item row `stage` is
 * obtained (IsItemRowObtained, kind 0 = games); 1 for the other stages.
 * OpenRecordTileMenu uses it for stages in state 2. */
s32 IsStageItemRowObtained(void *scene, s32 stage) {
    if ((stage >= 0) && (stage <= 4)) {
        return IsItemRowObtained(&gSaveManager, 0, stage);
    }
    return 1;
}
