/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveFrameResizeCursorWithButtons ov017_021fabe4_usa_MoveFrameResizeCursorWithButtons
#define GetObjectAnimationByte target_02030fec
#define ClampS16_021faa54 target_021faa54
#define RenderResizedFramePreview_021fde64 target_021fde64
#define PlaySoundEffect target_02005ba4
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 low : 6, disabled : 1, high : 1;
};
extern "C" {
extern u8 target_021cad24[], target_020c975c[];
extern int target_021a2c64, target_021a2ba4;
u8 GetObjectAnimationByte(u8 *, int);
void ClampS16_021faa54(short *, short, short), RenderResizedFramePreview_021fde64(u8 *, int),
    PlaySoundEffect(u8 *, int), ApplySpriteOnce(u8 *, int),
    StopSoundHandle_02005be0(u8 *, int);
}

extern "C" void MoveFrameResizeCursorWithButtons(u8 *s,
                                                                    u8 *w) {
  if (((Flags *)(w + 0x21))->disabled)
    return;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int dest = GetObjectAnimationByte(*owner, target_021a2c64),
      source = GetObjectAnimationByte(*owner, target_021a2ba4);
  int keys = target_020c975c[120] ? *(volatile int *)(target_020c975c + 8) : 0;
  short x = *(short *)(w + 56), y = *(volatile short *)(w + 58);
  int step =
      ((target_020c975c[120] ? *(int *)target_020c975c : 0) & 0x300) ? 8 : 1;
  if ((keys & 64) || (keys & 1024))
    y -= step;
  if ((keys & 128) || (keys & 2))
    y += step;
  if ((keys & 16) || (keys & 1))
    x += step;
  if ((keys & 32) || (keys & 2048))
    x -= step;
  if (x != *(short *)(w + 56) || y != *(short *)(w + 58)) {
    if (step == 8) {
      x = (x + 4) & ~7;
      y = (y + 4) & ~7;
    }
    int range = dest + 2 + source;
    int hi = range * 8, lo = -range * 8;
    ClampS16_021faa54(&x, lo, hi);
    ClampS16_021faa54(&y, lo, hi);
    *(short *)(w + 56) = x;
    *(short *)(w + 58) = y;
    if (dest > source) {
      *(short *)(s + 0x8ca8) = x;
      *(short *)(s + 0x8caa) = y;
    }
    RenderResizedFramePreview_021fde64(s, dest);
    ApplySpriteOnce(s + 0x2670, 47);
  } else {
    if ((target_020c975c[120] ? *(int *)target_020c975c : 0) & 0xcf3)
      return;
    if (s[0x2674])
      PlaySoundEffect(s + 0x2668, 48);
    StopSoundHandle_02005be0(s + 0x2670, 0);
  }
}
