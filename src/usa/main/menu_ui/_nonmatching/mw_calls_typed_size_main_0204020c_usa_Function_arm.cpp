/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelShelfLoad main_0204020c_usa_Function
#define gShelfHandlers target_020c1bf4
#define gSaveManager target_021a2d24
#define CancelPendingSaveOperation target_0202c010
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))

extern "C" {
extern u8 gShelfHandlers[];
extern u8 gSaveManager[];
void CancelPendingSaveOperation(void *);

/* Cancels the load the shelf is waiting for and goes back to the step that
 * asks for one; returns 1, or 0 when no load is running. The step (0x8938)
 * is compared word by word with the LOAD_WAIT entry of gShelfHandlers. */
int CancelShelfLoad(u8 *obj) {
  u8 *o = obj + 0x8000;
  u32 lo = U32(o, 0x938);
  u32 hi = U32(o, 0x93c);
  int ne;
  if (lo != U32(gShelfHandlers, 0x28)) {
    ne = 1;
  } else {
    int t = 0;
    if (hi != U32(gShelfHandlers, 0x2c) && lo != 0)
      t = 1;
    ne = t;
  }
  if (ne)
    return 0;
  CancelPendingSaveOperation(gSaveManager);
  U32(o, 0x938) = U32(gShelfHandlers, 0x58);
  U32(o, 0x93c) = U32(gShelfHandlers, 0x5c);
  return 1;
}
}
