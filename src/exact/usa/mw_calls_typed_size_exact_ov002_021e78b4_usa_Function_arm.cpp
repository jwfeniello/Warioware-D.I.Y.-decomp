/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTopFiveSales ov002_021e78b4_usa_Function
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define LoadRankingNames target_021eb9d4
#define GetRankingEntry target_021eb42c
#define IsMenuRecordValid target_021eb548
#define SetAnimationActive target_0200ee2c
#define SortMenuEntriesByScore target_021eb5e4
#define BuildTopFiveMenuEntries target_021eba74
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define DrawRankingLine target_021e8dd8
#define QueueCanvasToVram target_01ff87cc
#define gFont target_021a0a38
/* NAMES END */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef unsigned int u32;
#include "wwdiy/shop.h"
extern "C" {
void SetControlVisibility(void *, int);
void SetAnimationActive(void *, int);
int LoadRankingNames(void *);
void SortMenuEntriesByScore(void *, int, int);
void BuildTopFiveMenuEntries(void *, int, int);
u8 *GetRankingEntry(void *, int, int, int);
int IsMenuRecordValid(void *, void *);
void SetEntryAnimation(void *, int, int);
void NNS_G2dCharCanvasInitForBG(SceneCharCanvas *, u32, int, int, int);
void NNS_G2dTextCanvasInit(SceneTextCanvas *, SceneCharCanvas *, void *, int, int);
/* func_ov002_021e8dd8: draws ranked entry `rank` as a line of text. */
void DrawRankingLine(void *, SceneTextCanvas *, void *, int);
void QueueCanvasToVram(void *, int, int);
extern u8 gShopSteps[];
}
/* A callback copied as two words. */
struct V { u32 v[2]; };
/* The sprites of list275C (ShopO_01): [0]-[4] the kind of the entry at
 * each rank, [5]-[9] its move since the top five, [10]-[14] the rank. */
#define TOP_FIVE_KIND 0
#define TOP_FIVE_MOVE 5
#define TOP_FIVE_RANK 10
/* Animations of the move sprite. */
#define MOVE_NEW_OR_UP 0
#define MOVE_SAME 1
#define MOVE_DOWN 2
#define T(o) (*(u32 *)(gShopSteps + (o)))

/* Shows today's top five sales on the sub screen (ShowPendingMenuNotification,
 * when the daily ranking changed): shows list275C with
 * SetBgScrollFromObjectPos (SHOP_STEP_BG_SCROLL_FROM_OBJECT) as its step,
 * sorts the scores until LoadRankingNames reports nothing more
 * to do and builds topFive. For each of the first five ranked entries
 * (hidden when empty) it shows the rank (equal values share the rank of
 * the first), the entry's kind and its move against the entry's rank in
 * topFive (2 when that rank was better, 1 when the same, else 0). Then it
 * draws the five entries' texts into image2688 (23 x 17 tiles) and uploads
 * it to sub BG3 (VRAM target 0x27). */
extern "C" void ShowTopFiveSales(ShopScene *scene)
{
    SetControlVisibility(&scene->list275C, 1);
    SetAnimationActive(&scene->list275C, 1);
    V v;
    v.v[0] = T(SHOP_STEP_BG_SCROLL_FROM_OBJECT * 8);
    v.v[1] = T(SHOP_STEP_BG_SCROLL_FROM_OBJECT * 8 + 4) - SCENE_CALLBACK_ADJUST;
    *(V *)&scene->list275C.step = v;
    for (;;) {
        if (!LoadRankingNames(scene)) break;
        SortMenuEntriesByScore(scene, 0, 0);
    }
    BuildTopFiveMenuEntries(scene, 0, 0);
    u32 rank = 0;
    u32 lastValue = 0;
    for (int i = 0; i < SHOP_TOP_FIVE; i++) {
        u8 *e = GetRankingEntry(scene, 0, 0, i);
        int rankSprite = i + TOP_FIVE_RANK;
        int moveSprite = i + TOP_FIVE_MOVE;
        if (!IsMenuRecordValid(scene, e)) {
            SetControlVisibility(&scene->sprites2834[rankSprite], 0);
            SetControlVisibility(&scene->sprites2834[i], 0);
            SetControlVisibility(&scene->sprites2834[moveSprite], 0);
            continue;
        }
        u16 value = *(u16 *)(e + 2); /* ShopRankEntry.value */
        if (value != lastValue) { lastValue = value; rank = (u8)i; }
        SetControlVisibility(&scene->sprites2834[rankSprite], 1);
        SetEntryAnimation(&scene->sprites2834[rankSprite], 0, rank);
        SetControlVisibility(&scene->sprites2834[i], 1);
        SetEntryAnimation(&scene->sprites2834[i], (s8)e[0], 0);
        u8 oldRank = 0;
        u16 oldValue = 0;
        int move = oldRank; /* MOVE_NEW_OR_UP */
        for (int j = 0; j < SHOP_TOP_FIVE; j++) {
            ShopRankEntry *o = &scene->topFive[j];
            if (!IsMenuRecordValid(scene, o)) continue;
            u16 v2 = o->value;
            if (v2 != oldValue) { oldValue = v2; oldRank = j & 0xff; }
            if (o->group == (s8)e[0] && o->index == (s8)e[1]) {
                if (rank > oldRank) move = MOVE_DOWN;
                else if (rank == oldRank) move = MOVE_SAME;
                break;
            }
        }
        SetEntryAnimation(&scene->sprites2834[moveSprite], 0, move);
    }
    SceneCharCanvas canvas;
    SceneTextCanvas text;
    NNS_G2dCharCanvasInitForBG(&canvas, (u32)scene->image2688.pixels, 0x17, 0x11, 4);
    NNS_G2dTextCanvasInit(&text, &canvas, gFont, 0, 0);
    ((void (*)(SceneCharCanvas *, int))((void **)canvas.methods)[1])(&canvas, 0); /* clear */
    for (int k = 0; k < SHOP_TOP_FIVE; k++)
        DrawRankingLine(scene, &text, GetRankingEntry(scene, 0, 0, k), k);
    QueueCanvasToVram(&scene->image2688, 0x27, 0x20);
}
