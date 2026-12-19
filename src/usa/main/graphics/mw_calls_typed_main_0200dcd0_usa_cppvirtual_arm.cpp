/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDisplayObjectB main_0200dcd0_usa_cppvirtual
#define ConstructSoundPlayer target_02005b54
#define ConstructMotion target_0200ccd0
/* NAMES END */
#include "wwdiy/display.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* CDisplayObject's vtable (gDisplayObjectVtable). */
extern "C" u8 target_020c06dc[];
extern "C" void * ConstructSoundPlayer(...);
extern "C" void * ConstructMotion(...);

/* CDisplayObject's constructor (one of two identical copies): sets the
 * vtable, constructs the motion and the sound handle, then calls RESET
 * (InitWidgetAnimationTracks). */
extern "C" DisplayObject * ConstructDisplayObjectB(DisplayObject *object)
{
  *(u32 *)object = ((u32)target_020c06dc);
  ConstructMotion(object->motion);
  ConstructSoundPlayer(object->sound);
  DISPLAY_VIRTUAL(object)->Reset();
  return object;
}
