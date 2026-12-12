/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeCategoryScene ov015_021debd0_usa_InitializeCategoryScene
#define gSaveManager target_021a2d24
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditColor target_021a2b78
#define gGraphicsColorPage target_021a2bb4
#define gSaveManagerHigh target_021cad24
#define FreeSaveDataBuffer target_0202b2c0
#define AllocAndLoadSceneBuffer target_0202b26c
#define LoadSaveRecordToBuffer target_0202be60
#define CallInitializeScenePromptControls target_0203566c
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define CommitSaveWithWorkerSync target_0202c25c
#define InitCategorySceneDisplay target_021dee74
#define RefreshCategoryTabVisuals target_021dfb9c
#define EnableButtonAndRefresh target_0200e47c
#define GetMenuSlotStatePrimary target_0202a4d8
#define IsValidArchiveHeader target_0202da58
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern short gGraphicsLastTool, gGraphicsEditColor;
extern int gGraphicsColorPage, target_021a2c30, target_020c0b68, target_021cb86c;
extern u8 gSaveManager[], target_021b5d24[], gSaveManagerHigh[];
void FreeSaveDataBuffer(u8 *), AllocAndLoadSceneBuffer(u8 *, u8 *, int),
    LoadSaveRecordToBuffer(u8 *, u8 *, int, int, int), CallInitializeScenePromptControls(u8 *),
    SetWidgetByteA6DIfPrimary(u8 *, int, int, int), CommitSaveWithWorkerSync(u8 *),
    InitCategorySceneDisplay(u8 *), RefreshCategoryTabVisuals(u8 *), EnableButtonAndRefresh(u8 *);
unsigned GetMenuSlotStatePrimary(u8 *, int, int);
int IsValidArchiveHeader(u8 *);
}
struct Save {
  u8 prefix[0x22680];
  u8 enabled[5];
};

extern "C" void InitializeCategoryScene(u8 *s) {
  int resume = 1;
  if (*(int *)(*(u8 **)(s + 16) + 116) != 28) {
    gGraphicsLastTool = 1;
    resume = 0;
    gGraphicsEditColor = 0;
    gGraphicsColorPage = 0;
    target_021a2c30 = 0;
    target_020c0b68 = -1;
    FreeSaveDataBuffer(gSaveManager);
    u8 *record = target_021b5d24;
    AllocAndLoadSceneBuffer(gSaveManager, record, 0);
    if (!IsValidArchiveHeader(record)) {
      LoadSaveRecordToBuffer(gSaveManager, record, 0, 7,
                      *(int *)(gSaveManagerHigh + 0xb48));
      for (int i = 0; i < 5; ++i)
        ((Save *)(gSaveManager + i))->enabled[0] = 1;
    }
  }
  CallInitializeScenePromptControls(s);
  int *selected = &target_021cb86c;
  if (GetMenuSlotStatePrimary(gSaveManager, 0, *selected) <= 1) {
    SetWidgetByteA6DIfPrimary(gSaveManager, 0, *selected, 2);
    CommitSaveWithWorkerSync(gSaveManager);
  }
  InitCategorySceneDisplay(s);
  if (resume) {
    RefreshCategoryTabVisuals(s);
    EnableButtonAndRefresh(s + 0x133d4);
  }
}
