/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define gSaveManager target_021a2d24
#define GetMenuSlotStatePrimary target_0202a4d8
#define SetMenuRecordButtonState target_021e4eb4
#define gBgLayers target_021a0ad0
#define _s32_div_f target_020b3f68
#define CopyTilemapRectangle target_0200906c
#define DrawCachedSpriteLabel target_021deb3c
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define SetSelectedItemFlag target_021e4c04
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

extern "C" u8 target_021a2b5d[];
extern "C" u8 gSaveManager[];
extern "C" u8 gBgLayers[];
extern "C" s32 GetMenuSlotStatePrimary(void *g, s32 a, s32 b);
extern "C" void ActivateButtonAndPlaySound(void *p, void *obj, s32 a, s32 b, s32 c);
extern "C" void SetControlVisibility(void *obj, s32 v);
extern "C" s32 _s32_div_f(s32 a, s32 b);
extern "C" void CopyTilemapRectangle(void *a, s32 b, s32 c, s32 d, s32 e, void *f, s32 g, s32 h);
extern "C" void SetMenuRecordButtonState(void *p, void *obj, s32 a, s32 b, s32 c);
extern "C" void DrawCachedSpriteLabel(void *a, s32 b, void *obj, s32 c, s32 d, s32 e);
extern "C" s32 GetSceneSelectionIndex_021ea560(void *p, s32 mode);
extern "C" void SetSelectedItemFlag(void *p, s32 v);

#define B(x) (*(u8 *)(x))
#define H(x) (*(u16 *)(x))
#define S(x) (*(s32 *)(x))
#define OBJ(k) (base + (k) * 0x170)

extern "C" void ov004_021e4764_usa_Function(u8 *p, s32 n)
{
    u8 mode = B(target_021a2b5d);
    u8 *base = p + 0x11d40;
    s32 i;
    for (i = 0; i < 6; i++) {
        if (n == 0 && i == 0) {
            continue;
        }
        if (n == B(p + 0x2b3f) && i == 5) {
            continue;
        }
        if (GetMenuSlotStatePrimary(gSaveManager, 0, n + i - 1) == 1) {
            ActivateButtonAndPlaySound(p, OBJ(i + 0x1c), 0, 0, 0);
            SetControlVisibility(OBJ(i + 0x1c), 1);
        } else if (GetMenuSlotStatePrimary(gSaveManager, 0, n + i - 1) == 3) {
            ActivateButtonAndPlaySound(p, OBJ(i + 0x1c), 0, 1, 0);
            SetControlVisibility(OBJ(i + 0x1c), 1);
        } else {
            SetControlVisibility(OBJ(i + 0x1c), 0);
        }
        s32 d = _s32_div_f(H(p + 0x2ce8), 3);
        s32 *slot = (s32 *)(p + (n + i) * 4 + 0x2b70);
        CopyTilemapRectangle(gBgLayers, 0, i * d, H(p + 0x2ce6), d, p + 0x2cdc, 0, *slot * d);
        s32 v = *slot;
        if (v == 0 || v == 1) {
            SetMenuRecordButtonState(p, OBJ(i * 2), n + i, 1, 1);
            ActivateButtonAndPlaySound(p, OBJ(i + 0xc), 0, n + i - 1, 0);
            SetControlVisibility(OBJ(i + 0x16), 1);
            DrawCachedSpriteLabel(p + 0x3160, 0x18, OBJ(i + 0x16), S(p + (n + i) * 4 + 0x2534), 0, 1);
            if (i > 0 && i < 5) {
                SetControlVisibility(OBJ(i + 0x11), 1);
            }
        } else if (v == 2) {
            SetMenuRecordButtonState(p, OBJ(i * 2), n + i, 1, 0);
            ActivateButtonAndPlaySound(p, OBJ(i + 0xc), 0, n + i + 0xf, 0);
            SetControlVisibility(OBJ(i + 0x16), 0);
            if (i > 0 && i < 5) {
                SetControlVisibility(OBJ(i + 0x11), 0);
            }
        }
    }
    SetSelectedItemFlag(p, GetSceneSelectionIndex_021ea560(p, mode));
}
