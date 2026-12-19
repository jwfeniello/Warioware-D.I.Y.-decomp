/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseSalesRanking ov002_021e381c_usa_Function
#define gNoCallback target_020bfc00
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetSelectedEntryPanelCallback target_021e5c04
#define ChangeView target_021e647c
#define CancelPendingSaveOperation target_0202c010
#define gShopSlot target_021a2cc4
#define gShopSteps target_021ef7c0
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
extern "C" {
void ShowButtonStateAndPlaySound(void *, int, int, int, int);
void SetSelectedEntryPanelCallback(void *, int);
void ChangeView(void *, int, int);
void CancelPendingSaveOperation(void *);
extern u32 gShopSlot;
extern u32 gNoCallback[];
extern u8 gShopSteps[];
extern u8 gSaveManager[];
}
#define B(o) ((u8 *)self + (o))
#define W32(o) (*(u32 *)B(o))
#define T(o) (*(u32 *)(gShopSteps + (o)))
#define DIFFERS(x, y, tx, ty) ((x) != (tx) || ((y) != (ty) && (x) != 0))

/* The back button of the sales ranking: closes the item panel, goes back to
 * the fourth booth's view and stops the loading of the item under the
 * cursor. */
extern "C" void CloseSalesRanking(void *self, int arg)
{
    gShopSlot = 0;
    ShowButtonStateAndPlaySound(self, arg, 0, 1, 0);
    SetSelectedEntryPanelCallback(self, 0);
    ChangeView(self, 3, 0);
    W32(0x2dc7c) = 0x2000;
    W32(0x90c0) = gNoCallback[0]; W32(0x90c4) = gNoCallback[1];
    W32(0x69b0) = gNoCallback[0]; W32(0x69b4) = gNoCallback[1];
    W32(0x6a08) = gNoCallback[0]; W32(0x6a0c) = gNoCallback[1];
    u32 x = W32(0x6bf8), y = W32(0x6bfc);
    if (!DIFFERS(x, y, T(0x1a8), T(0x1ac) - 0x70)) {
        CancelPendingSaveOperation(gSaveManager);
        W32(0x6bf8) = T(0x308);
        W32(0x6bfc) = T(0x30c) - 0x70;
        return;
    }
    x = W32(0x6bf8); y = W32(0x6bfc);
    if (!DIFFERS(x, y, T(0x300), T(0x304) - 0x70)) {
        W32(0x6bf8) = T(0x2f8);
        W32(0x6bfc) = T(0x2fc) - 0x70;
    }
}
