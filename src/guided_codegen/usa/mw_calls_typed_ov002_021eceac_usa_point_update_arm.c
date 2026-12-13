/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmNameKeyboard ov002_021eceac_usa_point_update
#define ShowControlWithParams target_02012198
#define GetKeyboardResult target_0203b55c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define NULL 0

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ef7c0;   /* gShopSteps (wwdiy/shop.h) */
extern s32 ShowControlWithParams();
extern s32 GetKeyboardResult();
/* data_021a2d5f: gSaveManager + 0x3B, SaveRecord.playerName[19]
 * (wwdiy/save.h), probably the player's name. */
extern u8 target_021a2d5f;

/* Step 147, the name keyboard's confirm callback: writes the keyboard's
 * text (ShopScene.keyboard, 0x225E4) into editedName (0x2DC30), copies its
 * 19 bytes to SaveRecord.playerName, and fades the screen out over 16
 * frames (ShopScene.fade at 0x2208C: word 0xC8 = 16, mode 2) with
 * ShowMenuScreenAndReleaseWidgets (gShopSteps[61], word 0x1E8) as the
 * fade's done callback (0x2208C + 0xB4 = 0x22140). The fields are read
 * as volatile byte offsets, as the matched code was written. */
void ConfirmNameKeyboard(void *scene) {
    s8 outgoing_0;
    s32 i;
    u8 *name;
    u8 c;

    GetKeyboardResult(scene + 0x225E4, scene + 0x2DC30, 0);
    name = (u8*)&target_021a2d5f;
    if (name != NULL) {
        i = 0;
        do {
            c = VOL_FIELD((scene + i), u8 *, 0x2DC30);
            i += 1;
            *name = c;
            name += 1;
        } while (i < 0x13);
    }
    VOL_FIELD(scene, s32 *, 0x22154) = 0x10;
    outgoing_0 = 1;
    ShowControlWithParams((s32) (scene + 0x2208C), 2, 0x10, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ef7c0, s32 *, 0x1E8);
        point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0x1EC) - 0x70;
        *(struct Point *)&(VOL_FIELD(scene, s32 *, 0x22140)) = point;
    }
}
