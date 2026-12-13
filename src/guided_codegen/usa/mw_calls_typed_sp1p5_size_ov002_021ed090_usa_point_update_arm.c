/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTextFieldValue ov002_021ed090_usa_point_update
#define DrawEditorTextFieldTiles target_020399c8
#define CloseMessageWindow target_02043ad0
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ef7c0;   /* gShopSteps (wwdiy/shop.h) */
extern s32 SetAnimationActive();
extern s32 DrawEditorTextFieldTiles();
extern s32 CloseMessageWindow();

/* Sets sprites17900[0] (ShopScene, 0x17900), the scene's text field:
 * with `immediate` it only draws `value` into it
 * (DrawEditorTextFieldTiles); otherwise it stores `value` as the sprite's
 * id (0x179BC), animates it, calls CloseMessageWindow on the message
 * window (0x23E8) and sets the sprite's callback at +0xAC (0x179AC) to
 * ResetEditorTextField (gShopSteps[134], word 0x430). Volatile byte
 * offsets as the matched code was written. */
void SetTextFieldValue(void *scene, s8 value, u8 immediate) {

    if (immediate != 0) {
        DrawEditorTextFieldTiles(scene + 0x17900, (s32) value);
        return;
    }
    VOL_FIELD(scene, s8 *, 0x179BC) = value;
    SetAnimationActive(scene + 0x17900, 1);
    CloseMessageWindow((s32) (scene + 0x23E8), 0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ef7c0, s32 *, 0x430);
        point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0x434) - 0x70;
        *(struct Point *)&(VOL_FIELD(scene, s32 *, 0x179AC)) = point;
    }
}
