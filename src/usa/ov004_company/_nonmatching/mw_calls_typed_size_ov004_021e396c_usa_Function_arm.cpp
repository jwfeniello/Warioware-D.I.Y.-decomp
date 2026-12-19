/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishCompanyNotice ov004_021e396c_usa_Function
#define gCompanyCallbacks target_021eb480
#define GetLessonProgress target_0202a4b4
#define SetLessonProgress target_0202a4a0
#define gSaveManager target_021a2d24
#define SetControlVisibility target_0200ea20
#define StartMaskTransition target_020463c0
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 gSaveManager[];
extern "C" u8 target_021a2b6d[];
extern "C" u8 target_021a2b64[];
extern "C" u8 target_021a2b6f[];
extern "C" u8 target_021a2b6c[];
extern "C" u8 gCompanyCallbacks[];
extern "C" void SetControlVisibility(void *a, s32 b);
extern "C" s32 GetLessonProgress(void *a, s32 b, s32 c);
extern "C" void SetLessonProgress(void *a, s32 b, s32 c, s32 d);
extern "C" void StartMaskTransition(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);

#define B(x) (*(u8 *)(x))
#define W(x) (*(u32 *)(x))
#define S(x) (*(s32 *)(x))

/* Step while a notice is read: when its text has ended, notes in the save
 * what the notice opened (a lesson, a MakerMatic, the dojo) and closes the
 * speech window. After notice 4 the window's id is 4: the brand keyboard
 * follows. */
extern "C" void FinishCompanyNotice(u8 *p, u8 *q, void *r)
{
    if (S(p + 0x2b50) == 0) {
        return;
    }
    u8 *g = gSaveManager;
    if ((B(q + 0x2c) & 1) == 0) {
        SetControlVisibility(r, (B(p + 0x24b4) >> 3) & 1);
    }
    if (((B(p + 0x24b4) >> 2) & 1) == 0) {
        return;
    }
    switch (S(p + 0x2b50)) {
    case 1:
        W(g + 0x2b2c) |= 0x10000;
        break;
    case 2:
        if (GetLessonProgress(g, 1, 0) == 0) {
            SetLessonProgress(g, 1, 0, 1);
        }
        break;
    case 3:
        if (GetLessonProgress(g, 2, 0) == 0) {
            SetLessonProgress(g, 2, 0, 1);
        }
        break;
    case 5:
        if (B(g + 0x6b6) == 0) {
            B(g + 0x6b6) = 1;
        }
        B(target_021a2b6d) = 1;
        break;
    case 6:
        if (B(g + 0x6b7) == 0) {
            B(g + 0x6b7) = 1;
        }
        B(target_021a2b64) = 1;
        break;
    case 7:
        if (B(g + 0x6b8) == 0) {
            B(g + 0x6b8) = 1;
        }
        B(target_021a2b6f) = 1;
        break;
    case 8:
        B(target_021a2b6c) = 1;
        if (B(g + 0x2b23) == 0) {
            B(g + 0x2b23) = 1;
        }
        break;
    case 11:
        W(g + 0x2b2c) |= 0x400;
        break;
    }
    B(p + 0x3c74) = (S(p + 0x2b50) == 4) ? 4 : 0;
    s32 x = S(gCompanyCallbacks + 0x2c0);
    s32 y = S(gCompanyCallbacks + 0x2c4) - 0x70;
    S(p + 0x3c6c) = x;
    S(p + 0x3c70) = y;
    StartMaskTransition(p + 0x3bb8, 2, 0x10, -1, x, y);
    S(p + 0x2b50) = 0;
}
