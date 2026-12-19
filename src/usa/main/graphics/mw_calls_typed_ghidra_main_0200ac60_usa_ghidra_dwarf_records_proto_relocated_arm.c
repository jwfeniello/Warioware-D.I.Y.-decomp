/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitOamSystem main_0200ac60_usa_ghidra_dwarf_records_proto_relocated
#define NNS_G2dInitOamManagerModule target_02088a40_a0
#define NNS_G2dGetOamManExInstance target_02089220_a7
#define NNS_G2dSetOamManExEntryFunctions target_02089290_a2
#define NNS_G2dGetNewOamManagerInstanceAsFastTransferMode target_02088b00_a4
#define GetMainOamCapacity target_0200b438
#define GetSubOamCapacity target_0200b44c
#define GetMainAffineCapacity target_0200b460
#define GetSubAffineCapacity target_0200b474
#define AddMainOamEntry target_0200b488
#define AddSubOamEntry target_0200b4a4
#define AddMainAffineEntry target_0200b4c0
#define AddSubAffineEntry target_0200b4d8
/* NAMES END */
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
