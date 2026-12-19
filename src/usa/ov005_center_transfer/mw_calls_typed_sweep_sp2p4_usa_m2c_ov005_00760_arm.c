/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSignalStrength ov005_02201b84_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTransferHolder target_020263b8
#define gMpMgr target_021a2b34
#define GetMpLinkLevel target_0201ebb8
#define Transfer_GetLinkLevel target_0202645c
/* NAMES END */
#include "wwdiy/center_exchange.h"

 SetSpriteAnimationIndex();
 GetTransferHolder();
extern int gMpMgr;
int GetMpLinkLevel();            /* the wireless link's strength, 0-3 */
int Transfer_GetLinkLevel();            /* statusLinkLevel, 0-3 */
#define ANIM_SIGNAL_WIFI 0x2A          /* no signal; 0x29-0x27 one to three bars */
#define ANIM_SIGNAL_WIRELESS 0x26

/* Every frame: the signal strength on the top screen, of Nintendo WFC or of
 * the wireless link. */
void UpdateSignalStrength(CenterScene *scene) {
    if (scene->signalOfWifi != 0) {
        GetTransferHolder();
        SetSpriteAnimationIndex(scene->topSprites[CENTER_TOP_SIGNAL].image, (short) (ANIM_SIGNAL_WIFI - Transfer_GetLinkLevel()));
        return;
    }
    SetSpriteAnimationIndex(scene->topSprites[CENTER_TOP_SIGNAL].image, (short) (ANIM_SIGNAL_WIRELESS - GetMpLinkLevel(gMpMgr)));
}
