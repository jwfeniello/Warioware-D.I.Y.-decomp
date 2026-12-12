/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragFrameResizeCursor ov017_021fa8dc_usa_DragFrameResizeCursor
#define GetObjectAnimationByte target_02030fec
#define GetTouchHistoryEntry target_02005950
#define ClampS16_021faa54 target_021faa54
#define RenderResizedFramePreview_021fde64 target_021fde64
#define ApplySpriteOnce target_02005bbc
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 low : 6, drag : 1, high : 1;
};
struct Point {
  unsigned short x, y;
};
extern "C" {
extern u8 target_021cad24[], target_020c97d8[], target_020c975c[];
extern int target_021a2c64, target_021a2ba4;
u8 GetObjectAnimationByte(u8 *, int);
volatile Point *GetTouchHistoryEntry(u8 *, int);
void ClampS16_021faa54(short *, short, short);
}
extern "C" {
void RenderResizedFramePreview_021fde64(u8 *, int), ApplySpriteOnce(u8 *, int);
}

extern "C" void DragFrameResizeCursor(u8 *scene,
                                                         u8 *widget) {
  if (((Flags *)(widget + 33))->drag) {
    u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
    int dest = GetObjectAnimationByte(*owner, target_021a2c64);
    int source = GetObjectAnimationByte(*owner, target_021a2ba4);
    int touch = widget[30];
    int bx = *(short *)(widget + 84);
    int ax = *(short *)(widget + 20);
    short x = GetTouchHistoryEntry(target_020c97d8, touch)->x - (ax + bx);
    int by = *(short *)(widget + 86);
    int ay = *(short *)(widget + 22);
    volatile short y = GetTouchHistoryEntry(target_020c97d8, touch)->y - (ay + by);
    if ((*(volatile u8 *)(target_020c975c + 120) ? *(int *)target_020c975c
                                                 : 0) &
        0x300) {
      x = (x + 4) & ~7;
      y = (y + 4) & ~7;
    }
    int max = (dest + 2 + source) * 8, min = -(dest + 2 + source) * 8;
    ClampS16_021faa54((short *)&x, min, max);
    ClampS16_021faa54((short *)&y, min, max);
    *(short *)(widget + 56) = x;
    *(short *)(widget + 58) = y;
    if (dest > source) {
      *(short *)(scene + 0x8ca8) = x;
      *(short *)(scene + 0x8caa) = y;
    }
    RenderResizedFramePreview_021fde64(scene, dest);
    ApplySpriteOnce(scene + 0x2670, 47);
  }
}
