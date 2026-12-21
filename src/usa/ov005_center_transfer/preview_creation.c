#include "wwdiy/center_exchange.h"
typedef unsigned int uint;
extern int StartCreationLoad(uint *, int buffer, int kind, int source, int slot);
extern int GetKindIndex(int);
extern unsigned char gSaveManager[];
extern unsigned char gSaveWorkBuffer[];
extern void SetCaseKind(CreationCase *, int);
extern void ShowCase(CenterScene *, int, int, uint source);

/* Shows the case of a creation of this save and loads it from the card.
 * While another one is being loaded, the request waits its turn. */
void PreviewCreation(CenterScene *scene, int kind, int slot, uint source)
{
  int answer;
  uint loadSlotCopy;

  if (scene->caseLoading != '\0') {
    scene->queuedKind = kind;
    scene->queuedSlot = slot;
    scene->queuedSource = scene->loadSource;
    scene->caseCancelled = '\0';
    return;
  }
  answer = GetKindIndex(kind);
  SetCaseKind(&scene->packageCase, answer);
  ShowCase(scene, 1, 0, source);
  scene->loadKind = kind;
  scene->loadSlot = slot;
  scene->loadSource = source;
  scene->caseCancelled = '\0';
  loadSlotCopy = scene->loadSlot;
  answer = GetKindIndex(scene->loadKind);
  answer = StartCreationLoad((uint *)((uint)gSaveManager),((uint)gSaveWorkBuffer),answer,0,loadSlotCopy);
  if (answer == 0) {
    return;
  }
  scene->caseLoading = '\x01';
  scene->saveIdle = '\0';
  scene->thumbnailDelay = 0x14;
  return;
}
