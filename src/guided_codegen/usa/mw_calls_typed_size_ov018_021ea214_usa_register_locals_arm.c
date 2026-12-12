/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureScoreTouchRegion ov018_021ea214_usa_register_locals
#define ClampInt_021de4e0 target_021de4e0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_020c94f4[];
extern void ClampInt_021de4e0();
#define EDITOR_U32(offset) (*(u32 *)((u8 *)editor + (offset)))

/* Writes the default touch settings into target_020c94f4 (region
 * 25,8 - 216,160 at +0xe4..+0xf0, and other values). When editor +0x26c2 is
 * 3, field +0x118 becomes 0. When it is 2 and editor +0x2b744 is 1-3,
 * fields +0x118/+0x11c become 2/4 and the region becomes x = selection
 * start + 25 .. selection end + 24 (editor +0x2bf00 / +0x2bf08, each plus
 * +0x2bf10), y = 8..160, clamped to the 256x192 screen; otherwise +0x11c
 * becomes 0. */
void ConfigureScoreTouchRegion(void *editor) {
  register int mode;
  register int edge;
  int left;
  int top;
  int right;
  int bottom;

  (*(u32 *)(target_020c94f4 + 0x118)) = 1;
  (*(u32 *)(target_020c94f4 + 0x11c)) = 1;
  (*(u32 *)(target_020c94f4 + 0x120)) = 20;
  (*(u32 *)(target_020c94f4 + 0xe4)) = 25;
  (*(u32 *)(target_020c94f4 + 0xe8)) = 8;
  (*(u32 *)(target_020c94f4 + 0xec)) = 216;
  (*(u32 *)(target_020c94f4 + 0xf0)) = 160;
  (*(u32 *)(target_020c94f4 + 0xfc)) = 31;
  (*(u8 *)(target_020c94f4 + 0x100)) = 1;
  (*(u32 *)(target_020c94f4 + 0x10c)) = 31;
  (*(u8 *)(target_020c94f4 + 0x110)) = 0;
  (*(u32 *)(target_020c94f4 + 0x114)) = 2;
  mode = *(short *)((u8 *)editor + 0x26c2);
  if (mode == 3) {
    (*(u32 *)(target_020c94f4 + 0x118)) = 0;
  } else if (mode == 2) {
    if ((unsigned int)(EDITOR_U32(0x2b744) - 1) <= 2) {
      (*(u32 *)(target_020c94f4 + 0x118)) = 2;
      (*(u32 *)(target_020c94f4 + 0x11c)) = 4;
      edge = EDITOR_U32(0x2bf00) + EDITOR_U32(0x2bf10) + 25;
      top = 8;
      left = edge;
      right = EDITOR_U32(0x2bf08) + EDITOR_U32(0x2bf10) + 24;
      bottom = 160;
      ClampInt_021de4e0(&left, 0, 255);
      ClampInt_021de4e0(&right, 0, 255);
      ClampInt_021de4e0(&top, 0, 191);
      ClampInt_021de4e0(&bottom, 0, 191);
      (*(u32 *)(target_020c94f4 + 0xe4)) = left;
      (*(u32 *)(target_020c94f4 + 0xe8)) = top;
      (*(u32 *)(target_020c94f4 + 0xec)) = right;
      (*(u32 *)(target_020c94f4 + 0xf0)) = bottom;
    } else {
      (*(u32 *)(target_020c94f4 + 0x11c)) = 0;
    }
  }
}
