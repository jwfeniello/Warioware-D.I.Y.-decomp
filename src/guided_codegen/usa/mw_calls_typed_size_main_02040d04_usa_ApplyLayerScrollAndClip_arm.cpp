/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyLayerScrollAndClip main_02040d04_usa_ApplyLayerScrollAndClip
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
struct Rectangle {
  int left, top, right, bottom;
};
struct Point {
  int x, y;
};
struct DisplayState {
  u8 pad[0x138];
  unsigned layers;
  u8 reserved[0xa0];
  Point scroll[4];
  Rectangle clip[2];
};
extern "C" {
extern DisplayState gScreens;
int GetAbsoluteX(u8 *), GetAbsoluteY(u8 *);
}

extern "C" void ApplyLayerScrollAndClip(u8 *control,
                                                          u8 *object) {
  DisplayState *display = &gScreens;
  unsigned config = *(unsigned *)(control + 0xd8);
  if (!(config & 32))
    return;
  switch (config & 3) {
  case 0:
    display->layers |= 1;
    display->scroll[0].x = -GetAbsoluteX(object);
    display->scroll[0].y = -GetAbsoluteY(object);
    break;
  case 1:
    display->layers |= 2;
    display->scroll[1].x = -GetAbsoluteX(object);
    display->scroll[1].y = -GetAbsoluteY(object);
    break;
  case 2:
    display->layers |= 4;
    display->scroll[2].x = -GetAbsoluteX(object);
    display->scroll[2].y = -GetAbsoluteY(object);
    break;
  case 3:
    display->layers |= 8;
    display->scroll[3].x = -GetAbsoluteX(object);
    display->scroll[3].y = -GetAbsoluteY(object);
    break;
  }
  int x = *(short *)(object + 0x38);
  int high = *(int *)(control + 0x1b8) - 1;
  int low = *(int *)(control + 0x1b4);
  if (x < low)
    x = low;
  if (x > high)
    x = high;
  switch (*(int *)(control + 0x1b0)) {
  case 1:
    display->clip[0].left = x;
    display->clip[0].right = *(int *)(control + 0x1b8);
    display->clip[0].top = *(int *)(control + 0x1bc);
    display->clip[0].bottom = *(int *)(control + 0x1c0);
    break;
  case 2:
    display->clip[1].left = x;
    display->clip[1].right = *(int *)(control + 0x1b8);
    display->clip[1].top = *(int *)(control + 0x1bc);
    display->clip[1].bottom = *(int *)(control + 0x1c0);
    break;
  }
}
