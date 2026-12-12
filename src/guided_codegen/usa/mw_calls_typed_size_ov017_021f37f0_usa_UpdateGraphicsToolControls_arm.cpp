/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateGraphicsToolControls ov017_021f37f0_usa_UpdateGraphicsToolControls
#define SetEntryAnimation target_02011960
#define GetObjectAnimationByte16 target_02031458
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern int target_021a2bcc, target_021a2c8c;
extern struct GraphicsContext {
  u8 *data;
} target_021cb850;
int GetObjectAnimationByte16(u8 *, int, int);
int GetObjectFrameTileCount(u8 *, int), GetFreeObjectTileCount(u8 *);
void SetEntryAnimation(u8 *, int, int);
}
extern "C" void UpdateGraphicsToolControls(u8 *editor) {
  int mode;
  int current;
  int limit;
  u8 *ctx = (u8 *)&target_021cb850;
  mode = GetObjectAnimationByte16(*(u8 **)ctx, target_021a2bcc, target_021a2c8c);
  current = GetObjectFrameTileCount(*(u8 **)ctx, target_021a2bcc);
  limit = GetFreeObjectTileCount(*(u8 **)ctx);
  SetEntryAnimation(editor + 0xc530, mode == 4 || current > limit, 0);
  SetEntryAnimation(editor + 0xc6a0, mode == 1, 0);
}
