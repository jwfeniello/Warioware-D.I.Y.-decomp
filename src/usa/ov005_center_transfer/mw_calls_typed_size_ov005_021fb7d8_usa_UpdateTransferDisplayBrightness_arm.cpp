/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferDisplayBrightness ov005_021fb7d8_usa_UpdateTransferDisplayBrightness
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 gScreens[];

extern "C" void UpdateTransferDisplayBrightness(u8 *s) {
  u8 *display = gScreens;
  if (!s[0x28d2c]) {
    *(int *)(s + 0x28d30) = (*(int *)(display + 0x12c));
    return;
  }
  *(int *)(display + 284) = 31;
  *(int *)(display + 288) = 31;
  *(int *)(display + 212) = 0;
  *(int *)(display + 216) = 0;
  *(int *)(display + 220) = 255;
  *(int *)(display + 224) = 192;
  *(int *)(display + 244) = 31;
  *(u8 *)(display + 248) = 1;
  *(int *)(display + 228) = 1;
  *(int *)(display + 232) = 0;
  *(int *)(display + 236) = 256;
  *(int *)(display + 240) = 192;
  *(int *)(display + 252) = 31;
  *(u8 *)(display + 256) = 1;
  *(int *)(display + 268) = 31;
  *(u8 *)(display + 272) = 0;
  *(int *)(display + 276) = 3;
  *(int *)(display + 280) = 2;
  *(int *)(display + 292) = 16;
  *(int *)(display + 296) = 0;
  int current = *(int *)(display + 0x12c);
  int desired = *(int *)(s + 0x28d30);
  if (desired > current)
    (*(int *)(display + 0x12c)) = current + 1;
  else if (desired < current)
    (*(int *)(display + 0x12c)) = current - 1;
}
