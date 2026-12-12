/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelPendingSaveOperation target_0202c010
#define ActivateSelectedMenuEntry target_021e49c0
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
extern "C" {
void CancelPendingSaveOperation(void *);
void ActivateSelectedMenuEntry(void *, void *);
extern int target_021a2cc4;
extern u8 target_021ef7c0[];
extern u8 gSaveManager[];
}
#define T(o) (*(u32 *)(target_021ef7c0 + (o)))
#define O(o) (*(u32 *)((u8 *)obj + (o)))
#define DIFFERS(x, y, tx, ty) ((x) != (tx) || ((y) != (ty) && (x) != 0))

extern "C" void ov002_021e471c_usa_Function(void *self, void *obj)
{
    if (target_021a2cc4 == -1) return;
    if (!DIFFERS(O(0x5c), O(0x60), T(0x5a8), T(0x5ac) - 0x70)) {
        CancelPendingSaveOperation(gSaveManager);
        O(0x5c) = T(0x278);
        O(0x60) = T(0x27c) - 0x70;
        return;
    }
    if (!DIFFERS(O(0x5c), O(0x60), T(0x270), T(0x274) - 0x70) || O(0x5c) == 0)
        ActivateSelectedMenuEntry(self, obj);
}
