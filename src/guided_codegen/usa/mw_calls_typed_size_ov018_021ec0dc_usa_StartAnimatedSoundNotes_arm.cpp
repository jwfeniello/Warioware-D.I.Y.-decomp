/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartAnimatedSoundNotes ov018_021ec0dc_usa_StartAnimatedSoundNotes
#define StartWidgetMotionDefault target_0200d75c
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define AverageMicrogameRandomRange target_01ff80d8
#define SetControlVisibility target_0200ea20
#define CopyGraphicsDataToVram target_02008f1c
#define RestartControlAnimation target_0200f274
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
struct W {
  u8 bytes[368];
};
extern "C" {
extern CB target_02207820[];
extern u8 target_021a0ad0[], target_01ffe200[];
extern const short target_021fb10a[];
int RandomRangeInclusive_01ff80b4(u8 *, int, int), AverageMicrogameRandomRange(u8 *, int, int, int);
void CopyGraphicsDataToVram(u8 *, int, void *, int, int), RestartControlAnimation(u8 *, int),
    SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short),
    UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, unsigned short, short, short, short, int);
}

extern "C" void StartAnimatedSoundNotes(u8 *s) {
  CopyGraphicsDataToVram(target_021a0ad0, 0, *(void **)(s + 0x2550), 0,
                  *(unsigned short *)(s + 0x2554));
  CB a = target_02207820[56];
  a.encodedThisAdjustment -= 112;
  *(CB *)(s + 0x94) = a;
  RestartControlAnimation(s + 56, 60);
  CB b = target_02207820[55];
  b.encodedThisAdjustment -= 112;
  *(CB *)(s + 0xec) = b;
  s[88] |= 128;
  SetControlVisibility(s + 0x1cf5c, 0);
  SetControlVisibility(s + 0x1f424, 1);
  for (int i = 0; i < 10; ++i) {
    int t = RandomRangeInclusive_01ff80b4(target_01ffe200, -10, 10);
    short x = AverageMicrogameRandomRange(target_01ffe200, 60, 180, 3);
    short y = AverageMicrogameRandomRange(target_01ffe200, 24, 144, 3);
    u8 *p = s + i * 368;
    u8 *w = s + 0x1f4fc + i * 368;
    *(short *)(p + 0x1f510) = 0;
    *(short *)(p + 0x1f512) = 0;
    SetSpriteAnimationIndex(w + 200, RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 2) + 373);
    UpdateAnimationTimer(w + 36);
    StartWidgetMotionDefault(w + 36, 0, -1, x, y, 1);
    StartWidgetMotionDefault(w + 36, t + 25, 376, x, y, 5);
    StartWidgetMotionDefault(w + 36, t + 35, 377, 12, target_021fb10a[i], 1);
  }
}
