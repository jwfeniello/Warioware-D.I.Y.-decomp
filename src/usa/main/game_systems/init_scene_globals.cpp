#include "wwdiy/types.h"

/* A variable that is set to 0 in its definition is in the initialised data. */
#pragma explicit_zero_data on

extern "C" {
void ResetUnusedSceneGlobals(void);
void ResetShopGlobals(void);
void ResetGameMakerGlobals(void);
void ResetGraphicsEditorGlobals(void);
void ResetGraphicsMenuGlobals(void);
void ResetMusicEditorGlobals(void);
void ResetArrangementGlobals(void);
void ResetComicHomeGlobals(void);
void ResetMicrogamePlayGlobals(void);
void ResetCenterGlobals(void);
void ResetCompanyGlobals(void);

/* The variables the screens keep outside their scene objects, so that they
 * survive a change of screen: which item was selected, what to edit, how the
 * next screen starts. wwdiy/scene_globals.h describes each of them.
 *
 * The compiler sorts a file's variables by size, in an order that depends only
 * on where they are declared. The original order of the declarations is not
 * known; this is one that puts every variable at its retail address. */
u8 gCompanyEntryMode;
u8 gCompanyLesson;
u8 data_021a2b70;
u8 gCenterUserDataChanged;
u8 gCenterFriendsChanged;
u8 gCompanyDoor;
u8 data_021a2b60;
u8 gCompanyJobGroups;
u8 data_021a2b63;
u8 gDojoOpen;
u8 gRecordsMakerOpen;
u8 gGamesMakerOpen;
u8 gCompanyTechniqueGroups;
u8 data_021a2b68;
u8 gCompanyLessonKind;
u8 gComicsMakerOpen;
u8 data_021a2b74;
u8 gComicImporting;
u8 gCompanyDojoResult;
u8 data_021a2b5e;
u8 gMakerImporting;
u8 data_021a2b75;
u8 data_021a2b6b;
u8 gCompanyRoom;
u8 gShopEntryHome;
u8 data_021a2b6a;
s16 gCompanyStep;
s16 gCompanyStepTop;
s16 gCompanyJobTop;
s16 gCompanyEntry;
s16 gGraphicsEditColor;
int gShopBooth;
int gMusicEditSong;
int data_021a2c4c;
int gMusicEditTrack;
int gPlayMaxLives;
int gMusicEditOption;
int gUnused021a2c3c;
int gPlayMode;
int gArrangementOwnSong;
int gJobEditorTab;
int gUnused021a2c2c;
int gComicSelectedPanel;
int gEditLock;
int gComicHomeTab;
int gUnused021a2c14;
int gMusicSong;
int data_021a2c20;
int gUnused021a2c58;
int gUnused021a2c5c;
int gGraphicsMenuObject;
int gGraphicsObjectExisted;
int gUnused021a2c74;
int gPlaySet;
int gPlayRoundRule;
int gGraphicsPartWidth;
int gShipKind;
int gGraphicsEditTarget;
int gMusicImportPattern;
int gShipPlaced;
int gPlayListLength;
int gMakerTab;
int gUnused021a2cb8;
int gStudioSelection;
int gCenterCrateOwner;
int gMakerInfoItem;
int gCenterCrateSlot;
int gGraphicsEditObject;
int gCenterFriendPage;
int gGraphicsPartX;
int gGraphicsPartHeight;
int gCenterWork;
int gCenterCrateHeaders;
int gGraphicsColorPage;
int gCenterNetworkHeapMemory;
int data_021a2b9c;
int gGraphicsSelectorObject;
int gUnused021a2ba8;
int data_021a2bbc;
int gShopOption;
int gMusicEditGame;
int gMakerMaticSlot;
int gArrangementHighlightedSlot;
int gArrangementSelectedSlot;
int gShopKind;
int data_021a2c08;
int gComicGuidePose;
int gMakerMaticKind;
int gShopEntryMode;
int gPlayHighScores;
int gShopShelfPage;
int gGraphicsEditFrame;
int gMakerObject;
int gMakerAssemblyItem;
int gMakerItemIcon;
int gShopEntryTab;
int gCenterCrateKind;
int gCenterFriendRow;
int gGraphicsPartY;
int gShopEntryBooth;
int gShopEntryMessage;
int gGraphicsMenuAnimation;
int gMusicEditPatternIndex;
int data_021a2be4;
int gMakerMaticLabel;
int gUnused021a2c00;
int data_021a2c0c;
int gPlayGame;
int gPlayHighScoreCount;
int gGraphicsEditAnimation;
int gMakerArtItem;
int gShopSlot;
int gMainMenuSelection;

u8 data_020c0b56 = 1;
u8 gShopFreshEntry = 1;
u8 gMusicEditorMode = 1;
u8 gShipShowIntro = 1;
s16 data_020c0b58 = 0;
s16 gCompanyJob = -1;
s16 gGraphicsLastTool = 1;
int gMusicEditTempo = -1;
int gShopView = 1;
int data_020c0b6c = 0;
int gPlayTempo = 120;
int gJobSelectedPart = -1;
int gPlayList = 0;
int gCenterEntry = 3;

/* Gives the globals the screens keep between them their start values: some
 * here, the rest in one function per group of screens. Runs at start-up and
 * when the boot scene starts, so also after a soft reset. */
void InitSceneGlobals(void) {
    ResetUnusedSceneGlobals();
    gEditLock = 0;
    gMainMenuSelection = 0;
    gMakerMaticKind = 0;
    gMakerMaticSlot = 0;
    gMakerMaticLabel = 0;
    ResetShopGlobals();
    gStudioSelection = 0;
    gShipKind = 0;
    gShipPlaced = 0;
    gShipShowIntro = 1;
    ResetGameMakerGlobals();
    ResetGraphicsEditorGlobals();
    ResetGraphicsMenuGlobals();
    data_021a2b70 = 0;
    gCompanyDojoResult = 0;
    ResetMusicEditorGlobals();
    gJobEditorTab = 0;
    gJobSelectedPart = -1;
    data_021a2b5e = 0;
    ResetArrangementGlobals();
    ResetComicHomeGlobals();
    ResetMicrogamePlayGlobals();
    ResetCenterGlobals();
    ResetCompanyGlobals();
}
}
