/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpSongGeneratorControls ov018_021f7fec_usa_SetUpSongGeneratorControls
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define StartWidgetMotion target_0200d78c
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define UpdateAnimationTimer target_0200d814
#define EnableButtonAndRefresh target_0200e47c
#define GetArrayElement16 target_02088374
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
struct W {
  u8 raw[368];
};
extern "C" {
extern MemberCallbackRecord target_0220c3dc[];
extern u8 target_0220cb34[], target_0220cb40[], target_0220c634[],
    target_0220c774[], target_0220c8f4[], target_022007c4[], target_0220c574[],
    target_02200d18[];
void LoadTwoResources(void *), LoadScreenTilemap(void *, void *, int, int),
    AttachSpriteWidgetToVector(void *, void *, void *, int, void *, int, int, int),
    SetEntryAnimation(void *, int, int), SetControlVisibility(void *, int),
    UpdateAnimationTimer(void *),
    StartWidgetMotion(void *, unsigned short, int, int, int, int, int),
    EnableButtonAndRefresh(void *), AttachChildToVector_02010eb0(void *, void *);
u8 *GetArrayElement16(int, int);
}
#define I(o) (*(int *)(s + (o)))
#define U(o) (*(unsigned short *)(s + (o)))

extern "C" void SetUpSongGeneratorControls(u8 *s) {
  LoadTwoResources(target_0220cb34);
  LoadScreenTilemap(s + 0xec, target_0220cb40, 0, 0);
  *(u8 **)(s + 0x15c) = s;
  SetControlVisibility(s + 0x104, 0);
  AttachSpriteWidgetToVector(s + 476, s + 692, target_0220c634, 5, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 564) = s;
  SetControlVisibility(s + 476, 0);
  s[1616] = 0;
  for (int i = 0; i < 5; ++i)
    SetEntryAnimation(&((W *)(s + 692))[i], 0, U(0xe4));
  SetEntryAnimation(s + 692, 0, U(0xe4) + 1);
  AttachSpriteWidgetToVector(s + 2532, s + 2748, target_0220c774, 6, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 2620) = s;
  SetControlVisibility(s + 2532, 0);
  s[4040] = 0;
  for (int i = 0; i < 6; ++i)
    SetEntryAnimation(&((W *)(s + 2748))[i], 0, U(0xe4));
  SetEntryAnimation(s + 2748, 0, U(0xe4) + 1);
  AttachSpriteWidgetToVector(s + 4956, s + 5172, target_0220c8f4, 9, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 5044) = s;
  SetControlVisibility(s + 4956, 0);
  s[7568] = 0;
  for (int i = 0; i < 9; ++i)
    SetEntryAnimation(&((W *)(s + 5172))[i], 0, U(0xe4));
  SetEntryAnimation(s + 5172, 0, U(0xe4) + 1);
  AttachSpriteWidgetToVector(s + 8484, s + 8700, target_022007c4, 3, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 8572) = s;
  SetControlVisibility(s + 8484, 0);
  for (int i = 0; i < 3; ++i)
    SetEntryAnimation(&((W *)(s + 8700))[i], 0, U(0xe4));
  u8 *res = *(u8 **)(s + 0x2370);
  unsigned short duration = 30;
  if (res) {
    u8 *obj = GetArrayElement16(I(0xdc), *(unsigned short *)(res + 8));
    int total = 0;
    unsigned short len = *(unsigned short *)obj;
    for (unsigned i = 0; i < len; ++i)
      total += *(unsigned short *)(*(u8 **)(obj + 12) + i * 8 + 4);
    duration = total;
  }
  u8 *track = s + 0x2500;
  if (track) {
    UpdateAnimationTimer(track);
    StartWidgetMotion(track, 0, -1, 256, 0, 0, 0);
    StartWidgetMotion(track, duration, -1, 0, 0, 0, 1);
    StartWidgetMotion(track, duration + 30, -1, 0, 0, 0, 1);
    track[8] &= ~2;
  }
  EnableButtonAndRefresh(s + 0x24dc);
  AttachSpriteWidgetToVector(s + 9804, s + 10020, target_0220c574, 3, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 9892) = s;
  SetControlVisibility(s + 9804, 0);
  for (int i = 0; i < 3; ++i)
    SetEntryAnimation(&((W *)(s + 10020))[i], 0, U(0xe4));
  *(MemberCallbackRecord *)(s + 10128) = target_0220c3dc[25];
  *(MemberCallbackRecord *)(s + 10144) = target_0220c3dc[31];
  *(MemberCallbackRecord *)(s + 10152) = target_0220c3dc[15];
  *(MemberCallbackRecord *)(s + 10120) = target_0220c3dc[28];
  AttachSpriteWidgetToVector(s + 11124, s + 11340, target_02200d18, 6, s, I(0xd8), I(0xdc),
                  U(0xe0));
  *(u8 **)(s + 11212) = s;
  SetControlVisibility(s + 11124, 0);
  for (int i = 0; i < 6; ++i)
    SetEntryAnimation(&((W *)(s + 11340))[i], 0, U(0xe4));
  AttachChildToVector_02010eb0(s + 0x104, s + 476);
  AttachChildToVector_02010eb0(s + 0x104, s + 2532);
  AttachChildToVector_02010eb0(s + 0x104, s + 4956);
  AttachChildToVector_02010eb0(s + 0x104, s + 8484);
  AttachChildToVector_02010eb0(s + 0x104, s + 9804);
  AttachChildToVector_02010eb0(s + 0x104, s + 11124);
  AttachChildToVector_02010eb0(s, s + 0x104);
}
