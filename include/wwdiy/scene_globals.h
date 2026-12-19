/* The globals the screens keep outside their scene objects, so that they
 * survive a change of screen: which item was selected, what to edit, how the
 * next screen starts. They are the statics of one source file of the main
 * binary, in two blocks:
 *
 *   gSceneGlobals        data_021a2b5c (bss)   starts at 0
 *   gSceneGlobalDefaults data_020c0b54 (data)  starts with other values
 *
 * InitSceneGlobals (0x02028050) and its eleven parts
 * (0x020280f4-0x020283ab, one group of screens each) give them their start
 * values; InitGameSystems and the boot scene call it. That code reaches every
 * variable from the first one of the block, which is why the two structs
 * exist; every other source names the variable it uses (the g... name in the
 * comment), and the header of its screen explains it.
 *
 * Fields without a name are called after their offset, with the overlay that
 * uses them when known; `unused` ones are only reset here as far as known.
 * C and C++ compatible, plain C types only, no other includes. */
#ifndef WWDIY_SCENE_GLOBALS_H
#define WWDIY_SCENE_GLOBALS_H

#define SCENE_GLOBALS_CAT2(a, b) a##b
#define SCENE_GLOBALS_CAT(a, b) SCENE_GLOBALS_CAT2(a, b)
#define SCENE_GLOBALS_FIELD(type, field, offset) \
    typedef char SCENE_GLOBALS_CAT(scene_globals_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define SCENE_GLOBALS_CHECK(condition) \
    typedef char SCENE_GLOBALS_CAT(scene_globals_check_, __LINE__)[(condition) ? 1 : -1]

typedef struct SceneGlobals {
    unsigned char companyDoor;          /* 0x000 gCompanyDoor */
    unsigned char companyRoom;          /* 0x001 gCompanyRoom */
    unsigned char unknown02;            /* 0x002 data_021a2b5e, ov013 */
    unsigned char unknown03;            /* 0x003 gCenterFriendsChanged, ov005 */
    unsigned char unknown04;            /* 0x004 data_021a2b60, ov018 */
    unsigned char unknown05;            /* 0x005 StartCompanyScene_bss_021a2b61, ov004 */
    unsigned char companyDojoResult;    /* 0x006 gCompanyDojoResult */
    unsigned char unknown07;            /* 0x007 data_021a2b63, ov015, ov017: skips the copy of the part being edited */
    unsigned char unknown08;            /* 0x008 data_021a2b64, ov004 */
    unsigned char unknown09;            /* 0x009 gCenterUserDataChanged, ov005 */
    unsigned char makerImporting;       /* 0x00A gMakerImporting */
    unsigned char unknown0B;            /* 0x00B gShopEntryHome, in entry mode 2 the shop opens its home view instead of a booth */
    unsigned char unknown0C;            /* 0x00C data_021a2b68, the shop: probably music timing; copied to Shelf.showSlotMark */
    unsigned char unknown0D;            /* 0x00D StartCompanyScene_bss_021a2b69, ov004 */
    unsigned char unknown0E;            /* 0x00E data_021a2b6a, ov018 */
    unsigned char unknown0F;            /* 0x00F data_021a2b6b, ov018 */
    unsigned char unknown10;            /* 0x010 data_021a2b6c, ov004 */
    unsigned char unknown11;            /* 0x011 data_021a2b6d, ov004 */
    unsigned char comicImporting;       /* 0x012 gComicImporting */
    unsigned char unknown13;            /* 0x013 data_021a2b6f, ov004 */
    unsigned char unknown14;            /* 0x014 data_021a2b70, ov019: probably set when the editor opens for a lesson */
    unsigned char companyLesson;        /* 0x015 gCompanyLesson */
    unsigned char unknown16;            /* 0x016 data_021a2b72, ov004: 1 shows the leave button in the problem room */
    unsigned char companyLessonKind;    /* 0x017 gCompanyLessonKind */
    unsigned char unknown18;            /* 0x018 data_021a2b74, SceneHeapGlobals.largeFromTop */
    unsigned char unknown19;            /* 0x019 data_021a2b75, ov013, ov018 */
    short companyEntry;                 /* 0x01A gCompanyEntry */
    short graphicsEditColor;            /* 0x01C gGraphicsEditColor */
    short companyStep;                  /* 0x01E gCompanyStep */
    short companyStepTop;               /* 0x020 gCompanyStepTop */
    short companyJobTop;                /* 0x022 gCompanyJobTop */
    int unknown24;                      /* 0x024 gCenterCrateKind, ov005 */
    int unknown28;                      /* 0x028 gCenterFriendRow, ov005 */
    int mainMenuSelection;              /* 0x02C gMainMenuSelection */
    int graphicsPartY;                  /* 0x030 gGraphicsPartY */
    int unknown34;                      /* 0x034 gCenterWork, ov005 */
    int shopEntryBooth;                 /* 0x038 gShopEntryBooth */
    int unknown3C;                      /* 0x03C gShopEntryMessage, the message an editor opens the shop with: 0x50008 + it (docs/game_menus.md) */
    int unknown40;                      /* 0x040 data_021a2b9c, SceneHeapGlobals.heap */
    int graphicsMenuAnimation;          /* 0x044 gGraphicsMenuAnimation */
    int graphicsSelectorObject;         /* 0x048 gGraphicsSelectorObject */
    int unused4C;                       /* 0x04C */
    int musicEditPatternIndex;          /* 0x050 gMusicEditPatternIndex */
    int unknown54;                      /* 0x054 gCenterNetworkHeapMemory, ov005 */
    int graphicsColorPage;              /* 0x058 gGraphicsColorPage */
    int unknown5C;                      /* 0x05C gCenterCrateHeaders, ov005 */
    int unknown60;                      /* 0x060 data_021a2bbc, ov015, ov017 */
    int graphicsPartHeight;             /* 0x064 gGraphicsPartHeight */
    int graphicsPartX;                  /* 0x068 gGraphicsPartX */
    int unknown6C;                      /* 0x06C gCenterFriendPage, ov005 */
    int graphicsEditObject;             /* 0x070 gGraphicsEditObject */
    int unknown74;                      /* 0x074 gCenterCrateSlot, ov005 */
    int makerInfoItem;                  /* 0x078 gMakerInfoItem */
    int unknown7C;                      /* 0x07C gCenterCrateOwner, ov005 */
    int shopBooth;                      /* 0x080 gShopBooth */
    int shopOption;                     /* 0x084 gShopOption */
    int unknown88;                      /* 0x088 data_021a2be4, ov018 */
    int unknown8C;                      /* 0x08C gMusicEditGame, ov018 */
    int makerMaticSlot;                 /* 0x090 gMakerMaticSlot */
    int makerMaticLabel;                /* 0x094 gMakerMaticLabel */
    int arrangementHighlightedSlot;     /* 0x098 gArrangementHighlightedSlot */
    int arrangementOwnSong;             /* 0x09C gArrangementOwnSong */
    int arrangementSelectedSlot;        /* 0x0A0 gArrangementSelectedSlot */
    int unusedA4;                       /* 0x0A4 */
    int shopKind;                       /* 0x0A8 gShopKind */
    int unknownAC;                      /* 0x0AC data_021a2c08, ov018 */
    int unknownB0;                      /* 0x0B0 data_021a2c0c, ov018 */
    int comicHomeTab;                   /* 0x0B4 gComicHomeTab */
    int unusedB8;                       /* 0x0B8 */
    int comicGuidePose;                 /* 0x0BC gComicGuidePose */
    int musicSong;                      /* 0x0C0 gMusicSong */
    int unknownC4;                      /* 0x0C4 data_021a2c20, ov018: the record whose song is edited */
    int editLock;                       /* 0x0C8 gEditLock */
    int comicSelectedPanel;             /* 0x0CC gComicSelectedPanel */
    int unusedD0;                       /* 0x0D0 */
    int jobEditorTab;                   /* 0x0D4 gJobEditorTab */
    int makerMaticKind;                 /* 0x0D8 gMakerMaticKind */
    int playMode;                       /* 0x0DC gPlayMode */
    int unusedE0;                       /* 0x0E0 */
    int unknownE4;                      /* 0x0E4 gMusicEditOption, ov018 */
    int playMaxLives;                   /* 0x0E8 gPlayMaxLives */
    int musicEditTrack;                 /* 0x0EC gMusicEditTrack */
    int unknownF0;                      /* 0x0F0 data_021a2c4c, ov018 */
    int musicEditSong;                  /* 0x0F4 gMusicEditSong */
    int playGame;                       /* 0x0F8 gPlayGame */
    int unusedFC;                       /* 0x0FC */
    int unused100;                      /* 0x100 */
    int shopEntryMode;                  /* 0x104 gShopEntryMode */
    int graphicsMenuObject;             /* 0x108 gGraphicsMenuObject */
    int graphicsObjectExisted;          /* 0x10C gGraphicsObjectExisted */
    int playHighScores;                 /* 0x110 gPlayHighScores */
    int playHighScoreCount;             /* 0x114 gPlayHighScoreCount */
    int unused118;                      /* 0x118 */
    int playSet;                        /* 0x11C gPlaySet */
    int shopShelfPage;                  /* 0x120 gShopShelfPage */
    int playRoundRule;                  /* 0x124 gPlayRoundRule */
    int graphicsPartWidth;              /* 0x128 gGraphicsPartWidth */
    int graphicsEditFrame;              /* 0x12C gGraphicsEditFrame */
    int graphicsEditAnimation;          /* 0x130 gGraphicsEditAnimation */
    int shipKind;                       /* 0x134 gShipKind */
    int graphicsEditTarget;             /* 0x138 gGraphicsEditTarget */
    int makerObject;                    /* 0x13C gMakerObject */
    int unknown140;                     /* 0x140 gMusicImportPattern, ov018: the pattern of a record the game's song is copied from */
    int shipPlaced;                     /* 0x144 gShipPlaced */
    int makerAssemblyItem;              /* 0x148 gMakerAssemblyItem */
    int makerArtItem;                   /* 0x14C gMakerArtItem */
    int playListLength;                 /* 0x150 gPlayListLength */
    int makerTab;                       /* 0x154 gMakerTab */
    int makerItemIcon;                  /* 0x158 gMakerItemIcon */
    int unused15C;                      /* 0x15C */
    int studioSelection;                /* 0x160 gStudioSelection */
    int shopEntryTab;                   /* 0x164 gShopEntryTab */
    int shopSlot;                       /* 0x168 gShopSlot */
} SceneGlobals;
SCENE_GLOBALS_FIELD(SceneGlobals, companyStep, 0x01E);
SCENE_GLOBALS_FIELD(SceneGlobals, shopEntryBooth, 0x038);
SCENE_GLOBALS_FIELD(SceneGlobals, graphicsEditObject, 0x070);
SCENE_GLOBALS_FIELD(SceneGlobals, musicSong, 0x0C0);
SCENE_GLOBALS_FIELD(SceneGlobals, playMode, 0x0DC);
SCENE_GLOBALS_FIELD(SceneGlobals, shopSlot, 0x168);
SCENE_GLOBALS_CHECK(sizeof(SceneGlobals) == 0x16C);

typedef struct SceneGlobalDefaults {
    unsigned char shipShowIntro;   /* 0x00 gShipShowIntro, 1 */
    unsigned char shopFreshEntry;  /* 0x01 gShopFreshEntry, 1 */
    unsigned char unknown02;       /* 0x02 data_020c0b56, 1; set by ExitShop */
    unsigned char unknown03;       /* 0x03 gMusicEditorMode, 1; ov018 */
    short unknown04;               /* 0x04 data_020c0b58 */
    short companyJob;              /* 0x06 gCompanyJob, -1: none */
    short graphicsLastTool;        /* 0x08 gGraphicsLastTool, 1 */
    short pad0A;
    int unknown0C;                 /* 0x0C gMusicEditTempo, -1; ov018 */
    int shopView;                  /* 0x10 gShopView, 1 */
    int jobSelectedPart;           /* 0x14 gJobSelectedPart, -1: none */
    int unknown18;                 /* 0x18 data_020c0b6c, 0; ov015, ov017 */
    int playTempo;                 /* 0x1C gPlayTempo, 120 beats a minute */
    int playList;                  /* 0x20 gPlayList, 0: none */
    int unknown24;                 /* 0x24 gCenterEntry, 3; ov005 */
} SceneGlobalDefaults;
SCENE_GLOBALS_FIELD(SceneGlobalDefaults, companyJob, 0x06);
SCENE_GLOBALS_FIELD(SceneGlobalDefaults, shopView, 0x10);
SCENE_GLOBALS_CHECK(sizeof(SceneGlobalDefaults) == 0x28);

/* The same addresses as gCompanyDoor and gShipShowIntro, the first variable
 * of each block. Each source declares them: the compiler orders some stores
 * differently for a struct and for a plain word that is cast. */
#define gSceneGlobals target_021a2b5c
#define gSceneGlobalDefaults target_020c0b54

#endif
