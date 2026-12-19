/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsStoreStepBlocked ov005_021fc1f4_usa_typed
#define CanRunStep target_021fc1d8
#define IsWifiBusy target_022012ec
#define IsPackStepBlocked target_02203548
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern int CanRunStep();
extern int IsWifiBusy();
extern int IsPackStepBlocked();
extern void target_021f2db0();         /* StepStoreDownload */
/* gCenterWork, read through its plain address. */
#define WORK (*(CenterWork **)0x21a2b90u)

/* Whether the store has to wait before the next request: the page is
 * changing, something is being loaded or unpacked, or the worker is busy. A
 * list of games being downloaded is moved on meanwhile. */
int  IsStoreStepBlocked(CenterScene *scene)
{
  if ( CanRunStep(scene) == 0 )
    return 1;
  if ( scene->saveIdle == 0 )
    return 1;
  if ( WORK->store.loading != 0 )
  {
    target_021f2db0(scene, 1);
    return 1;
  }
  else if ( IsPackStepBlocked(scene) != 0 )
  {
    return 1;
  }
  else
  {
    return IsWifiBusy((int)scene);
  }
}
