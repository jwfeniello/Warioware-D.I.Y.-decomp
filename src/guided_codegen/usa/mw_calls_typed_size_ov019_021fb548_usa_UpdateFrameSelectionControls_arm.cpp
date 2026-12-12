/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameSelectionControls ov019_021fb548_usa_UpdateFrameSelectionControls
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetObjectNameString target_02031018
#define HasObjectAnimationFrames target_0203099c
#define DrawSpriteText_020376c4 target_020376c4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[], *target_021cb850;
u8 *GetMessageString(u8 *, int), *GetObjectNameString(u8 *, int, int);
int HasObjectAnimationFrames(u8 *, int, int);
void DrawSpriteText_020376c4(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    SetEntryAnimation(u8 *, int, int);
}
struct Widget {
  u8 pad[32];
  union {
    u8 flags;
    struct {
      u8 other : 7, disabled : 1;
    };
  };
  u8 rest[335];
  void disable(int value) { disabled = value; }
};
struct ObjectMenu {
  u8 pad[112112];
  Widget items[9];
  u8 gap[62744];
  int index, frame;
};

extern "C" void UpdateFrameSelectionControls(u8 *s) {
  if (!((ObjectMenu *)s)->index) {
    for (int i = 0; i < 5; ++i) {
      Widget *w = ((ObjectMenu *)s)->items + (i + 3);
      w->disable(1);
    }
    SetControlVisibility(s + 0x1c2e0, 0);
    SetEntryAnimation(s + 0x10d60, 0, ((ObjectMenu *)s)->frame + 5);
  } else {
    for (int i = 0; i < 5; ++i) {
      Widget *w = ((ObjectMenu *)s)->items + (i + 3);
      w->disable(0);
    }
    SetControlVisibility(s + 0x1c2e0, 1);
    SetEntryAnimation(s + 0x10d60, 0, ((ObjectMenu *)s)->frame);
  }
}
