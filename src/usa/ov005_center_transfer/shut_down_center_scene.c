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
