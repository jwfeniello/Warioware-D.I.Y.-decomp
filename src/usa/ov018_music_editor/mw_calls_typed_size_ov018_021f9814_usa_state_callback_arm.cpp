/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmGeneratorOptionsAndRandomize ov018_021f9814_usa_state_callback
#define gRandom target_01ffe200
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoIMenuBase target_020c165c
#define NextMicrogameRandomValue target_01ff8024
#define RuntimeU32Div target_020b4174
#define __dynamic_cast target_020b6384
#define PlaySoundEffect target_02005ba4
#define CancelPromptWindow target_020387d4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
/* The receiver of the panel's callbacks; a MusicCallback holds a member
 * function pointer of this shape. */
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
/* Calls panel callback `field` on the panel's parent, if both are set. */
#define CALL_PANEL_CALLBACK(panel, field)                                       \
  {                                                                            \
    Receiver *obj = (Receiver *)(panel)->parent;                               \
    if (obj && (*(Callback *)&(panel)->field))                                 \
      (obj->*(*(Callback *)&(panel)->field))(panel);                           \
  }
extern "C" u8 gRandom[], gTypeInfoCDisplayObject[], gTypeInfoIMenuBase[], target_0220c3dc[];
extern "C" unsigned NextMicrogameRandomValue(void *);
/* Quotient in the low word, remainder in the high word (r1). */
extern "C" unsigned long long RuntimeU32Div(unsigned, unsigned);
extern "C" u8 *__dynamic_cast(void *, void *, void *, int);
extern "C" void PlaySoundEffect(void *, int), CancelPromptWindow(void *);
#define RANDOM_BELOW(n) (RuntimeU32Div(NextMicrogameRandomValue(gRandom), (n)) >> 32)

/* Confirms the generator options: plays sound 7, calls onStep on the
 * parent, picks a random style (0-5) and level (0-2) unless the first
 * prompt chose "chosen" (randomOptions[2].value 1), then hides the
 * parent's prompt controls and gives the parent (class 020c165c) the
 * callback at 0220c3dc + 0x20 at its +0x158. */
extern "C" void ConfirmGeneratorOptionsAndRandomize(SongGeneratorPanel *panel) {
  PlaySoundEffect(&panel->sound, 7);
  CALL_PANEL_CALLBACK(panel, onStep)
  if (!panel->randomOptions[2].value) {
    panel->style = RANDOM_BELOW(GENERATOR_STYLES);
    panel->level = RANDOM_BELOW(GENERATOR_LEVELS);
  }
  u8 *p = (u8 *)panel->parent;
  if (p)
    p = __dynamic_cast(p, gTypeInfoCDisplayObject, gTypeInfoIMenuBase, -1);
  if (p) {
    CancelPromptWindow(p);
    *(Callback *)(p + 0x158) = *(Callback *)(target_0220c3dc + 0x20);
  }
}
