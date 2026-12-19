/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateResult ov025_021eb1bc_usa_ast
#define CopyWholeTilemap target_02008fac
#define LoadCharacterGraphicsMemory target_02008a28
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

void LoadCharacterGraphicsMemory(int target, const void *chars, int, int);
void CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);

/* updateResult (slot 57): the zoom of NineVoltStage_UpdateCommand backwards,
 * out of the block, over the 10 ticks of the result (frame 10 to 0; tables
 * and tilemaps have 10 frames, so the first call would read one past them). */
void NineVoltStage_UpdateResult(NineVoltStage *stage, int time)
{
    LoadCharacterGraphicsMemory(STAGE_MAIN_BG2, gNineVoltOpenMainChars[10 - (time >> 12)], 0, 1);
    if (stage->bossSky != 0) {
        CopyWholeTilemap(&gMainBg2, 0, &stage->bossOpenMain[10 - (time >> 12)]);
    } else {
        CopyWholeTilemap(&gMainBg2, 0, &stage->openMain[10 - (time >> 12)]);
    }
    LoadCharacterGraphicsMemory(STAGE_SUB_BG2, gNineVoltOpenSubChars[10 - (time >> 12)], 0, 1);
    if (stage->bossSky != 0) {
        CopyWholeTilemap(&gSubBg2, 0, &stage->bossOpenSub[10 - (time >> 12)]);
        return;
    }
    CopyWholeTilemap(&gSubBg2, 0, &stage->openSub[10 - (time >> 12)]);
}
