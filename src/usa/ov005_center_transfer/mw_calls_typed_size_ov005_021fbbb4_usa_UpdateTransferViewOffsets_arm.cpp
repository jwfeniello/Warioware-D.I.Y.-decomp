/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferViewOffsets ov005_021fbbb4_usa_UpdateTransferViewOffsets
#define gScreens target_020c94f4
#define ClampInt_021f384c target_021f384c
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char reserved : 3, active : 1, other : 4;
};
extern "C" {
extern u8 gScreens[];
void ClampInt_021f384c(int *, int, int);
}

extern "C" void UpdateTransferViewOffsets(u8 *s, u8 *view) {
  if (((Flags *)(s + 0x11b14))->active || ((Flags *)(s + 0x1829c))->active)
    return;
  int x = -*(short *)(view + 0x38);
  int y = -*(short *)(view + 0x3a);
  ClampInt_021f384c(&y, -192, 192);
  ClampInt_021f384c(&x, -255, 255);
  *(int *)(gScreens + 196) = x;
  *(int *)(gScreens + 200) = y;
  *(int *)(gScreens + 204) = x;
  *(int *)(gScreens + 208) = y;
}
