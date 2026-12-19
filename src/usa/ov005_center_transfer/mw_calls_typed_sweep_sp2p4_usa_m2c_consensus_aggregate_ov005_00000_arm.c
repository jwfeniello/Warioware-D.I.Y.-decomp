/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCenterLink ov005_021def48_usa_m2c_consensus_sweep_sp2p4_aggregate
#define DestructCenterScene ov005_021dfbe0_usa_m2c_consensus_sweep_sp2p4_this_all
#define DeletingDestructCenterScene ov005_021e026c_usa_m2c_consensus_sweep_sp2p4_this_all
#define DestructDisplayContainerBase target_02011b80
#define DestructTilemap target_02008c44
#define DestructSoundPlayer target_02005b70
#define DestructSprite target_02012898
#define DestructMotion target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define __cxa_vec_cleanup target_020b6020
#define DestructSavingWindow target_0203a420
#define ConstructCenterSender target_021defa8
#define ConstructCenterReceiver target_021defd8
#define OperatorDelete_02002878 target_02002878
#define DestructShelf target_0203d70c
#define DestructCase target_0204094c
#define gNoCallback target_020bfc00
#define gCenterVtables target_02206464
#define gCenterVtable target_02206e84
#define gCenterControlVtable target_02206ee4
#define gCenterTaskVtable target_02206f54
#define DestructShelfMedia target_0203d6e4
#define FreeTextStringBuffer target_0200c05c
#define DestructSceneBase target_0203553c
#define DestructCenterLink target_021dfb78
#define ShutDownCenterScene target_021e0900
/* NAMES END */
#include "wwdiy/center.h"
/* The Center's destructors and the constructor of its link. */

void **DestructDisplayContainerBase(void *list);
void **DestructShelf(void *shelf);
void **DestructCase(void *packageCase);
extern SceneCallback gNoCallback;
/* CCenter's vtables: the table of them for the base class's destructor, and
 * those of the scene, its control and its update task. */
extern int gCenterVtables;
extern int gCenterVtable;
extern int gCenterControlVtable;
extern int gCenterTaskVtable;
int DestructSoundPlayer(void *sound);
int DestructMotion(void *motion);
int DestructSprite(void *sprite);
int DestructSavingWindow(void *window);
int DestructShelfMedia(void *item);
void *DestructImageBuffer(void *canvas);
void *DestructTilemap(void *tilemap);
void *FreeTextStringBuffer(void *buffer);
void *DestructSceneBase(void *scene, void *vtables);
void *ConstructCenterSender(void *sendHandle);
void *ConstructCenterReceiver(void *receiveHandle);
void *DestructCenterLink(void *link);
void OperatorDelete_02002878(void *block);
void __cxa_vec_cleanup(void *array, int count, int size, void *destructor);
void ShutDownCenterScene(void *scene);

#define COUNT(array, type) (sizeof(array) / sizeof(type))
#define DESTROY_SPRITES(array) \
    __cxa_vec_cleanup(array, COUNT(array, MenuSprite), sizeof(MenuSprite), DestructSprite)
#define DESTROY_PRODUCTS(array) \
    __cxa_vec_cleanup(array, COUNT(array, ShelfMedia), sizeof(ShelfMedia), DestructShelfMedia)
#define DESTROY_TILEMAPS(array) \
    __cxa_vec_cleanup(array, COUNT(array, BgLayer), sizeof(BgLayer), DestructTilemap)

/* Constructor of CenterLink, the 0x128 bytes of CenterScene.link: not
 * connected, a sending and a receiving handle for data and the same for the
 * one-byte commands. */
void *ConstructCenterLink(CenterLink *link) {
    link->connected = 0;
    link->badCommand = 0;
    link->unknown4 = gNoCallback;
    ConstructCenterSender(&link->dataOut);
    ConstructCenterReceiver(&link->dataIn);
    ConstructCenterSender(&link->commandOut);
    ConstructCenterReceiver(&link->commandIn);
    link->sentCommand = 0;
    link->receivedCommand = 0;
    return link;
}

/* The destructors' common part: shuts the Center down, then destroys every
 * member in the opposite order of the constructor. A macro because the two
 * compile to two copies. */
#define DESTRUCT_CENTER_SCENE(scene) \
    *(int **)&scene->base.vtable = &gCenterVtable;                             \
    *(int **)&scene->task = &gCenterTaskVtable;                                    \
    *(int **)&scene->base.control.vtable = &gCenterControlVtable;                     \
    ShutDownCenterScene(scene);                                                \
    DestructSoundPlayer(scene->soundB);                                           \
    DestructSoundPlayer(scene->soundA);                                           \
    link = scene->link;                                                          \
    if (link != 0) {                                                             \
        DestructCenterLink(link);                                     \
        OperatorDelete_02002878(link);                                           \
    }                                                                            \
    FreeTextStringBuffer(&scene->textBuffer);                                    \
    DestructImageBuffer(&scene->text28C78);                                      \
    DestructImageBuffer(&scene->text28C28);                                      \
    DestructImageBuffer(&scene->text28BD8);                                      \
    DestructImageBuffer(&scene->text28B88);                                      \
    DestructTilemap(&scene->buffer28B74);                                        \
    DestructTilemap(&scene->baseWindow2);                                        \
    DestructTilemap(&scene->baseWindow1);                                        \
    DestructTilemap(&scene->titleScreen);                                        \
    DestructTilemap(&scene->catalogMine1);                                       \
    DestructTilemap(&scene->catalogOther);                                       \
    DestructTilemap(&scene->catalogMine0);                                       \
    DestructTilemap(&scene->frameOther);                                         \
    DestructTilemap(&scene->frameMine);                                          \
    DESTROY_TILEMAPS(scene->screens);                                            \
    DESTROY_TILEMAPS(scene->roomScreens);                                        \
    DestructSoundPlayer(scene->fade.sound);                                       \
    DestructMotion(scene->fade.motion);                                       \
    DestructSoundPlayer(scene->control286D8.sound);                               \
    DestructMotion(scene->control286D8.motion);                               \
    DestructSoundPlayer(scene->control28610.sound);                               \
    DestructMotion(scene->control28610.motion);                               \
    DestructSoundPlayer(scene->control28548.sound);                               \
    DestructMotion(scene->control28548.motion);                               \
    DestructSoundPlayer(scene->control28480.sound);                               \
    DestructMotion(scene->control28480.motion);                               \
    DESTROY_SPRITES(scene->selectionMarks);                                      \
    DESTROY_SPRITES(scene->wirelessMarks);                                       \
    DestructSavingWindow(&scene->savingWindowB);                                 \
    DestructSavingWindow(&scene->savingWindow);                                  \
    DESTROY_SPRITES(scene->carriers);                                            \
    DestructDisplayContainerBase(&scene->carrierList);                           \
    DestructSprite(&scene->movingBoxB);                                          \
    DestructSprite(&scene->movingBox);                                           \
    DESTROY_SPRITES(scene->caseSprites);                                         \
    DestructCase(&scene->packageCase);                                           \
    keyboard = (void ***)scene->keyboard;                                        \
    if (keyboard != 0) {                                                         \
        ((void (*)())(*keyboard)[1])(keyboard);   /* slot 1: deletes it */       \
    }                                                                            \
    DestructShelf(&scene->shelf);                                                \
    DestructSprite(&scene->sortArrow);                                           \
    DESTROY_SPRITES(scene->sortLabels);                                          \
    DESTROY_SPRITES(scene->sortRows);                                            \
    DestructDisplayContainerBase(&scene->sortRowList);                           \
    DestructDisplayContainerBase(&scene->sortList);                              \
    DestructSprite(&scene->bioText);                                             \
    DestructSprite(&scene->bioFace);                                             \
    DestructDisplayContainerBase(&scene->bioList);                               \
    DestructSprite(&scene->enteredStamp);                                        \
    DESTROY_SPRITES(scene->storeCountDigits);                                    \
    DestructDisplayContainerBase(&scene->storeCountList);                        \
    DESTROY_SPRITES(scene->storeRowSprites);                                     \
    DESTROY_SPRITES(scene->storeLoadingMarks);                                   \
    DESTROY_PRODUCTS(scene->storeItems);                                         \
    DESTROY_SPRITES(scene->storeRows);                                           \
    DestructDisplayContainerBase(&scene->storeRowContents);                      \
    DestructDisplayContainerBase(&scene->storeRowList);                          \
    DESTROY_SPRITES(scene->storeDigits);                                         \
    DestructDisplayContainerBase(&scene->storeDigitList);                        \
    DESTROY_SPRITES(scene->storeSprites);                                        \
    DestructDisplayContainerBase(&scene->storeList);                             \
    DESTROY_SPRITES(scene->crateEmptyMarks);                                     \
    DESTROY_PRODUCTS(scene->crateItems);                                         \
    DESTROY_SPRITES(scene->kindTabs);                                            \
    DestructDisplayContainerBase(&scene->kindTabList);                           \
    DESTROY_SPRITES(scene->choiceSprites);                                       \
    DestructDisplayContainerBase(&scene->choiceList);                            \
    DESTROY_SPRITES(scene->friendPageNumbers);                                   \
    DESTROY_SPRITES(scene->friendPageTabs);                                      \
    DestructDisplayContainerBase(&scene->friendPageList);                        \
    DESTROY_SPRITES(scene->friendCrateIcons);                                    \
    DESTROY_SPRITES(scene->friendNumbers);                                       \
    DESTROY_SPRITES(scene->friendMarks);                                         \
    DESTROY_SPRITES(scene->friendRows);                                          \
    DestructDisplayContainerBase(&scene->friendList);                            \
    DESTROY_SPRITES(scene->friendChoices);                                       \
    DestructDisplayContainerBase(&scene->friendChoiceList);                      \
    DESTROY_SPRITES(scene->cards);                                               \
    DestructDisplayContainerBase(&scene->crateList);                             \
    DestructDisplayContainerBase(&scene->paperList);                             \
    DestructDisplayContainerBase(&scene->boardList);                             \
    DESTROY_SPRITES(scene->footerButtons);                                       \
    DestructDisplayContainerBase(&scene->footerList);                            \
    DESTROY_SPRITES(scene->titleSprites);                                        \
    DestructDisplayContainerBase(&scene->titleList);                             \
    DESTROY_SPRITES(scene->shippedDigits);                                       \
    DESTROY_SPRITES(scene->untilDigits);                                         \
    DESTROY_SPRITES(scene->shelfInfoSprites);                                    \
    DestructDisplayContainerBase(&scene->shelfInfoList);                         \
    DESTROY_SPRITES(scene->noticeSprites);                                       \
    DestructDisplayContainerBase(&scene->noticeList);                            \
    DESTROY_SPRITES(scene->topSprites);                                          \
    DestructDisplayContainerBase(&scene->topList);                               \
    DestructDisplayContainerBase(&scene->root);                                  \
    DestructSceneBase(scene, &gCenterVtables);                                 

/* The scene's destructor (vtable slot 0). */
void *DestructCenterScene(CenterScene *scene) {
    void ***keyboard;
    CenterLink *link;

    DESTRUCT_CENTER_SCENE(scene)
    return scene;
}

/* The deleting destructor (slot 1): the same, then frees the scene. */
void *DeletingDestructCenterScene(CenterScene *scene) {
    void ***keyboard;
    CenterLink *link;

    DESTRUCT_CENTER_SCENE(scene)
    OperatorDelete_02002878(scene);
    return scene;
}
