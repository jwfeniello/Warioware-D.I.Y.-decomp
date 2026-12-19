/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadItemUnderRankingCursor ov002_021e471c_usa_Function
#define CancelPendingSaveOperation target_0202c010
#define LoadRankedItem target_021e49c0
#define gShopSlot target_021a2cc4
#define gShopSteps target_021ef7c0
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
extern "C" {
void CancelPendingSaveOperation(void *);
void LoadRankedItem(void *, void *);
extern int gShopSlot;
extern u8 gShopSteps[];
extern u8 gSaveManager[];
}
#define T(o) (*(u32 *)(gShopSteps + (o)))
#define O(o) (*(u32 *)((u8 *)obj + (o)))
#define DIFFERS(x, y, tx, ty) ((x) != (tx) || ((y) != (ty) && (x) != 0))

/* Step of the ranking: loads the item under the cursor, or when a load
 * runs, cancels it first and starts again once it has stopped. */
extern "C" void LoadItemUnderRankingCursor(void *self, void *obj)
{
    if (gShopSlot == -1) return;
    if (!DIFFERS(O(0x5c), O(0x60), T(0x5a8), T(0x5ac) - 0x70)) {
        CancelPendingSaveOperation(gSaveManager);
        O(0x5c) = T(0x278);
        O(0x60) = T(0x27c) - 0x70;
        return;
    }
    if (!DIFFERS(O(0x5c), O(0x60), T(0x270), T(0x274) - 0x70) || O(0x5c) == 0)
        LoadRankedItem(self, obj);
}
