/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov005_02204600 ov005_02204600_usa_InitializeTransferWidgetCallbacks
#define gNoCallback target_020bfc00
#define gCenterFriendTabNumberLayout target_02206814
#define gCenterFriendRowLayout target_02206794
#define gCenterFriendTabLayout target_022067d4
/* NAMES END */
#include "wwdiy/center_exchange.h"
#pragma always_inline on
/* MenuLayout (wwdiy/menu_ui.h) with its press handler at 0x18. */
struct CenterLayoutRecord {
  unsigned char place[0x18];
  SceneCallback press;
  unsigned char rest[0x40 - 0x20];
};
/* The layout tables of the Center's sprites, by the CenterScene array they
 * place. */
#define gNoticeLayouts target_02206c38       /* noticeSprites */
#define gShelfInfoLayouts target_02206928    /* shelfInfoSprites */
#define gTitleLayouts target_02206cf8        /* titleSprites: [1] and [2] turn the case over */
#define gFooterButtonLayouts target_02207070 /* footerButtons */
#define gCardLayouts target_02207c30         /* cards (enum CenterCard) */
#define gPartnerRowLayouts target_022069a8   /* friendChoices: a host, "Be the Host" */
#define gChoiceLayouts target_02206a28       /* choiceSprites */
#define gCrateEmptyLayouts gCenterFriendTabNumberLayout   /* probably crateEmptyMarks */
#define gCrateItemLayoutsA gCenterFriendRowLayout   /* crates */
#define gCrateItemLayoutsB gCenterFriendTabLayout   /* crates, probably */
#define gKindTabLayouts target_02206db8      /* kindTabs */
#define gStoreSpriteLayouts target_02207630  /* storeSprites (enum CenterStoreSprite) */
#define gStoreRowLayouts target_02206854     /* storeRows */
#define gSortRowLayouts target_02206894      /* sortRows */
extern "C" {
extern SceneCallback gNoCallback[];
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterSteps2[];
extern CenterLayoutRecord gNoticeLayouts[];
extern CenterLayoutRecord gShelfInfoLayouts[];
extern CenterLayoutRecord gTitleLayouts[];
extern CenterLayoutRecord gFooterButtonLayouts[];
extern CenterLayoutRecord gCardLayouts[];
extern CenterLayoutRecord gPartnerRowLayouts[];
extern CenterLayoutRecord gChoiceLayouts[];
extern CenterLayoutRecord gCrateEmptyLayouts[];
extern CenterLayoutRecord gCrateItemLayoutsA[];
extern CenterLayoutRecord gCrateItemLayoutsB[];
extern CenterLayoutRecord gKindTabLayouts[];
extern CenterLayoutRecord gStoreSpriteLayouts[];
extern CenterLayoutRecord gStoreRowLayouts[];
extern CenterLayoutRecord gSortRowLayouts[];
}
/* Stores a member of CCenter for a call on its control, the receiver. */
static inline void setPress(SceneCallback *press, const SceneCallback *step) {
  press->function = step->function;
  press->adjust = step->adjust - SCENE_CALLBACK_ADJUST;
}

/* Static initializer of the overlay: the press handlers in the layout tables
 * of the Center's sprites are converted member pointers, so they are filled in
 * at run time. */
extern "C" void __sinit_ov005_02204600() {
  gNoticeLayouts[0].press = gNoCallback[0];
  gNoticeLayouts[1].press = gNoCallback[0];
  gNoticeLayouts[2].press = gNoCallback[0];
  gShelfInfoLayouts[0].press = gNoCallback[0];
  gShelfInfoLayouts[1].press = gNoCallback[0];
  gTitleLayouts[0].press = gNoCallback[0];
  setPress(&gTitleLayouts[1].press, &gCenterSteps[132] /* TurnCase */);
  setPress(&gTitleLayouts[2].press, &gCenterSteps[119] /* TurnCase */);
  setPress(&gFooterButtonLayouts[0].press, &gCenterSteps[267] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[1].press, &gCenterSteps[453] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[2].press, &gCenterSteps[53] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[3].press, &gCenterSteps[64] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[4].press, &gCenterSteps[130] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[5].press, &gCenterSteps[27] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[6].press, &gCenterSteps[16] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[7].press, &gCenterSteps[54] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[8].press, &gCenterSteps[59] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[9].press, &CENTER_STEPS2(633) /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[10].press, &gCenterSteps[284] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[11].press, &gCenterSteps[275] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[12].press, &gCenterSteps[75] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[13].press, &gCenterSteps[51] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[14].press, &gCenterSteps[60] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[15].press, &gCenterSteps[17] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[16].press, &gCenterSteps[103] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[17].press, &gCenterSteps[292] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[18].press, &gCenterSteps[274] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[19].press, &gCenterSteps[70] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[20].press, &CENTER_STEPS2(656) /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[21].press, &gCenterSteps[329] /* PressFooterButton */);
  setPress(&gFooterButtonLayouts[22].press, &CENTER_STEPS2(577) /* PressFooterButton */);
  gCardLayouts[0].press = gNoCallback[0];
  gCardLayouts[1].press = gNoCallback[0];
  setPress(&gCardLayouts[2].press, &gCenterSteps[200] /* SelectWiiCard */);
  setPress(&gCardLayouts[3].press, &gCenterSteps[371] /* SelectDsCard */);
  setPress(&gCardLayouts[4].press, &gCenterSteps[20] /* SelectWfcCard */);
  setPress(&gCardLayouts[5].press, &gCenterSteps[454] /* SelectShipCard */);
  setPress(&gCardLayouts[6].press, &gCenterSteps[268] /* SelectReceiveCard */);
  setPress(&gCardLayouts[7].press, &gCenterSteps[325] /* SelectWarehouseCard */);
  setPress(&gCardLayouts[8].press, &gCenterSteps[4] /* SelectStoreCard */);
  setPress(&gCardLayouts[9].press, &gCenterSteps[13] /* SelectWfcSettingsCard */);
  setPress(&gCardLayouts[10].press, &gCenterSteps[104] /* SelectFriendSettingsCard */);
  setPress(&gCardLayouts[11].press, &gCenterSteps[273] /* SelectOwnCratesCard */);
  setPress(&gCardLayouts[12].press, &gCenterSteps[67] /* SelectFriendCratesCard */);
  gCardLayouts[13].press = gNoCallback[0];
  setPress(&gCardLayouts[14].press, &gCenterSteps[98] /* PressGameCrate */);
  setPress(&gCardLayouts[15].press, &gCenterSteps[95] /* PressRecordCrate */);
  setPress(&gCardLayouts[16].press, &gCenterSteps[321] /* PressComicCrate */);
  setPress(&gCardLayouts[17].press, &CENTER_STEPS2(619) /* PressGameCrate */);
  setPress(&gCardLayouts[18].press, &gCenterSteps[270] /* PressRecordCrate */);
  setPress(&gCardLayouts[19].press, &gCenterSteps[96] /* PressComicCrate */);
  gCardLayouts[20].press = gNoCallback[0];
  gCardLayouts[21].press = gNoCallback[0];
  gCardLayouts[22].press = gNoCallback[0];
  gCardLayouts[23].press = gNoCallback[0];
  gCardLayouts[24].press = gNoCallback[0];
  gCardLayouts[25].press = gNoCallback[0];
  setPress(&gPartnerRowLayouts[0].press, &gCenterSteps[272] /* SelectPartner */);
  setPress(&gPartnerRowLayouts[1].press, &gCenterSteps[97] /* SelectHost */);
  setPress(&gChoiceLayouts[0].press, &gCenterSteps[264] /* ChooseSendBox */);
  setPress(&gChoiceLayouts[1].press, &gCenterSteps[93] /* ChooseCatalogBox */);
  gCrateEmptyLayouts[0].press = gNoCallback[0];
  setPress(&gCrateItemLayoutsA[0].press, &gCenterSteps[120] /* PressCrateFriend */);
  setPress(&gCrateItemLayoutsB[0].press, &gCenterSteps[316] /* PressCrateFriendTab */);
  setPress(&gKindTabLayouts[0].press, &gCenterSteps[261] /* SelectGamesTab */);
  setPress(&gKindTabLayouts[1].press, &gCenterSteps[94] /* SelectRecordsTab */);
  setPress(&gKindTabLayouts[2].press, &gCenterSteps[77] /* SelectComicsTab */);
  setPress(&gStoreSpriteLayouts[0].press, &gCenterSteps[99] /* PressStoreGames */);
  setPress(&gStoreSpriteLayouts[1].press, &gCenterSteps[72] /* PressStoreChallenge */);
  setPress(&gStoreSpriteLayouts[2].press, &gCenterSteps[78] /* PressThemeFlag */);
  setPress(&gStoreSpriteLayouts[3].press, &gCenterSteps[92] /* PressThemeFlag */);
  setPress(&gStoreSpriteLayouts[4].press, &gCenterSteps[309] /* PressStoreSort */);
  setPress(&gStoreSpriteLayouts[5].press, &gCenterSteps[183] /* PressThemeDetails */);
  setPress(&gStoreSpriteLayouts[6].press, &CENTER_STEPS2(635) /* PressWeeklyTab */);
  setPress(&gStoreSpriteLayouts[7].press, &gCenterSteps[107] /* PressBigNameTab */);
  setPress(&gStoreSpriteLayouts[8].press, &gCenterSteps[79] /* PressThemeTab */);
  gStoreSpriteLayouts[9].press = gNoCallback[0];
  setPress(&gStoreSpriteLayouts[10].press, &gCenterSteps[82] /* PressStoreScrollTrack */);
  setPress(&gStoreSpriteLayouts[11].press, &gCenterSteps[61] /* PressStoreScrollUp */);
  setPress(&gStoreSpriteLayouts[12].press, &gCenterSteps[278] /* PressStoreScrollDown */);
  setPress(&gStoreSpriteLayouts[13].press, &gCenterSteps[114] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[14].press, &gCenterSteps[455] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[15].press, &gCenterSteps[7] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[16].press, &gCenterSteps[14] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[17].press, &CENTER_STEPS2(657) /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[18].press, &gCenterSteps[184] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[19].press, &gCenterSteps[68] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[20].press, &gCenterSteps[71] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[21].press, &gCenterSteps[295] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[22].press, &gCenterSteps[65] /* StartStoreThumbDrag */);
  setPress(&gStoreSpriteLayouts[23].press, &gCenterSteps[279] /* StartStoreThumbDrag */);
  setPress(&gStoreRowLayouts[0].press, &gCenterSteps[299] /* PressStoreRow */);
  setPress(&gSortRowLayouts[0].press, &gCenterSteps[298] /* PressStoreSortRow */);
}
