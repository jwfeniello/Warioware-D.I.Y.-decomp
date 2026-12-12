/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureScoreTouchRegion ov018_021ea214_usa_register_locals
#define ClampInt_021de4e0 target_021de4e0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_020c94f4[];
extern void ClampInt_021de4e0();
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
  mode = *((short *)editor + 4961);
  if (mode == 3) {
    (*(u32 *)(target_020c94f4 + 0x118)) = 0;
  } else if (mode == 2) {
    if ((unsigned int)(*((u32 *)editor + 44497) - 1) <= 2) {
      (*(u32 *)(target_020c94f4 + 0x118)) = 2;
      (*(u32 *)(target_020c94f4 + 0x11c)) = 4;
      edge = *((u32 *)editor + 44992) + *((u32 *)editor + 44996) + 25;
      top = 8;
      left = edge;
      right = *((u32 *)editor + 44994) + *((u32 *)editor + 44996) + 24;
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
