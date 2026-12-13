/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateScene main_02026e10_usa_CreateScene
#define Alloc target_02002840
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
#define CallFreeSaveDataBuffer target_0202b1a4
#define FS_LoadOverlay target_020997cc
#define CreateTransferScene target_021e09f0
#define ConstructResourceHandle target_0200138c
#define ConstructStreamBase target_02027398
#define IsModeNot3 target_021e09b8
#define ConstructSceneObject target_020284c0
#define ConstructScriptScene target_0204d474
#define ConstructShopScene target_021de824
#define ConstructCompanyScene target_021dee3c
#define ConstructSoundEditorScene_021e039c target_021e039c
#define ConstructMicrogameSceneDerived target_021e80a8
#define ConstructSongArrangementScene target_021ec4d4
#define ConstructGraphicsEditorScene_021f669c target_021f669c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern char gBackupDevice, gBgLayers, gPalettes, gSaveManager,
    target_0000001e, target_02206b34, target_02206b90;
extern void *target_0220644c[];
void RetryCardOperation(void *), LoadSceneOverlays(void *, unsigned),
    DestroyControlArray8(void *), ResetBackgroundLayers(void *), FreeDynamicBufferArray7(void *),
    InitPaletteBuffers(void *), CallFreeSaveDataBuffer(void *),
    FS_LoadOverlay(int, unsigned), CreateTransferScene(), ConstructResourceHandle(void *),
    ConstructStreamBase(void *, void *);
int IsModeNot3();
u8 *Alloc(unsigned);
u8 *ConstructSceneObject(u8 *);
u8 *ConstructScriptScene(u8 *);
u8 *target_021de4e0(u8 *);
u8 *target_021de508(u8 *);
u8 *ConstructShopScene(u8 *);
u8 *ConstructCompanyScene(u8 *);
u8 *target_021df008(u8 *);
u8 *ConstructSoundEditorScene_021e039c(u8 *);
u8 *target_021e8080(u8 *);
u8 *ConstructMicrogameSceneDerived(u8 *);
u8 *ConstructSongArrangementScene(u8 *);
u8 *ConstructGraphicsEditorScene_021f669c(u8 *);
}

extern "C" u8 *CreateScene(void *manager, unsigned scene) {
  RetryCardOperation(&gBackupDevice);
  LoadSceneOverlays(manager, scene);
  u8 *object = 0;
  switch (scene) {
  case 0:
    object = Alloc(0x5c);
    if (object)
      object = ConstructSceneObject(object);
    break;
  case 1:
    object = Alloc(0x9860);
    if (object)
      object = target_021de508(object);
    break;
  case 2:
    DestroyControlArray8(&gBgLayers);
    ResetBackgroundLayers(&gBgLayers);
    FreeDynamicBufferArray7(&gPalettes);
    InitPaletteBuffers(&gPalettes);
    CallFreeSaveDataBuffer(&gSaveManager);
    object = Alloc(0x44c8);
    if (object)
      object = target_021de4e0(object);
    break;
  case 3:
    object = Alloc(0x3b1c0);
    if (object)
      object = target_021de4e0(object);
    break;
  case 4:
    object = Alloc(0x2ea88);
    if (object)
      object = ConstructShopScene(object);
    break;
  case 5:
    object = Alloc(0x4c8c);
    if (object)
      object = target_021de4e0(object);
    break;
  case 6:
    object = Alloc(0x23ec8);
    if (object)
      object = ConstructCompanyScene(object);
    break;
  case 7:
    if (!IsModeNot3())
      FS_LoadOverlay(0, (unsigned)&target_0000001e);
    CreateTransferScene();
    object = Alloc(0x4bbc0);
    if (object)
      object = target_021df008(object);
    break;
  case 8:
    object = Alloc(0x5c);
    if (object) {
      ConstructResourceHandle(object + 0x38);
      void **table = (void **)target_0220644c;
      ConstructStreamBase(object, ((void **)table + 1));
      *(void **)object = ((void **)table)[0];
      *(void **)(object + *(int *)((char *)*(void **)object - 12)) =
          ((void **)table)[3];
      *(int *)(object + 0x10) = 0;
      *(int *)(object + 0x14) = 0;
      for (int index = 0; index < 8; ++index)
        ((int *)(object + 0x18))[index] = 0;
      *(void **)object = &target_02206b34;
      *(void **)(object + 0x38) = &target_02206b90;
    }
    break;
  case 9:
    object = Alloc(0x11c14);
    if (object)
      object = target_021de4e0(object);
    break;
  case 10:
    object = Alloc(0x29ed0);
    if (object)
      object = target_021de4e0(object);
    break;
  case 11:
    object = Alloc(0x23e80);
    if (object)
      object = target_021de4e0(object);
    break;
  case 12:
    object = Alloc(0x3056c);
    if (object)
      object = ConstructSoundEditorScene_021e039c(object);
    break;
  case 13:
    object = Alloc(0x5ff00);
    if (object)
      object = target_021de4e0(object);
    break;
  case 14:
    object = Alloc(0x1b254);
    if (object)
      object = ConstructGraphicsEditorScene_021f669c(object);
    break;
  case 15:
    object = Alloc(0x21acc);
    if (object)
      object = target_021de4e0(object);
    break;
  case 16:
    object = Alloc(0x18670);
    if (object)
      object = target_021de4e0(object);
    break;
  case 17:
    object = Alloc(0x22480);
    if (object)
      object = ConstructSongArrangementScene(object);
    break;
  case 18:
    object = Alloc(0x12990);
    if (object)
      object = target_021de4e0(object);
    break;
  case 20:
    object = Alloc(0x461d4);
    if (object)
      object = target_021e8080(object);
    break;
  case 21:
    object = Alloc(0x44474);
    if (object)
      object = target_021e8080(object);
    break;
  case 22:
    object = Alloc(0x46090);
    if (object)
      object = target_021e8080(object);
    break;
  case 23:
    object = Alloc(0x4632c);
    if (object)
      object = ConstructMicrogameSceneDerived(object);
    break;
  case 24:
    object = Alloc(0x45020);
    if (object)
      object = target_021e8080(object);
    break;
  case 19:
    object = Alloc(0x43e8c);
    if (object)
      object = target_021e8080(object);
    break;
  case 25:
    object = Alloc(0xd200);
    if (object)
      object = target_021de4e0(object);
    break;
  case 26:
    object = Alloc(0x19078);
    if (object)
      object = target_021de4e0(object);
    break;
  case 27:
    object = Alloc(0x3290);
    if (object)
      object = target_021de508(object);
    break;
  case 28:
    object = Alloc(0x17d64);
    if (object)
      object = target_021de4e0(object);
    break;
  case 29:
    object = Alloc(0xca78);
    if (object)
      object = ConstructScriptScene(object);
    break;
  case 30:
    object = Alloc(0x112dc);
    if (object)
      object = target_021de4e0(object);
    break;
  case 31:
    object = Alloc(0x274b8);
    if (object)
      object = target_021de4e0(object);
    break;
  case 32:
    object = Alloc(0x150f4);
    if (object)
      object = target_021de508(object);
    break;
  }
  return object;
}
