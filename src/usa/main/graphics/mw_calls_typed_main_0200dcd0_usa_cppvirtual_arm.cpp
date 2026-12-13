/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDisplayObjectB main_0200dcd0_usa_cppvirtual
#define InitSoundHandle target_02005b54
#define ConstructAnimation target_0200ccd0
/* NAMES END */
#include "wwdiy/display.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* CDisplayObject's vtable (data_020c06dc). */
extern "C" u8 target_020c06dc[];
extern "C" void * InitSoundHandle(...);
extern "C" void * ConstructAnimation(...);

/* CDisplayObject's constructor (one of two identical copies): sets the
 * vtable, constructs the motion and the sound handle, then calls RESET
 * (InitWidgetAnimationTracks). */
extern "C" DisplayObject * ConstructDisplayObjectB(DisplayObject *object)
{
  *(u32 *)object = ((u32)target_020c06dc);
  ConstructAnimation(object->motion);
  InitSoundHandle(object->sound);
  DISPLAY_VIRTUAL(object)->Reset();
  return object;
}
