/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShipScreen ov016_021ded48_usa_EnterRecordSelectionScene
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define RateShippedGame target_021f2800
#define gNoCallback target_020bfc00
#define gRandom target_01ffe200
#define gSaveManager target_021a2d24
#define gSaveWriteRecord target_021cb850
#define CallInitializeScenePromptControls target_0203566c
#define GenerateRecordPreviewAndCode target_020307fc
#define InitRecordFromProfile target_02031fb0
#define InitRecordSelectionEntry target_02032178
#define LoadShipSettings target_021e0464
#define SetUpShipScreen target_021df020
#define EnterShipScreenState target_021e2f24
#define ShowControlWithParams target_02012198
#define GoToShopForShipping target_021e28bc
#define NextMicrogameRandomValue target_01ff8024
#define GetLatestDate target_0202d3c4
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gRandom[], gSaveManager[], gSaveManagerHigh[], gShipShowIntro[];
/* data_021cb850 = gSaveManagerHigh + 0xB2C: SaveManager.writeRecord. */
extern u8 *gSaveWriteRecord;
extern int gEditLock, gShipKind;
void CallInitializeScenePromptControls(ShipScreen *), RateShippedGame(u8 *),
    GenerateRecordPreviewAndCode(u8 *, int, int, int), InitRecordFromProfile(u8 *, int, int, int),
    InitRecordSelectionEntry(u8 *, int, int, int), LoadShipSettings(ShipScreen *),
    SetUpShipScreen(ShipScreen *), EnterShipScreenState(ShipScreen *, int),
    ShowControlWithParams(SceneFade *, int, int, int, int), GoToShopForShipping(ShipScreen *, int);
int NextMicrogameRandomValue(u8 *), GetLatestDate();
}

/* SaveRecord.lifetimeCounters (0x6BC) and unknown06c8 (0x6C8), one int per
 * kind: the number passed to the kind's stamp routine below. */
#define SHIP_SAVE_COUNTERS 0x6bc
#define SHIP_SAVE_COUNTERS_6C8 0x6c8

/* Virtual slot 2 of the ship screen, its start. Stamps the creation with a
 * counter of the save (lifetimeCounters[kind], or unknown06c8[kind] for
 * jobs and lessons), a random value and today's date through the kind's
 * routine (games first get RateShippedGame unless header byte 0xA5
 * is set), loads the settings from it, then sets the screen up and fades
 * in; jobs go straight to the shop instead. */
extern "C" void StartShipScreen(ShipScreen *ship) {
  CallInitializeScenePromptControls(ship);
  u8 *data = gSaveManager;
  int time = NextMicrogameRandomValue(gRandom);
  bool alt = gEditLock == SHIP_EDIT_LESSON || gEditLock == SHIP_EDIT_JOB;
  int record = alt ? ((int *)(data + SHIP_SAVE_COUNTERS_6C8))[gShipKind]
                   : ((int *)(data + SHIP_SAVE_COUNTERS))[gShipKind];
  int level = GetLatestDate();
  switch (gShipKind) {
  case SHIP_KIND_GAME: {
    u8 **slot = &gSaveWriteRecord;
    if (!(*slot)[0xA5])
      RateShippedGame((*slot));
    GenerateRecordPreviewAndCode((*slot), record, time, level);
    break;
  }
  case SHIP_KIND_RECORD:
    InitRecordFromProfile(*(u8 **)(gSaveManagerHigh + 0xb2c), record, time, level);
    break;
  case SHIP_KIND_COMIC:
    InitRecordSelectionEntry(*(u8 **)(gSaveManagerHigh + 0xb2c), record, time, level);
    break;
  }
  LoadShipSettings(ship);
  if (gEditLock != SHIP_EDIT_JOB) {
    SetUpShipScreen(ship);
    EnterShipScreenState(ship, *gShipShowIntro);
    ShowControlWithParams(&ship->fade, SCENE_FADE_IN, SHIP_FADE_FRAMES, 1, 1);
    ship->fade.done = gNoCallback;
  } else
    GoToShopForShipping(ship, 0);
}
