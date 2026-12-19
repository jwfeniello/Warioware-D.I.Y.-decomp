/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetKindIndex target_0220247c
#define gSaveManager target_021a2d24
#define MI_CpuCopy8 target_020956d8
#define SetControlVisibility target_0200ea20
#define MI_CpuFill8 target_0209561c
#define PrepareExtraShelfSlot target_0202b428
#define SetBoardScreen target_021fa784
#define SetCaseKind target_020422a8
#define SetUpShelf target_0203f134
#define ShowCatalogOwner target_02201dd8
#define IsTouchScreenDark target_022028e4
#define UpdateShelfButtons target_021fcf48
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
typedef int s32;
#define gShelfHeaders target_021c5d28  /* gSaveManager.headers */
extern "C" {
extern u8 gShelfHeaders[];
extern u8 gSaveManager[];
extern SceneCallback gCenterSteps[];
void MI_CpuFill8(void *, int, int);
void MI_CpuCopy8(void *, void *, int);
int GetKindIndex(int kind);
void PrepareExtraShelfSlot(void *, int kind);
void SetBoardScreen(CenterScene *, int);
void SetCaseKind(CreationCase *, int kind);
void SetControlVisibility(void *, int);
void SetUpShelf(Shelf *, int source, int slot, int, void *frame, int, int, int,
                     int onDrop, int, int onLoaded, int, int onLoadStart, int);
void ShowCatalogOwner(CenterScene *, int own);
int IsTouchScreenDark(CenterScene *);
void UpdateShelfButtons(CenterScene *, int, int);
}

/* OpenShelf: shows the shelf with the products of one kind.
 *   own       the player's shelf; else the partner's catalog (catalogData)
 *   stocking  a received product waits in the extra slot to be dragged to the
 *             shelf
 *   slot      the slot selected at first, -1 none
 * With shelfExtraHeader set, the shelf shows just that product (a Storage
 * Crate's). The headers shown are put where the shelf reads them, in the save
 * manager. The shelf's callbacks turn off and on the buttons around a
 * product's loading. */
extern "C" void ov005_021fcbf4_usa_Function(CenterScene *scene, int stocking, int own, int kind,
                                            int slot) {
  int connection = scene->connection;
  int canDrag = 1;
  void *frame;
  int loadStart, loadStartAdjust, loaded, loadedAdjust, drop, dropAdjust;
  if (!(connection == CENTER_CONNECTION_DS || connection == CENTER_CONNECTION_WII) && scene->shelfExtraHeader == 0)
    canDrag = 0;
  scene->saveIdle = 0;
  scene->ownShelf = own;
  scene->previewKind = kind;
  scene->stocking = stocking;
  scene->shelfActive = 1;
  if (stocking != 0)
    canDrag = 0;
  if (scene->shelfExtraHeader != 0) {
    MI_CpuFill8(gShelfHeaders, 0, CENTER_CATALOG_SIZE);
    MI_CpuCopy8(*(void **)&scene->shelfExtraHeader, gShelfHeaders, SAVE_HEADER_SIZE);
  } else {
    MI_CpuCopy8((void *)(kind * CENTER_CATALOG_SIZE + *(s32 *)&scene->catalogData), gShelfHeaders,
                    CENTER_CATALOG_SIZE);
  }
  if (stocking != 0)
    PrepareExtraShelfSlot(gSaveManager, GetKindIndex(kind));
  SetBoardScreen(scene, CENTER_LAYOUT_SHELF);
  SetCaseKind(&scene->packageCase, GetKindIndex(kind));
  scene->shelf.kind = GetKindIndex(kind);
  scene->shelf.onLoadStart.function = loadStart = gCenterSteps[179] /* OnShelfLoadStart */.function;
  scene->shelf.onLoadStart.adjust = loadStartAdjust = gCenterSteps[179].adjust - SCENE_CALLBACK_ADJUST;
  scene->shelf.onLoaded.function = loaded = gCenterSteps[182] /* OnShelfLoaded */.function;
  scene->shelf.onLoaded.adjust = loadedAdjust = gCenterSteps[182].adjust - SCENE_CALLBACK_ADJUST;
  scene->shelf.onDrop.function = drop = gCenterSteps[186] /* DoNothing_021fd1dc */.function;
  scene->shelf.onDrop.adjust = dropAdjust = gCenterSteps[186].adjust - SCENE_CALLBACK_ADJUST;
  scene->shelf.extraSlotEnabled = stocking;
  SetControlVisibility(&scene->shelf.sprite9534, (u8)stocking);
  scene->shelf.dragEnabled = stocking;
  *(s32 *)&scene->shelf.unknown99A4 = own;
  scene->shelf.unknown99A1 = scene->connection == CENTER_CONNECTION_WII;
  if (own != 0)
    frame = stocking != 0 ? &scene->catalogMine1 : &scene->catalogMine0;
  else
    frame = &scene->catalogOther;
  SetUpShelf(&scene->shelf, own != 0 ? 0 : 2, slot & ~(slot >> 31), -1, frame, 0,
                  (unsigned)slot >> 31, canDrag, drop, dropAdjust, loaded, loadedAdjust, loadStart, loadStartAdjust);
  SetControlVisibility(&scene->shelf, 1);
  if (scene->shelf.selected < 0)
    scene->saveIdle = 1;
  ShowCatalogOwner(scene, own);
  UpdateShelfButtons(scene, IsTouchScreenDark(scene), 0);
}
