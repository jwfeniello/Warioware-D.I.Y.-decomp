/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawJobListRows ov004_021e4764_usa_Function
#define SetControlVisibility target_0200ea20
#define ShowButtonStateAndPlaySound target_02037bd4
#define gSaveManager target_021a2d24
#define GetJobStatus target_0202a4d8
#define ShowNumberSprites target_021e4eb4
#define gCompanyRoom target_021a2b5d
#define gBgLayers target_021a0ad0
#define _s32_div_f target_020b3f68
#define CopyTilemapRectangle target_0200906c
#define DrawCachedSpriteLabel target_021deb3c
#define GetCompanyListSelection target_021ea560
#define UpdateJobSavedButton target_021e4c04
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

extern "C" u8 gCompanyRoom[];
extern "C" u8 gSaveManager[];
extern "C" u8 gBgLayers[];
extern "C" s32 GetJobStatus(void *g, s32 a, s32 b);
extern "C" void ShowButtonStateAndPlaySound(void *p, void *obj, s32 a, s32 b, s32 c);
extern "C" void SetControlVisibility(void *obj, s32 v);
extern "C" s32 _s32_div_f(s32 a, s32 b);
extern "C" void CopyTilemapRectangle(void *a, s32 b, s32 c, s32 d, s32 e, void *f, s32 g, s32 h);
extern "C" void ShowNumberSprites(void *p, void *obj, s32 a, s32 b, s32 c);
extern "C" void DrawCachedSpriteLabel(void *a, s32 b, void *obj, s32 c, s32 d, s32 e);
extern "C" s32 GetCompanyListSelection(void *p, s32 mode);
extern "C" void UpdateJobSavedButton(void *p, s32 v);

#define B(x) (*(u8 *)(x))
#define H(x) (*(u16 *)(x))
#define S(x) (*(s32 *)(x))
#define OBJ(k) (base + (k) * 0x170)

/* Draws the rows of the job list from job `n` on: the four shown and the
 * one above and below them. A row has its number, its name, its picture and
 * a mark for a new or finished job; a locked job shows only its number. */
extern "C" void DrawJobListRows(u8 *p, s32 n)
{
    u8 mode = B(gCompanyRoom);
    u8 *base = p + 0x11d40;
    s32 i;
    for (i = 0; i < 6; i++) {
        if (n == 0 && i == 0) {
            continue;
        }
        if (n == B(p + 0x2b3f) && i == 5) {
            continue;
        }
        if (GetJobStatus(gSaveManager, 0, n + i - 1) == 1) {
            ShowButtonStateAndPlaySound(p, OBJ(i + 0x1c), 0, 0, 0);
            SetControlVisibility(OBJ(i + 0x1c), 1);
        } else if (GetJobStatus(gSaveManager, 0, n + i - 1) == 3) {
            ShowButtonStateAndPlaySound(p, OBJ(i + 0x1c), 0, 1, 0);
            SetControlVisibility(OBJ(i + 0x1c), 1);
        } else {
            SetControlVisibility(OBJ(i + 0x1c), 0);
        }
        s32 d = _s32_div_f(H(p + 0x2ce8), 3);
        s32 *slot = (s32 *)(p + (n + i) * 4 + 0x2b70);
        CopyTilemapRectangle(gBgLayers, 0, i * d, H(p + 0x2ce6), d, p + 0x2cdc, 0, *slot * d);
        s32 v = *slot;
        if (v == 0 || v == 1) {
            ShowNumberSprites(p, OBJ(i * 2), n + i, 1, 1);
            ShowButtonStateAndPlaySound(p, OBJ(i + 0xc), 0, n + i - 1, 0);
            SetControlVisibility(OBJ(i + 0x16), 1);
            DrawCachedSpriteLabel(p + 0x3160, 0x18, OBJ(i + 0x16), S(p + (n + i) * 4 + 0x2534), 0, 1);
            if (i > 0 && i < 5) {
                SetControlVisibility(OBJ(i + 0x11), 1);
            }
        } else if (v == 2) {
            ShowNumberSprites(p, OBJ(i * 2), n + i, 1, 0);
            ShowButtonStateAndPlaySound(p, OBJ(i + 0xc), 0, n + i + 0xf, 0);
            SetControlVisibility(OBJ(i + 0x16), 0);
            if (i > 0 && i < 5) {
                SetControlVisibility(OBJ(i + 0x11), 0);
            }
        }
    }
    UpdateJobSavedButton(p, GetCompanyListSelection(p, mode));
}
