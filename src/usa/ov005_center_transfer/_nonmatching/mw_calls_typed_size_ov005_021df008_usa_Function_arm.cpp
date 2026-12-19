/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCenterScene ov005_021df008_usa_Function
#define ConstructCenterList target_021def14
#define ConstructTilemap target_02008c18
#define ConstructSpriteB target_02011758
#define ConstructDisplayObjectB target_0200dcd0
#define ConstructImageBuffer target_01ff81c4
#define ConstructArrayElements target_020b5f70
#define ConstructSoundPlayer target_02005b54
#define ConstructSavingWindow target_02039e10
#define AllocWithFlags target_02002730
#define DestructSprite target_02012898
#define DestructShelfMedia target_0203d6e4
#define OS_GetMacAddress target_02094c8c
#define ExpandTextMarkers target_0200c084
#define gCenterVtables target_02206464
#define gCenterVtable target_02206e84
#define gCenterControlVtable target_02206ee4
#define gCenterTaskVtable target_02206f54
#define DestructTilemap target_02008c44
#define ConstructDisplayFade target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructShelfMedia target_0203d4f4
#define ConstructShelf target_0203d560
#define ConstructCaseBase target_02040814
#define ConstructCenterLink target_021def48
#define ConstructTask target_0200138c
#define OperatorNew target_02002840
#define InitTextStringBuffer target_0200c034
#define MI_CpuFill8 target_0209561c
#define ClearCenterSpriteSet target_021deefc
#define ReplaceCenterLink target_021dfba8
/* NAMES END */
#include "wwdiy/center.h"
typedef unsigned int u32;
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" {
int **ConstructDisplayObjectB(...);
int **ConstructCenterList(...);   /* a MenuList */
int DestructSprite(...);
int DestructShelfMedia(...);
int OS_GetMacAddress(...);
signed char *ExpandTextMarkers(...);
/* CCenter's vtables: the table of them, the scene, its control, its task. */
extern unsigned char gCenterVtables[];
extern unsigned char gCenterVtable[];
extern unsigned char gCenterControlVtable[];
extern unsigned char gCenterTaskVtable[];
extern unsigned char target_022082b0[];    /* "" */
void *ConstructSoundPlayer(...);
void *DestructTilemap(...);
void *ConstructSpriteB(...);
void *ConstructDisplayFade(...);
void *ConstructSceneBase(...);
void *ConstructSavingWindow(...);
void *ConstructShelfMedia(...);
void *ConstructShelf(...);
void *ConstructCaseBase(...);
void *ConstructCenterLink(...);
void ConstructImageBuffer(...);
void ConstructTask(...);
u32 AllocWithFlags(...);
void *OperatorNew(...);
void ConstructTilemap(...);
void InitTextStringBuffer(...);
void MI_CpuFill8(...);
void ConstructArrayElements(...);
void ClearCenterSpriteSet(...);
void ReplaceCenterLink(...);
}

/* Writes the null member pointer; a plain 0 compiles differently. */
#define CLEAR_CALLBACK(field) *reinterpret_cast<Callback *>(&(field)) = 0
#define CONSTRUCT_SPRITES(array) \
  ConstructArrayElements(array, sizeof(array) / sizeof(MenuSprite), sizeof(MenuSprite), \
                         ConstructSpriteB, ((u32)DestructSprite))
#define CONSTRUCT_PRODUCTS(array) \
  ConstructArrayElements(array, sizeof(array) / sizeof(ShelfMedia), sizeof(ShelfMedia), \
                         ConstructShelfMedia, ((u32)DestructShelfMedia))
#define CONSTRUCT_TILEMAPS(array) \
  ConstructArrayElements(array, sizeof(array) / sizeof(BgLayer), sizeof(BgLayer), \
                         ConstructTilemap, ((u32)DestructTilemap))

/* Constructor of CCenter, the Distribution Center: clears every field and
 * constructs the members in the order they lie in CenterScene. The
 * graphics come later (LoadCenterScreen, 0x021e1134). */
extern "C" CenterScene *ConstructCenterScene(CenterScene *scene)
{
  CenterLink *link;
  int i;
  int next;
  CenterLink *built;
  CenterSpriteSet *set;
  void *control;
  unsigned char macAddress[8];

  ConstructTask(scene->task);
  ConstructSceneBase(scene, (unsigned char *)((u32)gCenterVtables));
  scene->base.vtable = gCenterVtable;
  *(void **)&scene->task = gCenterTaskVtable;
  scene->base.control.vtable = gCenterControlVtable;
  set = scene->spriteSets;
  do {
    ClearCenterSpriteSet(set);
    set = set + 1;
  } while ((unsigned char *)set < (unsigned char *)&scene->sortTable);
  scene->sortTable = 0;
  scene->sortTableSize = 0;
  scene->loaded = 0;
  scene->timer = 0;
  scene->unknown2538 = 0;
  CLEAR_CALLBACK(scene->page);
  CLEAR_CALLBACK(scene->nextPage);
  scene->nextPageFirst = 0;
  scene->stepRan = 0;
  scene->stepSet = 0;
  scene->quietButtons = 0;
  scene->unknown2550 = 0;
  scene->saveIdle = 1;
  scene->thumbnailSource = 0;
  scene->unknown2558 = 0;
  scene->focused = 0;
  CLEAR_CALLBACK(scene->onShelfBack);
  CLEAR_CALLBACK(scene->onStocked);
  CLEAR_CALLBACK(scene->onPicked2);
  CLEAR_CALLBACK(scene->onPicked3);
  CLEAR_CALLBACK(scene->onShelfOk);
  CLEAR_CALLBACK(scene->requestStep);
  CLEAR_CALLBACK(scene->afterDisconnect);
  scene->unknown25A0 = 0;
  scene->isHost = 0;
  scene->partnerRow = 0;
  scene->choosingBox = 0;
  scene->keepShelf = 0;
  scene->sending = 0;
  scene->ownShelf = 0;
  scene->stocking = 0;
  scene->requestOpen = 0;
  scene->partnerWasFirst = 0;
  scene->tellRequestWasFirst = 0;
  scene->partnerCommand = 0;
  scene->answeringRequest = 0;
  scene->sendsCatalog = 0;
  scene->productKind = 0;
  scene->productSpace = 0;
  scene->productSlot = 0;
  scene->accepted = 0;
  scene->kindTab = 0;
  scene->previewKind = 0;
  scene->shelfKind = 0;
  scene->shelfSlot = 0;
  scene->savingKind = 0;
  scene->storeListDirty = 0;
  scene->sortArrowFlip = 0;
  scene->shelfActive = 1;
  scene->noticeOnEntry = 0;
  scene->noticePage = 0;
  scene->connection = 0;
  scene->wiiChoice = 0;
  scene->wfcChoice = 0;
  scene->storeChoice = 0;
  scene->inWarehouse = 0;
  scene->inStore = 0;
  scene->signalOfWifi = 0;
  scene->caseTurned = 0;
  scene->thumbnailDelay = 0;
  scene->deliveryRoute = 0;
  CLEAR_CALLBACK(scene->afterDelivery);
  scene->streetScroll = 0;
  scene->carrierX = 0;
  scene->carrierAcceleration = 0;
  scene->deliveryTotal = 0;
  scene->deliveryDone = 0;
  scene->deliveryTimed = 0;
  scene->deliveryReturns = 0;
  scene->deliveryLoaded = 0;
  scene->deliveryArrived = 0;
  scene->deliveryShown = 0;
  scene->deliveryFailed = 0;
  ConstructCenterList(&scene->root);
  ConstructCenterList(&scene->topList);
  CONSTRUCT_SPRITES(scene->topSprites);
  ConstructCenterList(&scene->noticeList);
  CONSTRUCT_SPRITES(scene->noticeSprites);
  ConstructCenterList(&scene->shelfInfoList);
  CONSTRUCT_SPRITES(scene->shelfInfoSprites);
  CONSTRUCT_SPRITES(scene->untilDigits);
  CONSTRUCT_SPRITES(scene->shippedDigits);
  ConstructCenterList(&scene->titleList);
  CONSTRUCT_SPRITES(scene->titleSprites);
  ConstructCenterList(&scene->footerList);
  CONSTRUCT_SPRITES(scene->footerButtons);
  ConstructCenterList(&scene->boardList);
  ConstructCenterList(&scene->paperList);
  ConstructCenterList(&scene->crateList);
  CONSTRUCT_SPRITES(scene->cards);
  ConstructCenterList(&scene->friendChoiceList);
  CONSTRUCT_SPRITES(scene->friendChoices);
  ConstructCenterList(&scene->friendList);
  CONSTRUCT_SPRITES(scene->friendRows);
  CONSTRUCT_SPRITES(scene->friendMarks);
  CONSTRUCT_SPRITES(scene->friendNumbers);
  CONSTRUCT_SPRITES(scene->friendCrateIcons);
  ConstructCenterList(&scene->friendPageList);
  CONSTRUCT_SPRITES(scene->friendPageTabs);
  CONSTRUCT_SPRITES(scene->friendPageNumbers);
  ConstructCenterList(&scene->choiceList);
  CONSTRUCT_SPRITES(scene->choiceSprites);
  ConstructCenterList(&scene->kindTabList);
  CONSTRUCT_SPRITES(scene->kindTabs);
  CONSTRUCT_PRODUCTS(scene->crateItems);
  CONSTRUCT_SPRITES(scene->crateEmptyMarks);
  ConstructCenterList(&scene->storeList);
  CONSTRUCT_SPRITES(scene->storeSprites);
  ConstructCenterList(&scene->storeDigitList);
  CONSTRUCT_SPRITES(scene->storeDigits);
  ConstructCenterList(&scene->storeRowList);
  ConstructCenterList(&scene->storeRowContents);
  CONSTRUCT_SPRITES(scene->storeRows);
  CONSTRUCT_PRODUCTS(scene->storeItems);
  CONSTRUCT_SPRITES(scene->storeLoadingMarks);
  CONSTRUCT_SPRITES(scene->storeRowSprites);
  ConstructCenterList(&scene->storeCountList);
  CONSTRUCT_SPRITES(scene->storeCountDigits);
  ConstructSpriteB(&scene->enteredStamp);
  ConstructCenterList(&scene->bioList);
  ConstructSpriteB(&scene->bioFace);
  ConstructSpriteB(&scene->bioText);
  ConstructCenterList(&scene->sortList);
  ConstructCenterList(&scene->sortRowList);
  CONSTRUCT_SPRITES(scene->sortRows);
  CONSTRUCT_SPRITES(scene->sortLabels);
  ConstructSpriteB(&scene->sortArrow);
  ConstructShelf(&scene->shelf);
  scene->keyboard = 0;
  ConstructCaseBase(&scene->packageCase);
  CONSTRUCT_SPRITES(scene->caseSprites);
  ConstructSpriteB(&scene->movingBox);
  ConstructSpriteB(&scene->movingBoxB);
  ConstructCenterList(&scene->carrierList);
  CONSTRUCT_SPRITES(scene->carriers);
  ConstructSavingWindow(&scene->savingWindow);
  ConstructSavingWindow(&scene->savingWindowB);
  CONSTRUCT_SPRITES(scene->wirelessMarks);
  CONSTRUCT_SPRITES(scene->selectionMarks);
  ConstructDisplayObjectB(&scene->control28480);
  ConstructDisplayObjectB(&scene->control28548);
  ConstructDisplayObjectB(&scene->control28610);
  ConstructDisplayObjectB(&scene->control286D8);
  ConstructDisplayFade(&scene->fade);
  CONSTRUCT_TILEMAPS(scene->roomScreens);
  CONSTRUCT_TILEMAPS(scene->screens);
  ConstructTilemap(&scene->frameMine);
  ConstructTilemap(&scene->frameOther);
  ConstructTilemap(&scene->catalogMine0);
  ConstructTilemap(&scene->catalogOther);
  ConstructTilemap(&scene->catalogMine1);
  ConstructTilemap(&scene->titleScreen);
  ConstructTilemap(&scene->baseWindow1);
  ConstructTilemap(&scene->baseWindow2);
  ConstructTilemap(&scene->buffer28B74);
  ConstructImageBuffer(&scene->text28B88);
  ConstructImageBuffer(&scene->text28BD8);
  ConstructImageBuffer(&scene->text28C28);
  ConstructImageBuffer(&scene->text28C78);
  InitTextStringBuffer(&scene->textBuffer);
  scene->topLayout = 3;
  scene->layout = 0;
  scene->topScreenSets = 0;
  scene->boardScreenSets = 0;
  scene->dimmed = 0;
  scene->brightness = 0;
  scene->unknown28D34 = 1;
  CLEAR_CALLBACK(scene->onBoardOut);
  scene->onBoardOutArgument = 0;
  CLEAR_CALLBACK(scene->onPageShown);
  scene->boardPaper = 0;
  scene->heading = 0;
  scene->hint = 0;
  scene->caseLoading = 0;
  scene->casePending = 0;
  scene->caseCancelled = 0;
  scene->loadKind = 3;
  scene->loadSlot = 0;
  scene->loadSource = 0;
  scene->queuedKind = 3;
  scene->queuedSlot = 0;
  scene->queuedSource = 0;
  scene->caseWait = 0;
  scene->caseKind = 3;
  scene->caseSlot = 0;
  scene->caseHasBody = 0;
  scene->caseSource = 0;
  scene->untilMonth = 0;
  scene->untilDay = 0;
  scene->noteChanged = 0;
  scene->shippedCount = 0;
  scene->searchHint = 0;
  scene->hostLabel = 0;
  scene->askText = 0;
  scene->refusedText = 0;
  scene->refusingText = 0;
  scene->startText = 0;
  scene->childAsks = 0;
  CLEAR_CALLBACK(scene->onPartner);
  CLEAR_CALLBACK(scene->onExchanged);
  CLEAR_CALLBACK(scene->onSearchCancel);
  scene->link = 0;
  scene->unknown28E80 = 0;
  scene->watchesLink = 0;
  scene->watchesLinkInput = 0;
  CLEAR_CALLBACK(scene->onLinkLost);
  scene->linkFailed = 0;
  scene->linkErrorShown = 0;
  scene->wiiCommand = 0;
  scene->unknown28E94 = 0;
  scene->unknown28E95 = 0;
  CLEAR_CALLBACK(scene->unknown28E98);
  scene->unknown28EA0 = 0;
  scene->unknown28EA1 = 0;
  scene->catalogData = scene->catalogs;
  scene->shelfExtraHeader = 0;
  scene->ownName = 0;
  scene->partnerName = 0;
  scene->packSource = 0;
  scene->packSize = 0;
  scene->packOffset = 0;
  scene->packTarget = 0;
  scene->transferSize = 0;
  scene->packThreadStarted = 0;
  ConstructSoundPlayer(scene->soundA);
  ConstructSoundPlayer(scene->soundB);
  scene->soundDelay = 0;
  scene->delayedSound = 0;
  scene->delayedSoundNeedsWindow = 0;
  i = 0;
  do {
    next = i + 1;
    CLEAR_CALLBACK(scene->footerCallbacks[i]);
    i = next;
  } while (next < CENTER_BUTTONS);
  link = (CenterLink *)OperatorNew(sizeof(CenterLink));
  built = link;
  if (link != 0) {
    built = (CenterLink *)ConstructCenterLink(link);
  }
  ReplaceCenterLink(&scene->link, built);
  MI_CpuFill8(scene->catalogData, 0, sizeof(scene->catalogs));
  scene->ownName = (void *)AllocWithFlags(0x20, 0);
  scene->partnerName = (void *)AllocWithFlags(0x20, 0);
  ExpandTextMarkers(&scene->textBuffer, (unsigned char *)((u32)target_022082b0));
  i = 0;
  do {
    next = i + 1;
    scene->uploadLayer[i] = 1;
    i = next;
  } while (next < 8);
  control = scene;
  if (scene != 0) {
    control = &scene->base.control;
  }
  scene->base.control.receiver = control;
  OS_GetMacAddress((int)macAddress);
  return scene;
}
