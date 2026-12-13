/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasPendingNotice ov002_021e7700_usa_recovered_types
#define gTutorialScript target_021cc990
#define IsTutorialScriptDone target_02034e88
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

/* data_021cc990: the tutorial script control. */
struct TutorialScript {
    u8 padding_0[8];
    u32 field_8;
};
/* data_021a4d24 = gSaveManager + 0x2000: + 0xB2C is SaveRecord.flags. */
extern M2C_UNK target_021a4d24;
extern struct TutorialScript gTutorialScript;
s32 IsTutorialScriptDone(struct TutorialScript *);

/* Whether the message window has a notice to show (the start routine
 * opens the home view when it does): never while a tutorial script runs;
 * yes when the daily ranking changed and has a first entry
 * (SHOP_FLAG_DAILY_CHANGED and SHOP_FLAG_RANK_VALID) or when one of
 * SaveRecord.flags bits 2-8 (new arrivals, see SHOP_MSG_NEW_ARRIVAL) is
 * set. */
s32 HasPendingNotice(ShopScene *scene) {
    if (IsTutorialScriptDone(&gTutorialScript) == 0) {
        return 0;
    }
    if ((((ShopFlagBits *)&scene->flags)->dailyChanged != 0) &&
        (((ShopFlagBits *)&scene->flags)->rankValid != 0)) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 4) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 8) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x10) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x20) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x40) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x80) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x100) {
        return 1;
    }
    return 0;
}
