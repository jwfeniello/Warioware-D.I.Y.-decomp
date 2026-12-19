/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateScene main_02026e10_usa_CreateScene
#define OperatorNew target_02002840
#define gBgLayers target_021a0ad0
#define gPalettes target_021a0a6c
#define gBackupDevice target_0219f920
#define gSaveManager target_021a2d24
#define RetryCardOperation target_020076b4
#define LoadSceneOverlays target_02027794
#define DestroyControlArray8 target_02009b64
#define ResetBackgroundLayers target_02009b20
#define FreeDynamicBufferArray7 target_02007e24
#define InitPaletteBuffers target_02007de0
#define FreeSavedCreationCopyB target_0202b1a4
#define FS_LoadOverlay target_020997cc
#define CreateCenterNetwork target_021e09f0
#define ConstructTask target_0200138c
#define ConstructStreamBase target_02027398
#define IsReturningToCenter target_021e09b8
#define ConstructBootScene target_020284c0
#define ConstructEventScene target_0204d474
#define ConstructShopScene target_021de824
#define ConstructCompanyScene target_021dee3c
#define ConstructCenterScene target_021df008
#define ConstructSoundEditorScene_021e039c target_021e039c
#define ConstructOrbulonStage target_021e80a8
#define ConstructSongArrangementScene target_021ec4d4
#define ConstructGraphicsEditorScene_021f669c target_021f669c
/* NAMES END */
#include "wwdiy/scene_manager.h"
typedef unsigned char u8;

/* The scene constructors at the start of the overlays (0x021de4e0,
 * 0x021de508 and slot B's 0x021e8080) have the same address in several
 * overlays, so they keep their target_ names. */
extern "C" {
extern char gBackupDevice, gBgLayers, gPalettes, gSaveManager;
/* ov005's vtables of the mode 8 object: the table 0x0220644c (virtual
 * table group: [0] the class, [1] the VTT passed to the base constructor,
 * [3] the Task part) and the final vtables 0x02206b34 and 0x02206b90. */
extern char target_02206b34, target_02206b90;
extern void *target_0220644c[];
void RetryCardOperation(void *), LoadSceneOverlays(struct SceneFactory *, unsigned),
    DestroyControlArray8(void *), ResetBackgroundLayers(void *), FreeDynamicBufferArray7(void *),
    InitPaletteBuffers(void *), FreeSavedCreationCopyB(void *),
    FS_LoadOverlay(int, unsigned), CreateCenterNetwork(), ConstructTask(void *),
    ConstructStreamBase(void *, void *);
int IsReturningToCenter();
u8 *OperatorNew(unsigned);
u8 *ConstructBootScene(u8 *);
u8 *ConstructEventScene(u8 *);
u8 *target_021de4e0(u8 *);
u8 *target_021de508(u8 *);
u8 *ConstructShopScene(u8 *);
u8 *ConstructCompanyScene(u8 *);
u8 *ConstructCenterScene(u8 *);
u8 *ConstructSoundEditorScene_021e039c(u8 *);
u8 *target_021e8080(u8 *);
u8 *ConstructOrbulonStage(u8 *);
u8 *ConstructSongArrangementScene(u8 *);
u8 *ConstructGraphicsEditorScene_021f669c(u8 *);
}

/* Slot 0 of the scene factory (CGameSceneFactory): builds the scene of a
 * mode. It first lets a pending card operation finish, loads the mode's
 * overlays, then allocates the scene (SCENE_SIZE_*) and runs its
 * constructor; null when the allocation fails or the mode is unknown. The
 * main menu (mode 2) also resets the BG layers, the palette buffers and the
 * save manager's data buffer first. The case order is the retail one. */
extern "C" u8 *CreateScene(struct SceneFactory *factory, unsigned mode) {
  RetryCardOperation(&gBackupDevice);
  LoadSceneOverlays(factory, mode);
  u8 *object = 0;
  switch (mode) {
  case SCENE_MODE_BOOT:
    object = OperatorNew(SCENE_SIZE_BOOT);
    if (object)
      object = ConstructBootScene(object);
    break;
  case SCENE_MODE_TITLE: /* ov000 CTitle */
    object = OperatorNew(SCENE_SIZE_TITLE);
    if (object)
      object = target_021de508(object);
    break;
  case SCENE_MODE_MAIN_MENU:
    DestroyControlArray8(&gBgLayers);
    ResetBackgroundLayers(&gBgLayers);
    FreeDynamicBufferArray7(&gPalettes);
    InitPaletteBuffers(&gPalettes);
    FreeSavedCreationCopyB(&gSaveManager);
    object = OperatorNew(SCENE_SIZE_MAIN_MENU);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_MAKERMATIC: /* ov008 CStudio */
    object = OperatorNew(SCENE_SIZE_MAKERMATIC);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_SHOP:
    object = OperatorNew(SCENE_SIZE_SHOP);
    if (object)
      object = ConstructShopScene(object);
    break;
  case SCENE_MODE_DIY_STUDIO: /* ov003 CHouse */
    object = OperatorNew(SCENE_SIZE_DIY_STUDIO);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_COMPANY:
    object = OperatorNew(SCENE_SIZE_COMPANY);
    if (object)
      object = ConstructCompanyScene(object);
    break;
  case SCENE_MODE_CENTER:
    /* ov005 decides whether it needs the network overlay ov030. */
    if (!IsReturningToCenter())
      FS_LoadOverlay(MI_PROCESSOR_ARM9, FS_OVERLAY_ID(ov030));
    CreateCenterNetwork();
    object = OperatorNew(SCENE_SIZE_CENTER);
    if (object)
      object = ConstructCenterScene(object);
    break;
  case SCENE_MODE_CENTER_8:
    /* Built in place: a SceneObjectBase with ov005's vtables. */
    object = OperatorNew(SCENE_SIZE_CENTER_8);
    if (object) {
      ConstructTask(object + 0x38); /* the Task virtual base */
      void **table = (void **)target_0220644c;
      ConstructStreamBase(object, ((void **)table + 1));
      *(void **)object = ((void **)table)[0];
      /* the Task part's vtable, found through the virtual base offset */
      *(void **)(object + *(int *)((char *)*(void **)object - 12)) =
          ((void **)table)[3];
      SceneObjectBase *scene = (SceneObjectBase *)object;
      scene->manager = 0;
      scene->mode = 0;
      for (int index = 0; index < SCENE_PARAMETERS; ++index)
        scene->parameters[index] = 0;
      scene->vtable = &target_02206b34;
      scene->task.vtable = &target_02206b90;
    }
    break;
  case SCENE_MODE_FACTORY: /* ov006 CFactory */
    object = OperatorNew(SCENE_SIZE_FACTORY);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_GAME_MAKER: /* ov012 */
    object = OperatorNew(SCENE_SIZE_GAME_MAKER);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_PAINT: /* ov017 */
    object = OperatorNew(SCENE_SIZE_PAINT);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_GAME_MUSIC:
    object = OperatorNew(SCENE_SIZE_GAME_MUSIC);
    if (object)
      object = ConstructSoundEditorScene_021e039c(object);
    break;
  case SCENE_MODE_MICROGAME_EDITOR: /* ov019 */
    object = OperatorNew(SCENE_SIZE_MICROGAME_EDITOR);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_OBJECT_EDITOR:
    object = OperatorNew(SCENE_SIZE_OBJECT_EDITOR);
    if (object)
      object = ConstructGraphicsEditorScene_021f669c(object);
    break;
  case SCENE_MODE_JOB_EDITOR: /* ov015 CGTBeit */
    object = OperatorNew(SCENE_SIZE_JOB_EDITOR);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_RECORD_MAKER: /* ov013 CRTHome */
    object = OperatorNew(SCENE_SIZE_RECORD_MAKER);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_RECORD_MUSIC:
    object = OperatorNew(SCENE_SIZE_RECORD_MUSIC);
    if (object)
      object = ConstructSongArrangementScene(object);
    break;
  case SCENE_MODE_COMIC_MAKER: /* ov014 CMTHome */
    object = OperatorNew(SCENE_SIZE_COMIC_MAKER);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_PLAY_MONA: /* ov021 CGPMn */
    object = OperatorNew(SCENE_SIZE_PLAY_MONA);
    if (object)
      object = target_021e8080(object);
    break;
  case SCENE_MODE_PLAY_JIMMY: /* ov022 CGPJm */
    object = OperatorNew(SCENE_SIZE_PLAY_JIMMY);
    if (object)
      object = target_021e8080(object);
    break;
  case SCENE_MODE_PLAY_ASHLEY: /* ov023 CGPAs */
    object = OperatorNew(SCENE_SIZE_PLAY_ASHLEY);
    if (object)
      object = target_021e8080(object);
    break;
  case SCENE_MODE_PLAY_ORBULON: /* ov024 CGPOb */
    object = OperatorNew(SCENE_SIZE_PLAY_ORBULON);
    if (object)
      object = ConstructOrbulonStage(object);
    break;
  case SCENE_MODE_PLAY_NINE_VOLT: /* ov025 CGPNv */
    object = OperatorNew(SCENE_SIZE_PLAY_NINE_VOLT);
    if (object)
      object = target_021e8080(object);
    break;
  case SCENE_MODE_PLAY: /* ov026 CGPTv */
    object = OperatorNew(SCENE_SIZE_PLAY);
    if (object)
      object = target_021e8080(object);
    break;
  case SCENE_MODE_RECORD_DJ: /* ov027 CRPlay */
    object = OperatorNew(SCENE_SIZE_RECORD_DJ);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_RECORD_ROOM: /* ov007 CRRoom */
    object = OperatorNew(SCENE_SIZE_RECORD_ROOM);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_COMIC_PLAYER: /* ov028 CMPlay */
    object = OperatorNew(SCENE_SIZE_COMIC_PLAYER);
    if (object)
      object = target_021de508(object);
    break;
  case SCENE_MODE_SHIP: /* ov016 CShip */
    object = OperatorNew(SCENE_SIZE_SHIP);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_TUTORIAL:
    object = OperatorNew(SCENE_SIZE_TUTORIAL);
    if (object)
      object = ConstructEventScene(object);
    break;
  case SCENE_MODE_MESSAGE_BOARD: /* ov009 CBrowser */
    object = OperatorNew(SCENE_SIZE_MESSAGE_BOARD);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_DIY_DATA: /* ov010 COData */
    object = OperatorNew(SCENE_SIZE_DIY_DATA);
    if (object)
      object = target_021de4e0(object);
    break;
  case SCENE_MODE_STAFF_ROLL: /* ov011 CStaff */
    object = OperatorNew(SCENE_SIZE_STAFF_ROLL);
    if (object)
      object = target_021de508(object);
    break;
  }
  return object;
}
