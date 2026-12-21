#include "wwdiy/widget.h"

/* NitroSystem calls, by their probable SDK names:
 * NNS_G2dInitOamManagerModule NNS_G2dInitOamManagerModule, NNS_G2dGetOamManExInstance
 * NNS_G2dGetNewManExInstance, NNS_G2dSetOamManExEntryFunctions
 * NNS_G2dSetManExCallBackFunc. */
extern int NNS_G2dInitOamManagerModule(void);
extern int NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(OamManager *manager, short first, int count, int type);
extern int NNS_G2dGetOamManExInstance(OamManagerEx *manager, void *orders, int orderCount, int chunkCount,
                          void *chunks, int affineCount, void *affines);
extern int NNS_G2dSetOamManExEntryFunctions(OamManagerEx *manager, OamCallbacks *callbacks);
extern void GetMainOamCapacity();
extern void GetSubOamCapacity();
extern void GetMainAffineCapacity();
extern void GetSubAffineCapacity();
extern void AddMainOamEntry();
extern void AddSubOamEntry();
extern void AddMainAffineEntry();
extern void AddSubAffineEntry();

/* Sets up gOamSystem: the two OAM managers (OAM_ENTRIES entries each, main
 * and sub), the two extended managers with their order tables, chunks and
 * affine buffers, whose callbacks enter the entries in the managers of
 * the same engine, and an empty upload queue. */
void InitOamSystem(OamSystem *system)
{
  OamCallbacks callbacks;

  NNS_G2dInitOamManagerModule();
  NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(&system->managers[SCREEN_MAIN], 0, OAM_ENTRIES, 0);
  NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(&system->managers[SCREEN_SUB], 0, OAM_ENTRIES, 1);
  NNS_G2dGetOamManExInstance(&system->managersEx[SCREEN_MAIN], system->orders[SCREEN_MAIN], OAM_ORDERS,
                 OAM_ENTRIES, system->chunks[SCREEN_MAIN], 32, system->affines[SCREEN_MAIN]);
  NNS_G2dGetOamManExInstance(&system->managersEx[SCREEN_SUB], system->orders[SCREEN_SUB], OAM_ORDERS,
                 OAM_ENTRIES, system->chunks[SCREEN_SUB], 32, system->affines[SCREEN_SUB]);
  callbacks.getOamCapacity = (void *)GetMainOamCapacity;
  callbacks.getAffineCapacity = (void *)GetMainAffineCapacity;
  callbacks.entryOam = (void *)AddMainOamEntry;
  callbacks.entryAffine = (void *)AddMainAffineEntry;
  NNS_G2dSetOamManExEntryFunctions(&system->managersEx[SCREEN_MAIN], &callbacks);
  callbacks.getOamCapacity = (void *)GetSubOamCapacity;
  callbacks.getAffineCapacity = (void *)GetSubAffineCapacity;
  callbacks.entryOam = (void *)AddSubOamEntry;
  callbacks.entryAffine = (void *)AddSubAffineEntry;
  NNS_G2dSetOamManExEntryFunctions(&system->managersEx[SCREEN_SUB], &callbacks);
  system->uploadCount = 0;
  return;
}
