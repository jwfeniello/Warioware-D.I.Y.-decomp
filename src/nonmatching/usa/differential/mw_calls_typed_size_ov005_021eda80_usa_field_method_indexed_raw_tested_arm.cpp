/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define SetMessageArg target_0200c250
#define snprintf target_020ab05c
#define GetTransferRecordInPair target_021ed528
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSceneText_02201974 target_02201974
#define NormalizeTransferMode target_0220247c
#define FindTransferRecordSlot target_02202ae0
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define CopyTilesWithDefault target_01ff87cc
#define ClampKeyboardValues target_0203d36c
#define RTC_ConvertSecondToDateTime target_0209d000
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef long long s64;

extern "C" s32 NormalizeTransferMode(...);
extern "C" s32 FindTransferRecordSlot(...);
extern "C" s8 *ExpandTextMarkers(...);
extern "C" s8 *GetMessageString(...);
extern "C" u8 gMessageBank[];
extern "C" s32 target_021a2b84;
extern "C" u8 *target_021a2b90;
extern "C" u8 *target_021a2bb8;
extern "C" s32 target_021a2bc8;
extern "C" s32 target_021a2bd8;
extern "C" u8 target_022082b0[];
extern "C" u8 target_02208450[];
extern "C" u8 *GetTransferRecordInPair(...);
extern "C" void CopyTilesWithDefault(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void SetMessageArg(...);
extern "C" void SetControlVisibility(...);
extern "C" void ClampKeyboardValues(...);
extern "C" void RTC_ConvertSecondToDateTime(...);
extern "C" void snprintf(...);
extern "C" void DrawSceneText_02201974(...);

struct Item {
    u8 pad0[0x14];
    s16 x, y;
    u8 pad18[0xc8 - 0x18];
    u8 anim[0x170 - 0xc8];
};
struct Item2 {
    u8 pad0[0x172];
    u8 flag : 1;
    u8 pad173 : 7;
    u8 pad174;
    u8 pad175;
};
struct Info {
    u8 pad0[8];
    s32 f8;
    s32 fc;
};
struct Self {
    u8 pad0[0x6e74];
    Item items[26];
};

extern "C" void ov005_021eda80_usa_field_method_indexed_raw(u8 *arg0, int arg1, int arg2)
{
    Self *self = (Self *)arg0;
    int i, j, idx, show, r;
    Info *p;
    Item *a, *b;
    u8 *s;
    Item2 *e;
    char tmp[12];
    int out[3];
    char buf2[16];
    char buf1[16];
    char buf0[16];

    if (arg1 != 0)
        (*(void (**)(void *, int))(*(u8 **)(arg0 + 0x28c14) + 4))(arg0 + 0x28c00, 0);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            p = (Info *)GetTransferRecordInPair(arg0, i, j);
            idx = i + j * 3;
            show = arg1 != 0 && p->f8 != 0;
            a = &self->items[idx + 0xe];
            SetControlVisibility(a, arg1);
            b = &self->items[idx + 0x14];
            SetControlVisibility(b, show);
            SetSpriteAnimationIndex(b->anim, 0x87);
            if (arg1 != 0 && arg2 != 0)
                SetSpriteAnimationIndex(a->anim, target_021a2bd8 == 0 ? 0x89 : 0x8c);
            if (show) {
                s64 v = (s32)(p->fc + 0xc7924c00U);
                if (v < 0)
                    v = 0;
                RTC_ConvertSecondToDateTime(out, tmp, v);
                snprintf(buf0, 0x10, target_02208450, out[0] + 2000);
                buf0[15] = 0;
                SetMessageArg(arg0 + 0x28cc8, 0, buf0);
                snprintf(buf1, 0x10, target_02208450, out[1]);
                buf1[15] = 0;
                SetMessageArg(arg0 + 0x28cc8, 1, buf1);
                snprintf(buf2, 0x10, target_02208450, out[2]);
                buf2[15] = 0;
                SetMessageArg(arg0 + 0x28cc8, 2, buf2);
                ExpandTextMarkers(arg0 + 0x28cc8, GetMessageString(gMessageBank, 0x7009a));
                DrawSceneText_02201974(arg0, *(u8 **)(arg0 + 0x28ccc), b->x, b->y, 0x12, 1);
            }
        }
    }
    s = target_022082b0;
    if (target_021a2bd8 != 0)
        s = target_021a2b90 + 0x2e4 + (target_021a2b84 + target_021a2bc8 * 5) * 0x13;
    DrawSceneText_02201974(arg0, s, self->items[13].x, self->items[13].y, 10, 1);
    CopyTilesWithDefault(arg0 + 0x28bd8, 0x16, 0x20);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            p = (Info *)GetTransferRecordInPair(arg0, i, j);
            e = (Item2 *)(arg0 + 0x1099c + i * 0x2e8 + j * 0x174);
            SetControlVisibility(e, arg1 != 0 && p->f8 != 0);
            e->flag = 0;
            if (arg1 != 0 && p->f8 != 0) {
                u8 *q = target_021a2bb8 + i * 0x200 + j * 0x100;
                ClampKeyboardValues(e, q, NormalizeTransferMode(i));
                if (target_021a2bd8 != 0) {
                    r = FindTransferRecordSlot(arg0, i, q, 0);
                    e->flag = r;
                }
            }
            SetControlVisibility(arg0 + 0x11254 + i * 0x2e0 + j * 0x170, arg1 != 0 && p->f8 == 0);
        }
    }
}
