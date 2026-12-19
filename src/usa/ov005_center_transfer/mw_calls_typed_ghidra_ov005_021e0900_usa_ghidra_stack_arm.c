/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutDownCenterScene ov005_021e0900_usa_ghidra_stack
#define FreeHeapLocked target_0200274c
#define gSound target_020ca010
#define gMpMgr target_021a2b34
#define StopSoundEffect target_02005bb0
#define SetMasterVolume target_0200620c
#define ShutDownMpSession target_0201db08
#define AbortShelfLoad target_020402b8
#define ReleaseCenterNetwork target_021e0aa8
#define FreeCenterScreen target_021e3c58
#define FreeCenterSprites target_021e3e18
/* NAMES END */
#include "wwdiy/center.h"
extern int gCenterEntry;
extern unsigned char gSound[];
extern unsigned char target_0219f010[];    /* + 0xDC: the master volume */
extern unsigned char gMpMgr[];
extern void FreeHeapLocked();
extern void StopSoundEffect();
extern void SetMasterVolume();
extern void ShutDownMpSession();
extern void AbortShelfLoad();
extern void ReleaseCenterNetwork();
extern void FreeCenterScreen();
extern void FreeCenterSprites();

/* What both destructors do first: frees the screen, ends the sounds, the
 * wireless and a load that still runs. The network part goes too, unless
 * the player only tries a product and will be back. */
void ShutDownCenterScene(CenterScene *scene)
{
  FreeCenterScreen(scene);
  StopSoundEffect(scene->soundA, 0xf);
  SetMasterVolume((void *)((unsigned int)gSound), (*(int *)(target_0219f010 + 0xdc)), 0);
  ShutDownMpSession((*(unsigned int **)gMpMgr));
  AbortShelfLoad((int)&scene->shelf);
  FreeCenterSprites(scene);
  if (scene->ownName != 0) {
    FreeHeapLocked();
    scene->ownName = 0;
  }
  if (scene->partnerName != 0) {
    FreeHeapLocked();
    scene->partnerName = 0;
  }
  if (gCenterEntry == CENTER_ENTRY_START) {
    ReleaseCenterNetwork();
    return;
  }
  return;
}
