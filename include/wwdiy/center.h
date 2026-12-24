/* The Distribution Center (ov005, scene mode 7, class CCenter): sending
 * creations ("products") to and receiving them from a friend's DS, a Wii,
 * the Warehouse (Storage Crates on Nintendo Wi-Fi Connection) and the
 * NinSoft Store. Its graphics are in Menu/Center, its texts in message
 * bank 7 (MesgCenterW, 0x07NNNN).
 *
 * CenterScene is the whole screen: the constructor is 0x021df008, InitScene
 * 0x021e1134 loads the graphics and places every control. Field names come
 * from the pictures the controls show. A field still called unknownXXXX has
 * the type and start value the constructor gives it, nothing more is known.
 * CENTER_FIELD checks the offsets.
 *
 * C and C++ compatible. */
#ifndef WWDIY_CENTER_H
#define WWDIY_CENTER_H
#include "wwdiy/scene.h"
#include "wwdiy/save.h"
#include "wwdiy/menu_ui.h"
#include "wwdiy/widget.h"
#include "wwdiy/multiplayer.h"

#define CENTER_CAT2(a, b) a##b
#define CENTER_CAT(a, b) CENTER_CAT2(a, b)
#define CENTER_FIELD(type, field, offset) \
    typedef char CENTER_CAT(center_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define CENTER_CHECK(condition) \
    typedef char CENTER_CAT(center_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Callbacks -----------------------------------------------------------
 * The screen's steps and button handlers are pointers to members of CCenter,
 * kept in one constant table of 661 entries at 0x02204fa0 (the compiler's
 * pool: entries 0 and 1 are the integers 0, 1, 8, 1); the linker map
 * has a second symbol for its second half (entry 512 on) at 0x02205fa0.
 * A source declares the two with the element type it needs:
 *   extern SceneCallback target_02204fa0[];   entry i      CENTER_STEPS
 *   extern SceneCallback target_02205fa0[];   entry 512 + i CENTER_STEPS_2
 * Copies stored in a control have the adjustment lowered by
 * SCENE_CALLBACK_ADJUST, since the controls' receiver is &base.control. */
#define gCenterSteps target_02204fa0
#define gCenterSteps2 target_02205fa0

/* ---- Pictures ------------------------------------------------------------ */
/* CenterScene.spriteSets. LoadSprite's set argument is this number, too. */
enum CenterSpriteSetIndex {
    CENTER_SPRITES_TOP = 0,        /* CenterOT, top screen */
    CENTER_SPRITES_MAIN = 1,       /* CenterOB0, touch screen: everything but the store */
    CENTER_SPRITES_STORE = 2,      /* CenterOB1, touch screen: the NinSoft Store */
    CENTER_SPRITES_TEXT = 3,       /* CenterOB2, one 64 x 32 sprite, text is drawn into it */
    CENTER_SPRITES_FACE = 4,       /* CenterOFace, the Big Name's portrait */
    CENTER_SPRITES_SHELF = 5       /* CenterShelf, the cartridges, records and comics */
};
typedef struct CenterSpriteSet {
    void *cellFile;                /* heap blocks of the two files */
    void *animationFile;
    int cells;                     /* what SetSpriteAnimParams takes */
    int animations;
} CenterSpriteSet;

enum CenterTopSprite {
    CENTER_TOP_SIGNAL = 0,         /* the wireless signal strength (35-42) */
    CENTER_TOP_SIGN = 1,           /* "Distribution Center" (43), "Warehouse" (44), "NinSoft Store" (45) */
    CENTER_TOP_WORKER = 2,         /* the girl in the yellow shirt with a box (47), the store owner (48) */
    CENTER_TOP_TRUCK = 3,          /* the lorry (50) */
    CENTER_TOP_SPRITE4 = 4,        /* hidden at the start */
    CENTER_TOP_CARRIER = 5,        /* a walking figure with a box (54), hidden at the start */
    CENTER_TOP_BOXES = 6           /* a pile of boxes (205), hidden at the start */
};

/* CenterScene.footerButtons and footerCallbacks. 0-14 are sprite set 1,
 * 15-22 the store's copies (sprite set 2). */
enum CenterButton {
    CENTER_BUTTON_LEAVE = 0,       /* the globe with the arrow: back to the main menu */
    CENTER_BUTTON_BACK = 1,        /* "Back", a door, left */
    CENTER_BUTTON_OK = 2,
    CENTER_BUTTON_SEND = 3,        /* DS: give a product */
    CENTER_BUTTON_REQUEST = 4,     /* DS: ask for a product of the partner's catalog */
    CENTER_BUTTON_SHIP = 5,        /* Storage Crate, Wii */
    CENTER_BUTTON_RECEIVE = 6,
    CENTER_BUTTON_DELETE = 7,
    CENTER_BUTTON_CHANGE = 8,
    CENTER_BUTTON_REGISTER_WIRELESS = 9, /* "Register wirelessly" */
    CENTER_BUTTON_REGISTER_CODE = 10,    /* "Register with friend code" */
    CENTER_BUTTON_STAMP_OK = 11,   /* the wide "OK" with the stamp */
    CENTER_BUTTON_NOTICE = 12,     /* "Wireless Communication Notice" */
    CENTER_BUTTON_NEXT = 13,       /* next page of a notice */
    CENTER_BUTTON_PREVIOUS = 14,   /* the page "Back" */
    CENTER_BUTTON_STORE_BACK = 15,
    CENTER_BUTTON_STORE_RECEIVE = 16,
    CENTER_BUTTON_STORE_BIO = 17,  /* "Big Name Bio" */
    CENTER_BUTTON_STORE_OK = 18,
    CENTER_BUTTON_STORE_ENTER = 19, /* enter a game in the design challenge */
    CENTER_BUTTON_STORE_NEXT = 20,
    CENTER_BUTTON_STORE_PREVIOUS = 21,
    CENTER_BUTTON_STORE_STAMP_OK = 22,
    CENTER_BUTTONS = 23
};

/* CenterScene.cards. */
enum CenterCard {
    CENTER_CARD_CLIP = 0,          /* the clip of the board */
    CENTER_CARD_HEADING = 1,       /* not drawn from the layout table: hidden, anim 0 */
    CENTER_CARD_WII = 2,           /* first menu */
    CENTER_CARD_DS = 3,
    CENTER_CARD_WFC = 4,
    CENTER_CARD_SHIP = 5,          /* Wii menu */
    CENTER_CARD_RECEIVE = 6,
    CENTER_CARD_WAREHOUSE = 7,     /* Nintendo WFC menu */
    CENTER_CARD_STORE = 8,         /* "NinSoft Store" */
    CENTER_CARD_WFC_SETTINGS = 9,
    CENTER_CARD_FRIEND_SETTINGS = 10,
    CENTER_CARD_YOUR_CRATES = 11,  /* Warehouse menu */
    CENTER_CARD_FRIEND_CRATES = 12,
    CENTER_CARD_CRATE_OWNER = 13,  /* the label "Your Crates" (133) or a friend's name (134) */
    CENTER_CARD_DOORS = 14,        /* 14-19 the doors of the crates, crate row * 3 + kind */
    CENTER_CARD_BALLOONS = 20,     /* 20-25 the balloons with the remaining days, probably */
    CENTER_CARDS = 26
};

/* CenterScene.storeSprites. */
enum CenterStoreSprite {
    CENTER_STORE_GAMES = 0,        /* store menu: "Games" */
    CENTER_STORE_CHALLENGE = 1,    /* "Design Challenge" */
    CENTER_STORE_THEME_NEXT = 2,   /* the "#" flags at x 76 and 33 */
    CENTER_STORE_THEME_PREVIOUS = 3,
    CENTER_STORE_SORT = 4,         /* "Sort Order" */
    CENTER_STORE_DETAILS = 5,
    CENTER_STORE_WEEKLY = 6,       /* the tabs "Weekly Games", "Big Name Games", "Theme Games" */
    CENTER_STORE_BIG_NAME = 7,
    CENTER_STORE_THEME = 8,
    CENTER_STORE_SORT_NAME = 9,    /* the order in use: 84 "Newest", 85 "Oldest", 86 "By Title", 87 "Big Name" */
    CENTER_STORE_SCROLL_TRACK = 10, /* the scroll bar: touch area, arrows, thumb */
    CENTER_STORE_SCROLL_UP = 11,
    CENTER_STORE_SCROLL_DOWN = 12,
    CENTER_STORE_THUMB = 13,       /* 13-21 its middle pieces */
    CENTER_STORE_THUMB_TOP = 22,
    CENTER_STORE_THUMB_BOTTOM = 23,
    CENTER_STORE_SPRITES = 24
};

/* CenterScene.roomScreens (tiles CenterB0, top screen). */
enum CenterRoomScreen {
    CENTER_ROOM_HALL = 0,          /* CenterRoom: the inside of the Center */
    CENTER_ROOM_BOARD6 = 1,        /* CenterBoard6: "'s Friend Code" */
    CENTER_ROOM_SKY = 2,           /* CenterBldg3: the sky */
    CENTER_ROOM_STREET = 3         /* CenterBldg2: the road and the river the carriers cross */
};
/* CenterScene.screens (tiles CenterB1, 17 on CenterB2). */
enum CenterScreen {
    CENTER_SCREEN_ATTENTION0 = 0,  /* the notices' page */
    CENTER_SCREEN_ATTENTION1 = 1,
    CENTER_SCREEN_BASE = 2,        /* the desk behind the board */
    CENTER_SCREEN_BOARD0 = 3,      /* the board: plain, with paper, with two cards */
    CENTER_SCREEN_BOARD1 = 4,
    CENTER_SCREEN_BOARD2 = 5,
    CENTER_SCREEN_BOARD5 = 6,      /* the friend list */
    CENTER_SCREEN_BOARD7 = 7,      /* friend name, typed */
    CENTER_SCREEN_BOARD3 = 8,
    CENTER_SCREEN_BOARD4 = 9,      /* friend code, typed */
    CENTER_SCREEN_PAPER0 = 10,     /* the paper alone: plain, two cards, friend lists */
    CENTER_SCREEN_PAPER1 = 11,
    CENTER_SCREEN_PAPER2 = 12,     /* friends with the marks of their crates */
    CENTER_SCREEN_PAPER3 = 13,
    CENTER_SCREEN_BOX_MINE = 14,   /* CenterBoxM: own crates */
    CENTER_SCREEN_BOX_OTHER = 15,  /* CenterBoxO: a friend's crates */
    CENTER_SCREEN_NTD_H0 = 16,     /* 16-25 the NinSoft Store (Ntd*) */
    CENTER_SCREEN_NTD_H1 = 17,
    CENTER_SCREEN_NTD_N0 = 18,
    CENTER_SCREEN_NTD_N1 = 19,
    CENTER_SCREEN_NTD_T0 = 20,
    CENTER_SCREEN_NTD_T1 = 21,
    CENTER_SCREEN_NTD = 22,        /* the store's menu */
    CENTER_SCREEN_NTD_T3 = 23,
    CENTER_SCREEN_NTD_N2 = 24,
    CENTER_SCREEN_NTD_T2 = 25,
    CENTER_SCREENS = 26
};

/* CenterScene.connection: the first menu. */
enum CenterConnection {
    CENTER_CONNECTION_WII = 0,     /* WarioWare: D.I.Y. Showcase */
    CENTER_CONNECTION_DS = 1,
    CENTER_CONNECTION_WFC = 2      /* Nintendo Wi-Fi Connection */
};
enum CenterWiiChoice {
    CENTER_WII_SHIP = 0,
    CENTER_WII_RECEIVE = 1
};
enum CenterWfcChoice {
    CENTER_WFC_WAREHOUSE = 0,
    CENTER_WFC_STORE = 1,
    CENTER_WFC_SETTINGS = 2,       /* the connection settings: scene mode 8 */
    CENTER_WFC_FRIENDS = 3         /* the friend roster */
};
/* CenterScene.heading: the line DrawBoardHeading copies from
 * titleScreen onto the board. The store has none. */
enum CenterHeading {
    CENTER_HEADING_CONNECT = 2,    /* "Connect with...?" is row 1 of the picture; rows by gCenterHeadingRows */
    CENTER_HEADING_WFC = 3,
    CENTER_HEADING_CRATES = 5,
    CENTER_HEADING_WII = 11
};
/* gCenterEntry. */
enum CenterEntry {
    CENTER_ENTRY_WAREHOUSE = 0,    /* back from trying a crate's product: put it on the shelf */
    CENTER_ENTRY_STORE = 1,        /* the same with a game of the NinSoft Store */
    CENTER_ENTRY_WFC_SETTINGS = 2, /* back from mode 8 */
    CENTER_ENTRY_START = 3
};
#define CENTER_NOTICE_LAST_PAGE 1
#define CENTER_CATALOG_SIZE 0x5B00     /* the headers of one kind */

/* ---- The link ------------------------------------------------------------
 * Two players (or a DS and a Wii) exchange one-byte commands and data
 * blocks; each has a sending and a receiving handle. The commands
 * (SendLinkCommand sends, ReadPartnerCommand reads): */
enum CenterLinkCommand {
    CENTER_LINK_NONE = 0,
    CENTER_LINK_SEND = 1,          /* "I give you a product" */
    CENTER_LINK_REQUEST = 2,       /* "I want a product of your catalog" */
    CENTER_LINK_YES = 3,           /* answers */
    CENTER_LINK_NO = 4,
    CENTER_LINK_RECEIVE_WII = 6,   /* to the Wii: ready for its product */
    CENTER_LINK_KEPT = 7,          /* Wii: the product was kept, nothing follows */
    CENTER_LINK_RETURNED = 8,      /* returned, and the catalog follows */
    CENTER_LINK_KEPT_CATALOG = 9   /* kept, and the new catalog follows */
};
/* The state of a handle (word 1 of it, MpHandle state in multiplayer.h):
 * 1 and 2 are under way. */
#define CENTER_LINK_DONE 3
#define CENTER_LINK_FAILED 4
/* CenterScene.link (ConstructCenterLink). Handles: the state is at
 * +0x4, the bytes done at +0xC (MpSRHandle in wwdiy/multiplayer.h). */
typedef struct CenterLink {
    unsigned char connected;       /* 0x00 OpenLink: a partner is connected */
    unsigned char badCommand;      /* 0x01 a command failed or was 10 or more */
    unsigned char pad2[2];
    SceneCallback unknown4;
    MpSimpleSendHandle dataOut;    /* 0x0C */
    MpSimpleRecvHandle dataIn;     /* 0x58 */
    MpSimpleSendHandle commandOut; /* 0x98 sends sentCommand */
    MpSimpleRecvHandle commandIn;  /* 0xE4 receives into receivedCommand */
    unsigned char sentCommand;     /* 0x124 enum CenterLinkCommand */
    unsigned char receivedCommand; /* 0x125 */
    unsigned char pad126[2];
} CenterLink;
CENTER_FIELD(CenterLink, dataIn, 0x58);
CENTER_FIELD(CenterLink, commandOut, 0x98);
CENTER_FIELD(CenterLink, commandIn, 0xE4);
CENTER_FIELD(CenterLink, receivedCommand, 0x125);
CENTER_CHECK(sizeof(CenterLink) == 0x128);

/* Where the Center opens; scene_globals.h, so it outlives the scene. */
#define gCenterEntry target_020c0b78        /* enum CenterEntry */

/* ---- Texts -------------------------------------------------------------- */
/* An image text is drawn into, with NitroSystem's canvases on it (0x50 bytes). */
typedef struct CenterTextCanvas {
    CanvasSurface image;
    SceneCharCanvas charCanvas;    /* 0x28 */
    SceneTextCanvas textCanvas;    /* 0x40 */
} CenterTextCanvas;
CENTER_FIELD(CenterTextCanvas, charCanvas, 0x28);
CENTER_CHECK(sizeof(CenterTextCanvas) == 0x50);
#define CENTER_MESSAGE(index) (0x070000 + (index)) /* an id of bank 7, MesgCenterW */

/* Former names of fields, for sources that still use them. */

/* ---- The scene ----------------------------------------------------------- */
typedef struct CenterScene {
    SceneBase base;                /* 0x0000 */
    /* 0x24C8 enum CenterSpriteSet: Menu/Center/<name>.NCER and .NANR */
    CenterSpriteSet spriteSets[6];
    /* 0x2528 Menu/Center/Center_Sort.txt, the digits 0-9 as Shift-JIS text */
    void *sortTable;
    int sortTableSize;             /* 0x252C */
    unsigned char loaded;          /* 0x2530 InitScene sets it at its end */
    int timer;                     /* 0x2534 frames; counted up and compared by many steps */
    unsigned char unknown2538;     /* 0x2538 */
    /* 0x253C the page shown: a page routine (CenterPage), called (1,
     * entering, 0) and (0, leaving, ...) */
    SceneCallback page;
    /* 0x2544 the page function to switch to, called (show, first, prepare);
     * set while a switch waits */
    SceneCallback nextPage;
    /* 0x254C its `first` argument: the page is entered from above, not
     * returned to */
    unsigned char nextPageFirst;
    /* 0x254D the step ran this frame (CanStepRun) */
    unsigned char stepRan;
    /* 0x254E SetCenterStep: base.control.step is set */
    unsigned char stepSet;
    /* 0x254F buttons change without their press sound */
    unsigned char quietButtons;
    unsigned char unknown2550;     /* 0x2550 */
    /* 0x2551 1 at construction; clear while the save manager loads a product
     * (UpdateCasePreview) */
    unsigned char saveIdle;
    /* 0x2554 the game whose title screen DrawCaseThumbnail still has to draw on the case; 0 none */
    int thumbnailSource;
    int unknown2558;               /* 0x2558 */
    /* 0x255C the control the red frames are on
     * (SelectControl); 0 none */
    int focused;
    /* 0x2560 five callbacks of the shelf page, set by
     * RunShelfPage */
    /* The five callbacks of RunShelfPage: Back was pressed (after the fade). */
    SceneCallback onShelfBack;
    /* 0x2568 The product was put on the shelf and saved. */
    SceneCallback onStocked;
    SceneCallback onPicked2;       /* 0x2570 */
    SceneCallback onPicked3;       /* 0x2578 */
    /* 0x2580 OK while a product to ship is chosen. */
    SceneCallback onShelfOk;
    /* 0x2588 the step of the network request, run while a waiting window is
     * shown */
    SceneCallback requestStep;
    /* 0x2590 run once the connection is closed (CloseLinkThen) */
    SceneCallback afterDisconnect;
    unsigned char pad2598[0x25A0 - 0x2598];
    unsigned char unknown25A0;     /* 0x25A0 */
    /* 0x25A1 probably: this DS opened the connection ("Be the Host"); when
     * both sides ask at once, the host's request wins */
    unsigned char isHost;
    /* 0x25A4 partner search: the row (0-2) of the chosen host */
    int partnerRow;
    /* 0x25A8 the page with the box "Send" and the catalog "View" is up */
    unsigned char choosingBox;
    unsigned char keepShelf;       /* 0x25A9 the next shelf page does not load the shelf again */
    /* 0x25AA 1: own products, to send one; 0: the partner's catalog, to
     * request one */
    unsigned char sending;
    /* 0x25AB 1 while the shelf shows the player's own products (the title tab has the player's name, the button is Send), 0 for the partner's catalog: the name in CenterScene is the wrong way round. */
    unsigned char ownShelf;
    /* 0x25AC probably: a received product is in the hand, to be put on the
     * shelf */
    unsigned char stocking;
    unsigned char requestOpen;     /* 0x25AD a send or request was sent and is not answered */
    /* 0x25AE the partner's command came "just one step ahead" of it */
    unsigned char partnerWasFirst;
    /* 0x25AF the same, to be told when the partner's request is opened */
    unsigned char tellRequestWasFirst;
    int partnerCommand;            /* 0x25B0 CENTER_LINK_* command that came first */
    /* 0x25B4 the product sent answers a request, so the shelf comes back
     * afterwards */
    unsigned char answeringRequest;
    /* 0x25B5 the own catalog changed and is sent along with the answer
     * ("Sending new catalog") */
    unsigned char sendsCatalog;
    /* 0x25B8 enum SaveKind-like kind (0 game, 1 record, 2 comic) of the
     * product that moves */
    int productKind;
    /* 0x25BC bytes such a product takes: 0x10000 game, 0x2000 record,
     * 0x3800 comic; told to the Wii */
    int productSpace;
    int productSlot;               /* 0x25C0 its slot in the sender's record */
    int accepted;                  /* 0x25C4 the receiver kept it; 0 when it was returned */
    int kindTab;                   /* 0x25C8 the tab chosen: 0 games, 1 records, 2 comics */
    /* 0x25CC the shelf of the product previewed on the top screen: enum
     * SaveKind */
    int previewKind;
    int shelfKind;                 /* 0x25D0 what the shelf goes back to after a prompt */
    int shelfSlot;                 /* 0x25D4 */
    /* 0x25D8 enum SaveKind of the shelf being saved (StartShelfSave) */
    int savingKind;
    /* 0x25DC draw the store's rows again (DrawStoreRows) */
    unsigned char storeListDirty;
    /* 0x25DD which of two swing animations sortArrow plays next */
    unsigned char sortArrowFlip;
    /* 0x25DE the product on the shelf may be sent or requested; 1 at construction */
    unsigned char shelfActive;
    /* 0x25DF the notice opened by itself on the first visit; 0: from its
     * button */
    unsigned char noticeOnEntry;
    /* 0x25E0 page of the notice shown: 0 or 1 */
    int noticePage;
    /* 0x25E4 enum CenterConnection, the card chosen in the first menu */
    int connection;
    int wiiChoice;                 /* 0x25E8 enum CenterWiiChoice */
    int wfcChoice;                 /* 0x25EC enum CenterWfcChoice */
    /* 0x25F0 the store menu: 0 Games, 1 Design Challenge */
    int storeChoice;
    /* 0x25F4 see IsInWarehouse */
    unsigned char inWarehouse;
    /* 0x25F5 the store's graphics are loaded */
    unsigned char inStore;
    /* 0x25F6 the signal shown is the Wi-Fi link's, not the local wireless one's */
    unsigned char signalOfWifi;
    /* 0x25F7 the case shows its back */
    unsigned char caseTurned;
    /* 0x25F8 frames before the thumbnail and the case button appear */
    int thumbnailDelay;
    /* 0x25FC the delivery shown on the top screen
     * (StartDelivery): the route, 0-7 */
    int deliveryRoute;
    SceneCallback afterDelivery;   /* 0x2600 run when its picture has left the screen */
    /* 0x2608 20.12 pixels */
    int streetScroll;
    /* 0x260C 20.12 pixels walked; -30 at the start, 0x100 crosses the screen */
    int carrierX;
    /* 0x2610 20.12 */
    int carrierAcceleration;
    /* 0x2614 bytes to upload, for the progress shown while shipping */
    /* Bytes (or steps) of the delivery in progress, not only uploads. */
    int deliveryTotal;
    int deliveryDone;              /* 0x2618 */
    /* 0x261C 1: the carrier walks by time, 0: by deliveryDone /
     * deliverySize */
    unsigned char deliveryTimed;
    unsigned char deliveryReturns; /* 0x261D the carrier walks back */
    unsigned char deliveryLoaded;  /* 0x261E and carries a box */
    unsigned char deliveryArrived; /* 0x261F */
    unsigned char deliveryShown;   /* 0x2620 */
    /* 0x2621 the carrier stays where it fell */
    unsigned char deliveryFailed;
    unsigned char topSpriteShown[7]; /* 0x2622 visibility of topSprites, put back after a delivery */
    unsigned char pad2629[0x262C - 0x2629];
    /* 0x262C attached to the scene's control; every other list but
     * sortList is attached to it */
    MenuList root;
    MenuList topList;              /* 0x2704 the top screen's sprites */
    MenuSprite topSprites[7];      /* 0x27DC enum CenterTopSprite */
    /* 0x31EC top screen: the clipboard that slides in ("Notice from the
     * Distribution Center!", a friend code) */
    MenuList noticeList;
    MenuSprite noticeSprites[3];   /* 0x32C4 0 the clip, 1 the friend code's boxes, 2 the title */
    /* 0x3714 top screen: a case's side note, "Available until" and
     * "#Shipped" */
    MenuList shelfInfoList;
    MenuSprite shelfInfoSprites[2];/* 0x37EC 0 "Available until" paper, 1 "#Shipped" tag */
    MenuSprite untilDigits[4];     /* 0x3ACC */
    MenuSprite shippedDigits[3];   /* 0x408C */
    MenuList titleList;            /* 0x44DC */
    /* 0x45B4 0 the title tab (121), 1 and 2 the "1234" book button (two
     * sprite sets) */
    MenuSprite titleSprites[3];
    /* 0x4A04 the row of buttons at the bottom of the touch screen */
    MenuList footerList;
    MenuSprite footerButtons[23];  /* 0x4ADC enum CenterButton */
    /* 0x6BEC the clipboard that slides in: its clip, the keyboard */
    MenuList boardList;
    MenuList paperList;            /* 0x6CC4 the paper on the board: cards, lists */
    /* 0x6D9C the Storage Crate (two crates each of games, records and
     * comics) */
    MenuList crateList;
    MenuSprite cards[26];          /* 0x6E74 enum CenterCard */
    MenuList friendChoiceList;     /* 0x93D4 */
    MenuSprite friendChoices[4];   /* 0x94AC four bars at y 70 + 20i */
    MenuList friendList;           /* 0x9A6C a page of five friends */
    MenuSprite friendRows[5];      /* 0x9B44 the name bars */
    MenuSprite friendMarks[5];     /* 0xA274 animation 157: a green ring, 158: a "?" */
    MenuSprite friendNumbers[5][2];/* 0xA9A4 two digits each */
    /* 0xB804 the small game, record and comic marks: what the friend's
     * crate holds */
    MenuSprite friendCrateIcons[5][3][2];
    MenuList friendPageList;       /* 0xE324 */
    MenuSprite friendPageTabs[10]; /* 0xE3FC */
    MenuSprite friendPageNumbers[10];/* 0xF25C 1, 6, 11 ... 46: the first friend of the page */
    MenuList choiceList;           /* 0x100BC */
    MenuSprite choiceSprites[2];   /* 0x10194 0 the box "Send", 1 the catalog "View" */
    MenuList kindTabList;          /* 0x10474 */
    MenuSprite kindTabs[3];        /* 0x1054C Games, Records, Comics */
    ShelfMedia crateItems[3][2];   /* 0x1099C the products in the crates */
    MenuSprite crateEmptyMarks[3][2];/* 0x11254 "Empty" (animation 143) */
    MenuList storeList;            /* 0x11AF4 the NinSoft Store's controls (sprite set 2) */
    MenuSprite storeSprites[24];   /* 0x11BCC enum CenterStoreSprite */
    MenuList storeDigitList;       /* 0x13E4C */
    MenuSprite storeDigits[2][2];  /* 0x13F24 */
    MenuList storeRowList;         /* 0x144E4 */
    MenuList storeRowContents;     /* 0x145BC attached to storeRowList */
    MenuSprite storeRows[8];       /* 0x14694 the touch areas of the rows */
    ShelfMedia storeItems[8];      /* 0x15214 */
    MenuSprite storeLoadingMarks[8];/* 0x15DB4 "Now Loading" */
    MenuSprite storeRowSprites[8]; /* 0x16934 sprite set 3: the row's text, probably */
    MenuList storeCountList;       /* 0x174B4 */
    MenuSprite storeCountDigits[2][2][2];/* 0x1758C */
    MenuSprite enteredStamp;       /* 0x1810C */
    MenuList bioList;              /* 0x1827C the Big Name Bio */
    MenuSprite bioFace;            /* 0x18354 sprite set 4 (CenterOFace): the portrait */
    MenuSprite bioText;            /* 0x184C4 sprite set 3 */
    /* 0x18634 the sort order window, attached to the scene's control */
    MenuList sortList;
    MenuList sortRowList;          /* 0x1870C */
    MenuSprite sortRows[3];        /* 0x187E4 */
    MenuSprite sortLabels[3];      /* 0x18C34 "Newest", "Oldest", "By Title" */
    MenuSprite sortArrow;          /* 0x19084 */
    Shelf shelf;                   /* 0x191F4 */
    Keyboard *keyboard;            /* 0x22BD8 */
    /* 0x22BDC the package of the product shown, on the top screen */
    CreationCase packageCase;
    /* 0x22E98 the case's sprites: title, author, brand, dates ... */
    MenuSprite caseSprites[36];
    /* 0x26258 the box that flies between the screens, probably (sprite set
     * 1) */
    MenuSprite movingBox;
    MenuSprite movingBoxB;         /* 0x263C8 the same for sprite set 2 */
    MenuList carrierList;          /* 0x26538 */
    /* 0x26610 the little figures that bring the product
     * (gCenterCarrierSprites: sprite set, animation) */
    MenuSprite carriers[12];
    MenuPromptSprite savingWindow; /* 0x27750 sprite set 1 */
    MenuPromptSprite savingWindowB;/* 0x278E0 sprite set 2 */
    MenuSprite wirelessMarks[3];   /* 0x27A70 animation 168: the DS mark */
    /* 0x27EC0 the red frames: on paperList, crateList, storeList, sortList */
    MenuSprite selectionMarks[4];
    MenuWidget control28480;       /* 0x28480 attached to the scene's control */
    MenuWidget control28548;       /* 0x28548 */
    MenuWidget control28610;       /* 0x28610 not attached by InitScene */
    MenuWidget control286D8;       /* 0x286D8 */
    SceneFade fade;                /* 0x287A0 */
    BgLayer roomScreens[4];        /* 0x2887C enum CenterRoomScreen */
    BgLayer screens[26];           /* 0x288CC enum CenterScreen */
    /* 0x28AD4 CenterFrameM.NSCR: the shelf's page tabs, own shelf */
    BgLayer frameMine;
    /* 0x28AE8 CenterFrameO.NSCR: the same, the partner's catalog */
    BgLayer frameOther;
    BgLayer catalogMine0;          /* 0x28AFC CenterCatalogM0.NSCR */
    BgLayer catalogOther;          /* 0x28B10 CenterCatalogO.NSCR */
    BgLayer catalogMine1;          /* 0x28B24 CenterCatalogM1.NSCR */
    /* 0x28B38 CenterTitle.NSCR: the headings of the board, a few rows each */
    BgLayer titleScreen;
    BgLayer baseWindow1;           /* 0x28B4C Menu/Misc/MBaseWindow1.NSCR */
    BgLayer baseWindow2;           /* 0x28B60 Menu/Misc/MBaseWindow2.NSCR */
    /* 0x28B74 an empty text tilemap, built with ConstructTilemap */
    BgLayer buffer28B74;
    CenterTextCanvas text28B88;    /* 0x28B88 26 x 5 tiles */
    CenterTextCanvas text28BD8;    /* 0x28BD8 32 x 20 tiles */
    CenterTextCanvas text28C28;    /* 0x28C28 16 x 2 tiles */
    CenterTextCanvas text28C78;    /* 0x28C78 17 x 2 tiles */
    MenuTextBuffer textBuffer;     /* 0x28CC8 */
    /* 0x28D14 probably the top screen's layout
     * (SetTopScreen); 3 none */
    int topLayout;
    /* 0x28D18 the touch screen's layout, 0-24
     * (SetBoardScreen); 25 none */
    int layout;
    /* 0x28D1C SetTopScreen calls this frame */
    int topScreenSets;
    /* 0x28D20 SetBoardScreen calls this frame */
    int boardScreenSets;
    /* 0x28D24 by BG layer: 1 copied to VRAM every frame, 0 only after a change; 1 at construction */
    unsigned char uploadLayer[8];
    /* 0x28D2C the main screen behind the window is darkened (DimBehindWindow) */
    unsigned char dimmed;
    /* 0x28D30 the main screen's brightness to reach */
    int brightness;
    unsigned char unknown28D34;    /* 0x28D34 1 at construction */
    /* 0x28D38 run when the board has slid out, before the page changes */
    SceneCallback onBoardOut;
    /* 0x28D40 run when the board has slid out, before the page changes */
    int onBoardOutArgument;
    /* 0x28D44 run once when the new page has slid in */
    SceneCallback onPageShown;
    /* 0x28D4C 0 paperList is on the board, 1 crateList */
    int boardPaper;
    int heading;                   /* 0x28D50 enum CenterHeading */
    /* 0x28D54 what each footer button does, by enum CenterButton */
    SceneCallback footerCallbacks[23];
    /* 0x28E0C the text of the hint window on the top screen (ShowHint) */
    int hint;
    /* 0x28E10 PreviewCreation is loading a creation */
    unsigned char caseLoading;
    /* 0x28E11 the case is drawn a frame later (caseWait) */
    unsigned char casePending;
    /* 0x28E12 CancelCaseLoad was called */
    unsigned char caseCancelled;
    /* 0x28E14 the creation being loaded: enum SaveKind, 3 none */
    int loadKind;
    /* 0x28E18 the creation being loaded: enum SaveKind, 3 none */
    int loadSlot;
    /* 0x28E1C enum CenterCaseSource */
    int loadSource;
    /* 0x28E20 the one to load next; 3 none */
    int queuedKind;
    /* 0x28E24 the one to load next; 3 none */
    int queuedSlot;
    /* 0x28E28 the one to load next; 3 none */
    int queuedSource;
    /* 0x28E2C frames */
    int caseWait;
    /* 0x28E30 the creation on the case: enum SaveKind; 3 at construction */
    int caseKind;
    /* 0x28E34 -1 the one loaded in the save's work buffer */
    int caseSlot;
    /* 0x28E38 the whole creation is loaded, not only its header: its title screen can be drawn */
    unsigned char caseHasBody;
    /* 0x28E3C enum CenterCaseSource */
    int caseSource;
    /* 0x28E40 the note beside the case: "Available until" month and day */
    unsigned char untilMonth;
    /* 0x28E41 the note beside the case: "Available until" month and day */
    unsigned char untilDay;
    /* 0x28E42 redraw the note when it has slid out */
    unsigned char noteChanged;
    /* 0x28E44 the note "#Shipped"; -1 shows the date instead */
    int shippedCount;
    /* 0x28E48 28E48-28E74: the settings of OpenPartnerSearch, message ids first. Hint while searching */
    int searchHint;
    /* 0x28E4C "Be the Host" */
    int hostLabel;
    /* 0x28E50 the question when a partner answers */
    int askText;
    /* 0x28E54 the partner refused */
    int refusedText;
    /* 0x28E58 this player refused; -1 none */
    int refusingText;
    /* 0x28E5C the exchange starts */
    int startText;
    /* 0x28E60 the player who joined is asked, too; else it accepts at once */
    unsigned char childAsks;
    /* 0x28E64 both accepted: the exchange's first action */
    SceneCallback onPartner;
    /* 0x28E6C after the exchange's window has closed */
    SceneCallback onExchanged;
    /* 0x28E74 after the exchange's window has closed */
    SceneCallback onSearchCancel;
    /* 0x28E7C the 0x128-byte object of the DS-to-DS and Wii exchange
     * (ConstructCenterLink) */
    struct CenterLink *link;
    unsigned char unknown28E80;    /* 0x28E80 */
    /* 0x28E81 a lost connection ends what is going on
     * (WatchLink) */
    unsigned char watchesLink;
    unsigned char watchesLinkInput;/* 0x28E82 */
    SceneCallback onLinkLost;      /* 0x28E84 what then runs */
    /* 0x28E8C the exchange went wrong; every step sets it on an unexpected
     * answer */
    unsigned char linkFailed;
    /* 0x28E8D after the exchange's window has closed */
    unsigned char linkErrorShown;
    int wiiCommand;                /* 0x28E90 the Wii's answer, CENTER_LINK_* 7-9 */
    unsigned char unknown28E94;    /* 0x28E94 */
    unsigned char unknown28E95;    /* 0x28E95 */
    SceneCallback unknown28E98;    /* 0x28E98 */
    unsigned char unknown28EA0;    /* 0x28EA0 */
    unsigned char unknown28EA1;    /* 0x28EA1 */
    unsigned char pad28EA2[0x28EA4 - 0x28EA2];
    /* 0x28EA4 three catalogs of CENTER_CATALOG_SIZE bytes, one per kind:
     * the headers of the partner's products (the Wii, a friend's DS). */
    unsigned char catalogs[0x11100];
    unsigned char *catalogData;  /* 0x39FA4 points to catalogs */
    /* 0x39FA8 the product shown in the shelf's extra slot instead of the received one; 0 none */
    int shelfExtraHeader;
    void *ownName;                 /* 0x39FAC 0x20 heap bytes: probably the player's name */
    /* 0x39FB0 0x20 heap bytes: the partner's name, {0} of the texts */
    void *partnerName;
    /* 0x39FB4 a packed product or store list on its way; the largest is a
     * whole game with its bio, 0x111F4 bytes */
    unsigned char transferBuffer[0x4B1A8 - 0x39FB4];
    /* 0x4B1A8 4B1A8-4B1B8: the job of the pack thread (PackThreadMain) */
    int packSource;
    /* 0x4B1AC bytes to pack; 0 unpacks */
    int packSize;
    /* 0x4B1B0 start of the packed data in packBuffer */
    int packOffset;
    /* 0x4B1B4 start of the packed data in packBuffer */
    int packTarget;
    /* 0x4B1B8 bytes in transferBuffer */
    int transferSize;
    unsigned char pad4B1BC[0x4BA7C - 0x4B1BC];
    /* 0x4BA7C start of the packed data in packBuffer */
    unsigned char packThreadStarted;
    unsigned char pad4BA7D[3];
    unsigned char checksumWork[0x100]; /* 0x4BA80 passed to IsCreationHeaderChecksumValid */
    unsigned char soundA[8];       /* 0x4BB80 a sound handle */
    unsigned char soundB[8];       /* 0x4BB88 a sound handle */
    /* 0x4BB90 frames until delayedSound plays */
    int soundDelay;
    /* 0x4BB94 frames until delayedSound plays */
    int delayedSound;
    /* 0x4BB98 the delay counts only while a window is open */
    unsigned char delayedSoundNeedsWindow;
    unsigned char pad4BB99[0x4BB9C - 0x4BB99];
    /* 0x4BB9C a second virtual base: an update task (ConstructTask) */
    unsigned char task[0x24];
} CenterScene;
CENTER_FIELD(CenterScene, spriteSets, 0x24C8);
CENTER_FIELD(CenterScene, sortTable, 0x2528);
CENTER_FIELD(CenterScene, sortTableSize, 0x252C);
CENTER_FIELD(CenterScene, loaded, 0x2530);
CENTER_FIELD(CenterScene, timer, 0x2534);
CENTER_FIELD(CenterScene, unknown2538, 0x2538);
CENTER_FIELD(CenterScene, page, 0x253C);
CENTER_FIELD(CenterScene, nextPage, 0x2544);
CENTER_FIELD(CenterScene, nextPageFirst, 0x254C);
CENTER_FIELD(CenterScene, stepRan, 0x254D);
CENTER_FIELD(CenterScene, stepSet, 0x254E);
CENTER_FIELD(CenterScene, quietButtons, 0x254F);
CENTER_FIELD(CenterScene, unknown2550, 0x2550);
CENTER_FIELD(CenterScene, saveIdle, 0x2551);
CENTER_FIELD(CenterScene, thumbnailSource, 0x2554);
CENTER_FIELD(CenterScene, unknown2558, 0x2558);
CENTER_FIELD(CenterScene, focused, 0x255C);
CENTER_FIELD(CenterScene, onShelfBack, 0x2560);
CENTER_FIELD(CenterScene, onStocked, 0x2568);
CENTER_FIELD(CenterScene, onPicked2, 0x2570);
CENTER_FIELD(CenterScene, onPicked3, 0x2578);
CENTER_FIELD(CenterScene, onShelfOk, 0x2580);
CENTER_FIELD(CenterScene, requestStep, 0x2588);
CENTER_FIELD(CenterScene, afterDisconnect, 0x2590);
CENTER_FIELD(CenterScene, unknown25A0, 0x25A0);
CENTER_FIELD(CenterScene, isHost, 0x25A1);
CENTER_FIELD(CenterScene, partnerRow, 0x25A4);
CENTER_FIELD(CenterScene, choosingBox, 0x25A8);
CENTER_FIELD(CenterScene, keepShelf, 0x25A9);
CENTER_FIELD(CenterScene, sending, 0x25AA);
CENTER_FIELD(CenterScene, ownShelf, 0x25AB);
CENTER_FIELD(CenterScene, stocking, 0x25AC);
CENTER_FIELD(CenterScene, requestOpen, 0x25AD);
CENTER_FIELD(CenterScene, partnerWasFirst, 0x25AE);
CENTER_FIELD(CenterScene, tellRequestWasFirst, 0x25AF);
CENTER_FIELD(CenterScene, partnerCommand, 0x25B0);
CENTER_FIELD(CenterScene, answeringRequest, 0x25B4);
CENTER_FIELD(CenterScene, sendsCatalog, 0x25B5);
CENTER_FIELD(CenterScene, productKind, 0x25B8);
CENTER_FIELD(CenterScene, productSpace, 0x25BC);
CENTER_FIELD(CenterScene, productSlot, 0x25C0);
CENTER_FIELD(CenterScene, accepted, 0x25C4);
CENTER_FIELD(CenterScene, kindTab, 0x25C8);
CENTER_FIELD(CenterScene, previewKind, 0x25CC);
CENTER_FIELD(CenterScene, shelfKind, 0x25D0);
CENTER_FIELD(CenterScene, shelfSlot, 0x25D4);
CENTER_FIELD(CenterScene, savingKind, 0x25D8);
CENTER_FIELD(CenterScene, storeListDirty, 0x25DC);
CENTER_FIELD(CenterScene, sortArrowFlip, 0x25DD);
CENTER_FIELD(CenterScene, shelfActive, 0x25DE);
CENTER_FIELD(CenterScene, noticeOnEntry, 0x25DF);
CENTER_FIELD(CenterScene, noticePage, 0x25E0);
CENTER_FIELD(CenterScene, connection, 0x25E4);
CENTER_FIELD(CenterScene, wiiChoice, 0x25E8);
CENTER_FIELD(CenterScene, wfcChoice, 0x25EC);
CENTER_FIELD(CenterScene, storeChoice, 0x25F0);
CENTER_FIELD(CenterScene, inWarehouse, 0x25F4);
CENTER_FIELD(CenterScene, inStore, 0x25F5);
CENTER_FIELD(CenterScene, signalOfWifi, 0x25F6);
CENTER_FIELD(CenterScene, caseTurned, 0x25F7);
CENTER_FIELD(CenterScene, thumbnailDelay, 0x25F8);
CENTER_FIELD(CenterScene, deliveryRoute, 0x25FC);
CENTER_FIELD(CenterScene, afterDelivery, 0x2600);
CENTER_FIELD(CenterScene, streetScroll, 0x2608);
CENTER_FIELD(CenterScene, carrierX, 0x260C);
CENTER_FIELD(CenterScene, carrierAcceleration, 0x2610);
CENTER_FIELD(CenterScene, deliveryTotal, 0x2614);
CENTER_FIELD(CenterScene, deliveryDone, 0x2618);
CENTER_FIELD(CenterScene, deliveryTimed, 0x261C);
CENTER_FIELD(CenterScene, deliveryReturns, 0x261D);
CENTER_FIELD(CenterScene, deliveryLoaded, 0x261E);
CENTER_FIELD(CenterScene, deliveryArrived, 0x261F);
CENTER_FIELD(CenterScene, deliveryShown, 0x2620);
CENTER_FIELD(CenterScene, deliveryFailed, 0x2621);
CENTER_FIELD(CenterScene, topSpriteShown, 0x2622);
CENTER_FIELD(CenterScene, root, 0x262C);
CENTER_FIELD(CenterScene, topList, 0x2704);
CENTER_FIELD(CenterScene, topSprites, 0x27DC);
CENTER_FIELD(CenterScene, noticeList, 0x31EC);
CENTER_FIELD(CenterScene, noticeSprites, 0x32C4);
CENTER_FIELD(CenterScene, shelfInfoList, 0x3714);
CENTER_FIELD(CenterScene, shelfInfoSprites, 0x37EC);
CENTER_FIELD(CenterScene, untilDigits, 0x3ACC);
CENTER_FIELD(CenterScene, shippedDigits, 0x408C);
CENTER_FIELD(CenterScene, titleList, 0x44DC);
CENTER_FIELD(CenterScene, titleSprites, 0x45B4);
CENTER_FIELD(CenterScene, footerList, 0x4A04);
CENTER_FIELD(CenterScene, footerButtons, 0x4ADC);
CENTER_FIELD(CenterScene, boardList, 0x6BEC);
CENTER_FIELD(CenterScene, paperList, 0x6CC4);
CENTER_FIELD(CenterScene, crateList, 0x6D9C);
CENTER_FIELD(CenterScene, cards, 0x6E74);
CENTER_FIELD(CenterScene, friendChoiceList, 0x93D4);
CENTER_FIELD(CenterScene, friendChoices, 0x94AC);
CENTER_FIELD(CenterScene, friendList, 0x9A6C);
CENTER_FIELD(CenterScene, friendRows, 0x9B44);
CENTER_FIELD(CenterScene, friendMarks, 0xA274);
CENTER_FIELD(CenterScene, friendNumbers, 0xA9A4);
CENTER_FIELD(CenterScene, friendCrateIcons, 0xB804);
CENTER_FIELD(CenterScene, friendPageList, 0xE324);
CENTER_FIELD(CenterScene, friendPageTabs, 0xE3FC);
CENTER_FIELD(CenterScene, friendPageNumbers, 0xF25C);
CENTER_FIELD(CenterScene, choiceList, 0x100BC);
CENTER_FIELD(CenterScene, choiceSprites, 0x10194);
CENTER_FIELD(CenterScene, kindTabList, 0x10474);
CENTER_FIELD(CenterScene, kindTabs, 0x1054C);
CENTER_FIELD(CenterScene, crateItems, 0x1099C);
CENTER_FIELD(CenterScene, crateEmptyMarks, 0x11254);
CENTER_FIELD(CenterScene, storeList, 0x11AF4);
CENTER_FIELD(CenterScene, storeSprites, 0x11BCC);
CENTER_FIELD(CenterScene, storeDigitList, 0x13E4C);
CENTER_FIELD(CenterScene, storeDigits, 0x13F24);
CENTER_FIELD(CenterScene, storeRowList, 0x144E4);
CENTER_FIELD(CenterScene, storeRowContents, 0x145BC);
CENTER_FIELD(CenterScene, storeRows, 0x14694);
CENTER_FIELD(CenterScene, storeItems, 0x15214);
CENTER_FIELD(CenterScene, storeLoadingMarks, 0x15DB4);
CENTER_FIELD(CenterScene, storeRowSprites, 0x16934);
CENTER_FIELD(CenterScene, storeCountList, 0x174B4);
CENTER_FIELD(CenterScene, storeCountDigits, 0x1758C);
CENTER_FIELD(CenterScene, enteredStamp, 0x1810C);
CENTER_FIELD(CenterScene, bioList, 0x1827C);
CENTER_FIELD(CenterScene, bioFace, 0x18354);
CENTER_FIELD(CenterScene, bioText, 0x184C4);
CENTER_FIELD(CenterScene, sortList, 0x18634);
CENTER_FIELD(CenterScene, sortRowList, 0x1870C);
CENTER_FIELD(CenterScene, sortRows, 0x187E4);
CENTER_FIELD(CenterScene, sortLabels, 0x18C34);
CENTER_FIELD(CenterScene, sortArrow, 0x19084);
CENTER_FIELD(CenterScene, shelf, 0x191F4);
CENTER_FIELD(CenterScene, keyboard, 0x22BD8);
CENTER_FIELD(CenterScene, packageCase, 0x22BDC);
CENTER_FIELD(CenterScene, caseSprites, 0x22E98);
CENTER_FIELD(CenterScene, movingBox, 0x26258);
CENTER_FIELD(CenterScene, movingBoxB, 0x263C8);
CENTER_FIELD(CenterScene, carrierList, 0x26538);
CENTER_FIELD(CenterScene, carriers, 0x26610);
CENTER_FIELD(CenterScene, savingWindow, 0x27750);
CENTER_FIELD(CenterScene, savingWindowB, 0x278E0);
CENTER_FIELD(CenterScene, wirelessMarks, 0x27A70);
CENTER_FIELD(CenterScene, selectionMarks, 0x27EC0);
CENTER_FIELD(CenterScene, control28480, 0x28480);
CENTER_FIELD(CenterScene, control28548, 0x28548);
CENTER_FIELD(CenterScene, control28610, 0x28610);
CENTER_FIELD(CenterScene, control286D8, 0x286D8);
CENTER_FIELD(CenterScene, fade, 0x287A0);
CENTER_FIELD(CenterScene, roomScreens, 0x2887C);
CENTER_FIELD(CenterScene, screens, 0x288CC);
CENTER_FIELD(CenterScene, frameMine, 0x28AD4);
CENTER_FIELD(CenterScene, frameOther, 0x28AE8);
CENTER_FIELD(CenterScene, catalogMine0, 0x28AFC);
CENTER_FIELD(CenterScene, catalogOther, 0x28B10);
CENTER_FIELD(CenterScene, catalogMine1, 0x28B24);
CENTER_FIELD(CenterScene, titleScreen, 0x28B38);
CENTER_FIELD(CenterScene, baseWindow1, 0x28B4C);
CENTER_FIELD(CenterScene, baseWindow2, 0x28B60);
CENTER_FIELD(CenterScene, buffer28B74, 0x28B74);
CENTER_FIELD(CenterScene, text28B88, 0x28B88);
CENTER_FIELD(CenterScene, text28BD8, 0x28BD8);
CENTER_FIELD(CenterScene, text28C28, 0x28C28);
CENTER_FIELD(CenterScene, text28C78, 0x28C78);
CENTER_FIELD(CenterScene, textBuffer, 0x28CC8);
CENTER_FIELD(CenterScene, topLayout, 0x28D14);
CENTER_FIELD(CenterScene, layout, 0x28D18);
CENTER_FIELD(CenterScene, topScreenSets, 0x28D1C);
CENTER_FIELD(CenterScene, boardScreenSets, 0x28D20);
CENTER_FIELD(CenterScene, uploadLayer, 0x28D24);
CENTER_FIELD(CenterScene, dimmed, 0x28D2C);
CENTER_FIELD(CenterScene, brightness, 0x28D30);
CENTER_FIELD(CenterScene, unknown28D34, 0x28D34);
CENTER_FIELD(CenterScene, onBoardOut, 0x28D38);
CENTER_FIELD(CenterScene, onBoardOutArgument, 0x28D40);
CENTER_FIELD(CenterScene, onPageShown, 0x28D44);
CENTER_FIELD(CenterScene, boardPaper, 0x28D4C);
CENTER_FIELD(CenterScene, heading, 0x28D50);
CENTER_FIELD(CenterScene, footerCallbacks, 0x28D54);
CENTER_FIELD(CenterScene, hint, 0x28E0C);
CENTER_FIELD(CenterScene, caseLoading, 0x28E10);
CENTER_FIELD(CenterScene, casePending, 0x28E11);
CENTER_FIELD(CenterScene, caseCancelled, 0x28E12);
CENTER_FIELD(CenterScene, loadKind, 0x28E14);
CENTER_FIELD(CenterScene, loadSlot, 0x28E18);
CENTER_FIELD(CenterScene, loadSource, 0x28E1C);
CENTER_FIELD(CenterScene, queuedKind, 0x28E20);
CENTER_FIELD(CenterScene, queuedSlot, 0x28E24);
CENTER_FIELD(CenterScene, queuedSource, 0x28E28);
CENTER_FIELD(CenterScene, caseWait, 0x28E2C);
CENTER_FIELD(CenterScene, caseKind, 0x28E30);
CENTER_FIELD(CenterScene, caseSlot, 0x28E34);
CENTER_FIELD(CenterScene, caseHasBody, 0x28E38);
CENTER_FIELD(CenterScene, caseSource, 0x28E3C);
CENTER_FIELD(CenterScene, untilMonth, 0x28E40);
CENTER_FIELD(CenterScene, untilDay, 0x28E41);
CENTER_FIELD(CenterScene, noteChanged, 0x28E42);
CENTER_FIELD(CenterScene, shippedCount, 0x28E44);
CENTER_FIELD(CenterScene, searchHint, 0x28E48);
CENTER_FIELD(CenterScene, hostLabel, 0x28E4C);
CENTER_FIELD(CenterScene, askText, 0x28E50);
CENTER_FIELD(CenterScene, refusedText, 0x28E54);
CENTER_FIELD(CenterScene, refusingText, 0x28E58);
CENTER_FIELD(CenterScene, startText, 0x28E5C);
CENTER_FIELD(CenterScene, childAsks, 0x28E60);
CENTER_FIELD(CenterScene, onPartner, 0x28E64);
CENTER_FIELD(CenterScene, onExchanged, 0x28E6C);
CENTER_FIELD(CenterScene, onSearchCancel, 0x28E74);
CENTER_FIELD(CenterScene, link, 0x28E7C);
CENTER_FIELD(CenterScene, unknown28E80, 0x28E80);
CENTER_FIELD(CenterScene, watchesLink, 0x28E81);
CENTER_FIELD(CenterScene, watchesLinkInput, 0x28E82);
CENTER_FIELD(CenterScene, onLinkLost, 0x28E84);
CENTER_FIELD(CenterScene, linkFailed, 0x28E8C);
CENTER_FIELD(CenterScene, linkErrorShown, 0x28E8D);
CENTER_FIELD(CenterScene, wiiCommand, 0x28E90);
CENTER_FIELD(CenterScene, unknown28E94, 0x28E94);
CENTER_FIELD(CenterScene, unknown28E95, 0x28E95);
CENTER_FIELD(CenterScene, unknown28E98, 0x28E98);
CENTER_FIELD(CenterScene, unknown28EA0, 0x28EA0);
CENTER_FIELD(CenterScene, unknown28EA1, 0x28EA1);
CENTER_FIELD(CenterScene, catalogs, 0x28EA4);
CENTER_FIELD(CenterScene, catalogData, 0x39FA4);
CENTER_FIELD(CenterScene, shelfExtraHeader, 0x39FA8);
CENTER_FIELD(CenterScene, ownName, 0x39FAC);
CENTER_FIELD(CenterScene, partnerName, 0x39FB0);
CENTER_FIELD(CenterScene, packSource, 0x4B1A8);
CENTER_FIELD(CenterScene, packSize, 0x4B1AC);
CENTER_FIELD(CenterScene, packOffset, 0x4B1B0);
CENTER_FIELD(CenterScene, packTarget, 0x4B1B4);
CENTER_FIELD(CenterScene, transferSize, 0x4B1B8);
CENTER_FIELD(CenterScene, transferBuffer, 0x39FB4);
CENTER_FIELD(CenterScene, checksumWork, 0x4BA80);
CENTER_FIELD(CenterScene, packThreadStarted, 0x4BA7C);
CENTER_FIELD(CenterScene, soundA, 0x4BB80);
CENTER_FIELD(CenterScene, soundB, 0x4BB88);
CENTER_FIELD(CenterScene, soundDelay, 0x4BB90);
CENTER_FIELD(CenterScene, delayedSound, 0x4BB94);
CENTER_FIELD(CenterScene, delayedSoundNeedsWindow, 0x4BB98);
CENTER_FIELD(CenterScene, task, 0x4BB9C);
CENTER_CHECK(sizeof(CenterScene) == 0x4BBC0);

/* ---- Work data -----------------------------------------------------------
 * gCenterWork points to a heap block with everything the Wi-Fi part of the
 * Center downloads: the friends, the Storage Crates and the NinSoft Store. */
/* A field of a record of the online storage service (operation C of the
 * transfer worker, wwdiy/transfer_worker.h). The 16-byte layout and the type
 * numbers are those of GameSpy SAKE's SAKEField, so the service is probably
 * SAKE behind DWC. The Center uses two tables: "box_us_eu" (the Storage
 * Crates, one record per crate slot) and "contest_us" (the design
 * challenge). */
enum CenterFieldType {
    CENTER_FIELD_BYTE = 0,
    CENTER_FIELD_INT = 2,
    CENTER_FIELD_BOOLEAN = 6,
    CENTER_FIELD_DATE = 7,
    CENTER_FIELD_BINARY = 8
};
typedef struct CenterField {
    const char *name;
    int type;                      /* 0x04 enum CenterFieldType */
    union {                        /* 0x08 */
        int number;
        signed char byte;
        unsigned char *data;
    };
    int size;                      /* 0x0C of CENTER_FIELD_BINARY data */
} CenterField;
CENTER_CHECK(sizeof(CenterField) == 0x10);

/* The search passed with CenterWork.search: records of some owners. The
 * field names follow SAKE's search input and are probable. */
typedef struct CenterSearch {
    const char *filter;            /* 0x00 "" */
    const char *sort;              /* 0x04 "ownerid" */
    int unknown8;                  /* 0x08 0 */
    int unknownC;                  /* 0x0C 1 */
    int unknown10;
    int unknown14;
    int *ownerIds;                 /* 0x18 */
    int ownerCount;                /* 0x1C */
    int unknown20;
} CenterSearch;
CENTER_CHECK(sizeof(CenterSearch) == 0x24);

/* A Storage Crate holds CENTER_CRATE_SLOTS products of each kind (enum
 * SaveKind); each slot is one record of "box_us_eu". */
#define CENTER_CRATE_KINDS 3
#define CENTER_CRATE_SLOTS 2
#define CENTER_CRATE_RECORDS (CENTER_CRATE_KINDS * CENTER_CRATE_SLOTS)
typedef struct CenterCrateSlot {
    unsigned char exists;          /* 0x00 the service has a record for the slot */
    unsigned char pad1[3];
    int recordId;                  /* 0x04 field "recordid" */
    /* 0x08 "m_enable": a product is in the slot; cleared when its header is
     * not valid. */
    int filled;
    int createTime;                /* 0x0C "m_file_id.create_time", seconds since 1970 */
    int fileId;                    /* 0x10 "m_file_id", the product's file */
    int fileSize;                  /* 0x14 "m_file_id.size" */
    int downloads;                 /* 0x18 "m_file_id.downloads": how often it was received */
} CenterCrateSlot;
CENTER_CHECK(sizeof(CenterCrateSlot) == 0x1C);

/* A file of the download server (NitroDWC's DWCNdFileInfo). The store's
 * file names: "WH000_000_0000-00-00" the list of Weekly Games,
 * "FH000_000_0000-00-00" of the Big Name Games and
 * "TH000_000_0000-00-00_0000-00-00" of the challenge winners of one theme
 * (number, number, date, second date); "WB", "FB" and "TB" with numbers are
 * the games; "CT000.txt" is a challenge's text. The three attributes are the
 * search keys (Transfer_SetNdAttributes). */
typedef struct CenterNdFile {
    char name[0x22];
    unsigned char explanation[0x88 - 0x22];
    char attributes[3][11];        /* 0x88 */
    unsigned char padA9[3];
    int size;                      /* 0xAC */
} CenterNdFile;
CENTER_FIELD(CenterNdFile, attributes, 0x88);
CENTER_CHECK(sizeof(CenterNdFile) == 0xB0);
/* Offsets in CenterNdFile.name. */
#define CENTER_FILE_NUMBER 2       /* "WH|000" */
#define CENTER_FILE_DATE 10        /* "TH000_000_|0000-00-00" */
#define CENTER_FILE_END_DATE 21    /* "TH000_000_0000-00-00_|0000-00-00" */

/* The store's three shelves (CenterStore.tab). */
enum CenterStoreTab {
    CENTER_TAB_WEEKLY = 0,       /* Weekly Games */
    CENTER_TAB_BIG_NAMES = 1,    /* Big Name Games: made by famous people, with a bio */
    CENTER_TAB_THEMES = 2,       /* winners of the design challenges, by theme */
    CENTER_TAB_NONE = 3        /* written before SelectStoreTab to force a change */
};
#define CENTER_STORE_TABS 3
#define CENTER_WEEKLY_GAMES 100
#define CENTER_BIG_NAME_GAMES 30
#define CENTER_THEMES 2            /* themes whose winners are in the store */
#define CENTER_THEME_GAMES 48
#define CENTER_THEME_TEXT 221      /* bytes of a theme's or the challenge's text */
/* Order of the games (CenterStore.sort, message 0x070085 "Game Sorting");
 * the themes always use CENTER_SORT_LISTED. */
enum CenterStoreSort {
    CENTER_SORT_REVERSED = 0,      /* the list backwards: probably newest first */
    CENTER_SORT_LISTED = 1,
    CENTER_SORT_NAME = 2           /* by the key column of the downloaded list */
};
/* State of a game on a shelf (weeklyStates, bigNameStates, themeStates). */
enum CenterGameState {
    CENTER_GAME_LOADING = 0,       /* shown as "????????????" */
    CENTER_GAME_READY = 1,
    CENTER_GAME_OUT_OF_STOCK = 2   /* "Out of Stock": not valid, or not on sale now */
};

/* The downloaded list of a shelf is an array per column, n games each. The
 * columns' offsets per game (GetWeeklySortKey and its neighbours):
 *   weekly     0x000 header, 0x100 sort key, 0x110 file size,
 *              0x114 file number, 0x115 date
 *   big names  0x000 header, 0x100 name tiles, 0x380 sort key,
 *              0x390 file size, 0x394 file number, 0x395 date,
 *              0x398 last day on sale
 *   themes     0x000 header, 0x100 file size, 0x104 file number */
#define CENTER_WEEKLY_BYTES 0x118
#define CENTER_BIG_NAME_BYTES 0x39B
#define CENTER_THEME_BYTES 0x105

#define CENTER_LIST_FILES 8

/* The NinSoft Store, at CenterWork + 0xF64. */
typedef struct CenterStore {
    int tab;                       /* 0x0000 enum CenterStoreTab */
    int row;                       /* 0x0004 the first row shown */
    /* 0x0008 a scroll goes from fromRow to toRow; they are equal at rest. */
    int fromRow;
    int toRow;
    int unknown10;
    int scrollOffset;              /* 0x0014 pixels below `row`, 0-39 */
    int scrollFrame;               /* 0x0018 */
    int repeatTimer;               /* 0x001C frames to the next repeat of a held scroll button */
    int cell;                      /* 0x0020 the selected cell on the screen, -1 none */
    int item;                      /* 0x0024 the selected game's index in the list, -1 none */
    int sort;                      /* 0x0028 enum CenterStoreSort */
    int sortChoice;                /* 0x002C the row chosen in the sorting window */
    int theme;                     /* 0x0030 the theme shown, 0 or 1 */
    int rowCount;                  /* 0x0034 scroll positions of the list */
    int itemCount;                 /* 0x0038 games on the shelf */
    unsigned char order[100];      /* 0x003C the games in the order shown */
    int thumbHeight;               /* 0x00A0 of the scroll bar, in pixels */
    int thumbSegments;             /* 0x00A4 its whole 8-pixel pieces */
    int thumbY[9];                 /* 0x00A8 the y of its pieces at the top of the bar */
    int thumbRange;                /* 0x00CC pixels it can move */
    /* 0x00D0 the thumb's drag: where the touch began (dragX is 0 when there
     * is no drag) and the thumb's y then. */
    int dragX;
    int dragY;
    int dragStart;
    unsigned char dragStill;       /* 0x00DC the last frame did not move it */
    unsigned char closed;          /* 0x00DD the server says "closed" */
    unsigned char weeklyEnded;     /* 0x00DE "w_end": no more Weekly Games will be added */
    unsigned char padDF[1];
    /* 0x00E0 the newest list files ("head"), sorted into weeklyFile,
     * bigNameFile and themeFiles by SortListFiles */
    int listFileCount;
    CenterNdFile listFiles[CENTER_LIST_FILES];
    int weeklyCount;               /* 0x0664 at most CENTER_WEEKLY_GAMES */
    unsigned char weeklyLoaded;    /* 0x0668 the list is downloaded and checked */
    unsigned char pad669[3];
    CenterNdFile weeklyFile;       /* 0x066C */
    int bigNameCount;              /* 0x071C at most CENTER_BIG_NAME_GAMES */
    unsigned char bigNameLoaded;   /* 0x0720 */
    unsigned char pad721[3];
    CenterNdFile bigNameFile;      /* 0x0724 */
    unsigned int themeCount;       /* 0x07D4 at most CENTER_THEMES */
    CenterNdFile themeTextFiles[CENTER_THEMES]; /* 0x07D8 "CT000.txt" of the same themes */
    char themeTexts[CENTER_THEMES][CENTER_THEME_TEXT]; /* 0x0938 */
    unsigned char padAF2[2];
    int themeItemCounts[CENTER_THEMES];      /* 0x0AF4 at most CENTER_THEME_GAMES */
    unsigned char themeLoaded[CENTER_THEMES]; /* 0x0AFC */
    unsigned char padAFE[2];
    CenterNdFile themeFiles[CENTER_THEMES];  /* 0x0B00 */
    int contestCount;              /* 0x0C60 0: no design challenge is open */
    CenterNdFile contestFile;      /* 0x0C64 */
    /* 0x0D14 the challenge's text: line 0 "start date,end date" of the
     * entries, line 1 two more dates, then the theme. */
    char contestText[CENTER_THEME_TEXT];
    unsigned char padDF1[3];
    CenterCrateSlot contestEntry;  /* 0x0DF4 the player's game sent to "contest_us"; exists: sent */
    /* 0x0E10 the record in "contest_us" that marks the last theme entered;
     * markTheme is its number. */
    unsigned char markExists;
    unsigned char padE11[3];
    int markRecordId;              /* 0x0E14 */
    unsigned int markTheme;        /* 0x0E18 */
    unsigned char padE1C[0xE2C - 0xE1C];
    /* 0x0E2C the download of a shelf's list (StepStoreDownload). */
    unsigned char loading;
    unsigned char received;        /* 0x0E2D */
    unsigned char unpacking;       /* 0x0E2E */
    unsigned char loadFailed;      /* 0x0E2F the whole shelf is then out of stock */
    int loadTab;                   /* 0x0E30 enum CenterStoreTab */
    int loadTheme;                 /* 0x0E34 */
    int loadSize;                  /* 0x0E38 */
    int loadItem;                  /* 0x0E3C the next game to check, two a frame */
    int loadDelay;                 /* 0x0E40 20 after a download; no new one starts while it is set */
    CenterNdFile gameFile;         /* 0x0E44 the game being received (RequestStoreGame) */
    /* 0x0EF4 the lists, see CENTER_WEEKLY_BYTES. */
    unsigned char weeklyData[CENTER_WEEKLY_GAMES * CENTER_WEEKLY_BYTES];
    unsigned char weeklyStates[CENTER_WEEKLY_GAMES]; /* 0x7C54 enum CenterGameState */
    unsigned char weeklyOwned[CENTER_WEEKLY_GAMES];  /* 0x7CB8 the player's shelves have it */
    unsigned char bigNameData[CENTER_BIG_NAME_GAMES * CENTER_BIG_NAME_BYTES]; /* 0x7D1C */
    unsigned char padE946[2];
    unsigned char bigNameStates[CENTER_BIG_NAME_GAMES]; /* 0xE948 */
    unsigned char bigNameOwned[CENTER_BIG_NAME_GAMES];  /* 0xE966 */
    unsigned char themeData[CENTER_THEMES][CENTER_THEME_GAMES * CENTER_THEME_BYTES]; /* 0xE984 */
    unsigned char themeStates[CENTER_THEMES][CENTER_THEME_GAMES]; /* 0x14B64 */
    unsigned char themeOwned[CENTER_THEMES][CENTER_THEME_GAMES];  /* 0x14BC4 */
} CenterStore;
CENTER_FIELD(CenterStore, order, 0x3C);
CENTER_FIELD(CenterStore, thumbRange, 0xCC);
CENTER_FIELD(CenterStore, closed, 0xDD);
CENTER_FIELD(CenterStore, listFiles, 0xE4);
CENTER_FIELD(CenterStore, weeklyCount, 0x664);
CENTER_FIELD(CenterStore, themeTextFiles, 0x7D8);
CENTER_FIELD(CenterStore, bigNameCount, 0x71C);
CENTER_FIELD(CenterStore, themeCount, 0x7D4);
CENTER_FIELD(CenterStore, themeTexts, 0x938);
CENTER_FIELD(CenterStore, themeItemCounts, 0xAF4);
CENTER_FIELD(CenterStore, themeFiles, 0xB00);
CENTER_FIELD(CenterStore, contestCount, 0xC60);
CENTER_FIELD(CenterStore, contestText, 0xD14);
CENTER_FIELD(CenterStore, contestEntry, 0xDF4);
CENTER_FIELD(CenterStore, markTheme, 0xE18);
CENTER_FIELD(CenterStore, loading, 0xE2C);
CENTER_FIELD(CenterStore, gameFile, 0xE44);
CENTER_FIELD(CenterStore, weeklyData, 0xEF4);
CENTER_FIELD(CenterStore, weeklyStates, 0x7C54);
CENTER_FIELD(CenterStore, bigNameData, 0x7D1C);
CENTER_FIELD(CenterStore, bigNameStates, 0xE948);
CENTER_FIELD(CenterStore, themeData, 0xE984);
CENTER_FIELD(CenterStore, themeStates, 0x14B64);
CENTER_FIELD(CenterStore, themeOwned, 0x14BC4);

/* The friends' Storage Crates, at CenterWork + 0xF64 as well: the Warehouse
 * and the store are never open together. */
#define CENTER_FRIENDS 50
#define CENTER_FRIEND_PAGE 5       /* friends on a page of the list */
typedef struct CenterFriendCrates {
    int ownerIds[CENTER_FRIENDS];  /* 0x0000 the friends with a profile, gathered */
    int friends[CENTER_FRIENDS];   /* 0x00C8 the friend each ownerIds entry belongs to */
    unsigned int count;            /* 0x0190 entries of the two */
    CenterCrateSlot slots[CENTER_FRIENDS][CENTER_CRATE_KINDS][CENTER_CRATE_SLOTS]; /* 0x0194 by friend */
    /* 0x2264 the products' headers */
    unsigned char headers[CENTER_FRIENDS][CENTER_CRATE_KINDS][CENTER_CRATE_SLOTS][SAVE_HEADER_SIZE];
    int requestPage;               /* 0x14E64 friends asked so far / 5 */
} CenterFriendCrates;
CENTER_FIELD(CenterFriendCrates, count, 0x190);
CENTER_FIELD(CenterFriendCrates, headers, 0x2264);
CENTER_FIELD(CenterFriendCrates, requestPage, 0x14E64);

#define CENTER_REQUEST_FIELDS 8
typedef struct CenterWork {
    /* 0x0000 a transfer failed (a bad file); ShowPendingWifiError shows the
     * error and clears it. */
    unsigned char failed;
    unsigned char ownCrateChecked; /* 0x0001 ownSlots and ownHeaders are loaded */
    unsigned char friendCratesChecked; /* 0x0002 */
    unsigned char pad3[0x1C - 0x3];
    unsigned char userData[0x8C - 0x1C]; /* 0x001C starts with the 64-byte TransferUserData */
    unsigned char friends[CENTER_FRIENDS][12]; /* 0x008C TransferFriend records */
    char friendNames[CENTER_FRIENDS][SAVE_NAME_BYTES]; /* 0x02E4 */
    /* 0x069A-0x0730 one byte per friend (CopyFriendFlags): the
     * entry is used; the friend has registered this player, too; the record
     * can be used. A friend with friendMutual clear cannot be chosen:
     * 0x070042 "You can't yet view this Crate", or 0x070044 when friendValid
     * is set. */
    unsigned char friendFlag1[CENTER_FRIENDS];
    unsigned char friendMutual[CENTER_FRIENDS]; /* 0x06CC */
    unsigned char friendValid[CENTER_FRIENDS];  /* 0x06FE */
    unsigned char pad730[0x754 - 0x730];
    /* 0x0754 the date and time now (RTCDate and RTCTime): year from 2000 */
    int year;
    int month;
    int day;
    int weekday;
    int hour;                      /* 0x0764 */
    int minute;                    /* 0x0768 */
    int second;                    /* 0x076C */
    /* 0x0770 the open friend's crate, copied by OpenFriendCrate */
    CenterCrateSlot friendSlots[CENTER_CRATE_KINDS][CENTER_CRATE_SLOTS];
    CenterCrateSlot ownSlots[CENTER_CRATE_KINDS][CENTER_CRATE_SLOTS]; /* 0x0818 */
    CenterField fields[CENTER_REQUEST_FIELDS]; /* 0x08C0 the fields of a record being written */
    CenterSearch search;           /* 0x0940 */
    /* 0x0964 the headers of the player's own crate */
    unsigned char ownHeaders[CENTER_CRATE_KINDS][CENTER_CRATE_SLOTS][SAVE_HEADER_SIZE];
    union {                        /* 0x0F64 */
        CenterStore store;
        CenterFriendCrates crates;
    };
} CenterWork;
CENTER_FIELD(CenterWork, friends, 0x8C);
CENTER_FIELD(CenterWork, friendNames, 0x2E4);
CENTER_FIELD(CenterWork, friendMutual, 0x6CC);
CENTER_FIELD(CenterWork, year, 0x754);
CENTER_FIELD(CenterWork, friendSlots, 0x770);
CENTER_FIELD(CenterWork, ownSlots, 0x818);
CENTER_FIELD(CenterWork, fields, 0x8C0);
CENTER_FIELD(CenterWork, search, 0x940);
CENTER_FIELD(CenterWork, ownHeaders, 0x964);
CENTER_FIELD(CenterWork, store, 0xF64);
#define CENTER_YEAR_BASE 2000
/* CenterCrateSlot.createTime at 2000-01-01 00:00 Pacific Standard Time (the
 * game shows the dates in that time zone). */
#define CENTER_EPOCH_2000 0x386DB400

/* ---- Globals -------------------------------------------------------------
 * In SceneGlobals (wwdiy/scene_globals.h), so they outlive the scene while a
 * received product is tried. */
#define gCenterWork target_021a2b90         /* CenterWork * */
#define gCenterCrateKind target_021a2b80    /* the crate slot selected: enum SaveKind */
#define gCenterCrateSlot target_021a2bd0    /* 0 or 1 */
#define gCenterCrateOwner target_021a2bd8   /* enum CenterCrateOwner */
#define gCenterFriendRow target_021a2b84    /* the friend chosen: row on the page, -1 none */
#define gCenterFriendPage target_021a2bc8   /* and the page, -1 none */
/* The headers of the open crate, [kind][slot][SAVE_HEADER_SIZE] bytes. */
#define gCenterCrateHeaders target_021a2bb8
#define CENTER_CRATE_HEADERS_SIZE (CENTER_CRATE_RECORDS * SAVE_HEADER_SIZE)
enum CenterCrateOwner {
    CENTER_CRATE_OWN = 0,          /* "These are your Crates." */
    CENTER_CRATE_FRIEND = 1        /* "These are your friends' Crates." */
};

/* The methods of a SceneCharCanvas with their arguments. */
typedef struct CenterCanvasMethods {
    void (*drawGlyph)(void);
    void (*clear)(SceneCharCanvas *canvas, int color);
    void (*clearArea)(SceneCharCanvas *canvas, int color, int x, int y, int width, int height);
} CenterCanvasMethods;
/* An array of the scene taken through a byte pointer: the compiler then adds
 * a constant index on its own, as some functions do; with scene->field[i] it
 * folds the two constants. */
#define CENTER_ARRAY(scene, type, field) ((type *)(unsigned char *)(scene)->field)
#define CENTER_CANVAS_METHODS(canvas) ((const CenterCanvasMethods *)(canvas)->methods)

/* ---- Entries of the step table -------------------------------------------
 * The table (gCenterSteps) has one entry per use in the original source, so
 * a function can be in it several times (_2, _3). The names are the proposed
 * names of the functions; the comment gives the function's address. Only the
 * entries the sources from 0x021EBBA0 to 0x021F78AC use are listed, first the
 * ones taken by index, then the ones the linker gives a symbol of their own. */
enum CenterStep {
    CENTER_STEP_REPEAT_STORE_SCROLL_DOWN = 5, /* 0x021f7248 */
    CENTER_STEP_RESUME_CRATE_OWNER_PAGE = 9, /* 0x021ec248 */
    CENTER_STEP_UPDATE_CRATE_OWNER_PAGE = 18, /* 0x021eb9e0 */
    CENTER_STEP_RELEASE_STORE_SCROLL_TRACK = 41, /* 0x021f7850 */
    CENTER_STEP_RETURN_TO_STORE_SHELF_FROM_PLACEMENT = 47, /* 0x021f6d9c */
    CENTER_STEP_UPDATE_CRATE_PAGE = 74, /* 0x021ed358 */
    CENTER_STEP_PRESS_STORE_MENU_BACK = 91, /* 0x021f13e4 */
    CENTER_STEP_START_CRATE_SHIP = 100, /* 0x021eef98 */
    CENTER_STEP_REFRESH_CRATE_AFTER_DELETE = 109, /* 0x021ee734 */
    CENTER_STEP_RESUME_CRATE_PAGE = 110, /* 0x021ee7d0 */
    CENTER_STEP_PRESS_CRATE_BACK = 122, /* 0x021ed584 */
    CENTER_STEP_OPEN_FRIEND_CRATE = 126, /* 0x021ece70 */
    CENTER_STEP_REPEAT_STORE_TRACK_PAGE = 157, /* 0x021f77a0 */
    CENTER_STEP_RELEASE_STORE_SCROLL_TRACK_2 = 159, /* 0x021f7850 */
    CENTER_STEP_DRAG_STORE_THUMB = 160, /* 0x021f73f4 */
    CENTER_STEP_RELEASE_STORE_THUMB = 161, /* 0x021f7578 */
    CENTER_STEP_RELEASE_STORE_SCROLL_ARROW_B = 163, /* 0x021f72a4 */
    CENTER_STEP_RELEASE_STORE_SCROLL_ARROW_B_2 = 164, /* 0x021f72a4 */
    CENTER_STEP_REPEAT_STORE_SCROLL_UP = 165, /* 0x021f70c4 */
    CENTER_STEP_RELEASE_STORE_SCROLL_ARROW = 166, /* 0x021f7120 */
    CENTER_STEP_RELEASE_STORE_SCROLL_ARROW_2 = 167, /* 0x021f7120 */
    CENTER_STEP_PRESS_BIO_BACK = 173, /* 0x021f6c4c */
    CENTER_STEP_UPDATE_STORE_SHELF = 175, /* 0x021f2b4c */
    CENTER_STEP_RESUME_STORE_SHELF_AFTER_BIO = 177, /* 0x021f6924 */
    CENTER_STEP_PRESS_CHALLENGE_ENTER = 178, /* 0x021f1af8 */
    CENTER_STEP_FINISH_CRATE_RECEIVE = 185, /* 0x021eeaa0 */
    CENTER_STEP_PRESS_CHALLENGE_NOTICE_NEXT = 187, /* 0x021f1d2c */
    CENTER_STEP_RETURN_TO_CHALLENGE_AFTER_ENTRY = 194, /* 0x021f2290 */
    CENTER_STEP_FINISH_CHALLENGE_ENTRY = 202, /* 0x021f2710 */
    CENTER_STEP_FINISH_CHALLENGE_REQUESTS = 205, /* 0x021f26d8 */
    CENTER_STEP_COPY_SHELF_HEADERS = 207, /* 0x021ec084 */
    CENTER_STEP_CLOSE_SHELF_AFTER_ENTRY = 209, /* 0x021f2840 */
    CENTER_STEP_UPDATE_STORE_SHELF_2 = 211, /* 0x021f2b4c */
    CENTER_STEP_PRESS_STORE_SHELF_BACK = 213, /* 0x021f338c */
    CENTER_STEP_PRESS_STORE_RECEIVE = 214, /* 0x021f3398 */
    CENTER_STEP_CLOSE_SHELF_AFTER_ENTRY_ERROR = 215, /* 0x021f2850 */
    CENTER_STEP_REQUEST_CHALLENGE_MARK_WRITE = 218, /* 0x021f25d8 */
    CENTER_STEP_REQUEST_CHALLENGE_ENTRY_WRITE = 219, /* 0x021f2514 */
    CENTER_STEP_UPLOAD_CHALLENGE_GAME = 220, /* 0x021f24b0 */
    CENTER_STEP_CLOSE_SHELF_AFTER_ENTRY_2 = 223, /* 0x021f2840 */
    CENTER_STEP_START_CHALLENGE_ENTRY = 227, /* 0x021f22c0 */
    CENTER_STEP_PRESS_ENTER_GAME = 228, /* 0x021f2144 */
    CENTER_STEP_SHOW_WFC_MENU_AFTER_CHALLENGE_SHELF = 230, /* 0x021f2260 */
    CENTER_STEP_RETURN_TO_CHALLENGE_FROM_SHELF = 231, /* 0x021f2230 */
    CENTER_STEP_SHOW_PREVIOUS_CHALLENGE_NOTICE = 234, /* 0x021f1f78 */
    CENTER_STEP_SHOW_NEXT_CHALLENGE_NOTICE = 236, /* 0x021f1edc */
    CENTER_STEP_PRESS_CHALLENGE_NOTICE_BACK = 238, /* 0x021f1e04 */
    CENTER_STEP_PRESS_CHALLENGE_BACK = 246, /* 0x021f1aac */
    CENTER_STEP_UPDATE_CHALLENGE_PAGE = 247, /* 0x021f19d4 */
    CENTER_STEP_UPDATE_STORE_MENU = 250, /* 0x021f1370 */
    CENTER_STEP_SHOW_CHALLENGE_PAGE_3 = 251, /* 0x021f17ec */
    CENTER_STEP_SHOW_STORE_SHELF_3 = 252, /* 0x021f2860 */
    CENTER_STEP_LEAVE_STORE = 255, /* 0x021f1768 */
    CENTER_STEP_PRESS_STORE_MENU_OK = 258, /* 0x021f14ec */
    CENTER_STEP_CLOSE_SHELF_AFTER_CRATE_SHIP = 265, /* 0x021ef5bc */
    CENTER_STEP_REQUEST_CRATE_ITEM_TIME = 269, /* 0x021ef388 */
    CENTER_STEP_UPDATE_CRATE_PAGE_2 = 271, /* 0x021ed358 */
    CENTER_STEP_SHOW_WFC_MENU_AFTER_CRATE_SHELF = 280, /* 0x021eef80 */
    CENTER_STEP_RETURN_TO_CRATE_FROM_SHELF = 281, /* 0x021eef4c */
    CENTER_STEP_PRESS_SKIP_CRATE_TRY = 286, /* 0x021eec1c */
    CENTER_STEP_PRESS_TRY_CRATE_ITEM = 287, /* 0x021eebc0 */
    CENTER_STEP_UPDATE_CRATE_PAGE_3 = 294, /* 0x021ed358 */
    CENTER_STEP_FINISH_CRATE_DELETE = 300, /* 0x021ee638 */
    CENTER_STEP_START_BIO_DOWNLOAD = 305, /* 0x021f3474 */
    CENTER_STEP_SHOW_CRATE_FRIEND_PAGE = 307, /* 0x021ec8f8 */
    CENTER_STEP_SHOW_CRATE_OWNER_PAGE_2 = 308, /* 0x021eb764 */
    CENTER_STEP_PRESS_CRATE_SHIP_OR_RECEIVE = 312, /* 0x021ed5c0 */
    CENTER_STEP_PRESS_CRATE_DELETE = 314, /* 0x021ed704 */
    CENTER_STEP_START_CRATE_DELETE = 315, /* 0x021ee460 */
    CENTER_STEP_START_CRATE_RECEIVE = 317, /* 0x021ee820 */
    CENTER_STEP_FINISH_CRATE_DOOR_ANIMATION = 320, /* 0x021ed248 */
    CENTER_STEP_PRESS_CRATE_FRIEND = 327, /* 0x021eccdc */
    CENTER_STEP_PRESS_CRATE_FRIEND_BACK = 330, /* 0x021ecc58 */
    CENTER_STEP_UPDATE_CRATE_FRIEND_PAGE = 331, /* 0x021ecc04 */
    CENTER_STEP_UPDATE_CRATE_OWNER_PAGE_2 = 334, /* 0x021eb9e0 */
    CENTER_STEP_COPY_SHELF_HEADERS_2 = 343, /* 0x021ec084 */
    CENTER_STEP_REQUEST_FRIEND_CRATE_PAGE = 344, /* 0x021ebf54 */
    CENTER_STEP_FINISH_CRATE_CHECK = 347, /* 0x021ec0f0 */
    CENTER_STEP_RESUME_STORE_SHELF = 376, /* 0x021f2d50 */
    CENTER_STEP_UPDATE_STORE_SHELF_3 = 392, /* 0x021f2b4c */
    CENTER_STEP_START_STORE_RECEIVE = 401, /* 0x021f606c */
    CENTER_STEP_OPEN_BIO_PAGE = 432, /* 0x021f688c */
    CENTER_STEP_CLOSE_STORE_SORT = 433, /* 0x021f52d8 */
    CENTER_STEP_ENABLE_STORE_SHELF_BUTTONS = 435, /* 0x021f3790 */
    CENTER_STEP_SHOW_THEME_DETAILS = 438, /* 0x021f3bc8 */
    CENTER_STEP_HIDE_THEME_DETAILS = 440, /* 0x021f3c80 */
    CENTER_STEP_ENABLE_STORE_SHELF_BUTTONS_2 = 443, /* 0x021f3790 */
    CENTER_STEP_LEAVE_STORE_SHELF = 445, /* 0x021f5f18 */
    CENTER_STEP_WAIT_FOR_STORE_SHELF_EXIT = 447, /* 0x021f5ec0 */
    CENTER_STEP_FINISH_STORE_RECEIVE = 476, /* 0x021f654c */
    CENTER_STEP_UNPACK_STORE_GAME = 488, /* 0x021f6414 */
    CENTER_STEP_CHECK_STORE_GAME = 512, /* 0x021f64cc */
    CENTER_STEP_RESUME_STORE_SHELF_AFTER_RECEIVE = 552, /* 0x021f6728 */
    CENTER_STEP_PRESS_TRY_STORE_GAME = 568, /* 0x021f6660 */
    CENTER_STEP_PRESS_SKIP_STORE_TRY = 593, /* 0x021f66bc */
    CENTER_STEP_UPDATE_STORE_MENU_2 = 598, /* 0x021f1370 */
    CENTER_STEP_PRESS_CRATE_SHIP_OR_RECEIVE_2 = 601, /* 0x021ed5c0 */
    CENTER_STEP_RETURN_TO_CRATE_FROM_PLACEMENT = 606, /* 0x021ef838 */
    CENTER_STEP_CLOSE_SHELF_AFTER_CRATE_ERROR = 611, /* 0x021ef5cc */
    CENTER_STEP_FINISH_CRATE_SHIP_REQUESTS = 614, /* 0x021ef41c */
    CENTER_STEP_PRESS_CRATE_FRIEND_TAB = 615, /* 0x021ecc98 */
    CENTER_STEP_REQUEST_CRATE_RECORD_WRITE = 618, /* 0x021ef1e0 */
    CENTER_STEP_UPLOAD_CRATE_ITEM = 620, /* 0x021ef158 */
    CENTER_STEP_PACK_CRATE_ITEM = 623, /* 0x021ef0e0 */
    CENTER_STEP_FINISH_CRATE_SHIP = 624, /* 0x021ef43c */
    CENTER_STEP_UPDATE_STORE_SHELF_4 = 631, /* 0x021f2b4c */
    CENTER_STEP_PRESS_SHIP_TO_CRATE = 634, /* 0x021eee5c */
    CENTER_STEP_RETURN_TO_CRATE_OWNER_FROM_SHELF = 636, /* 0x021eef8c */
    CENTER_STEP_UNPACK_BIO = 643, /* 0x021f684c */
    CENTER_STEP_UPDATE_CRATE_PAGE_4 = 645, /* 0x021ed358 */
    CENTER_STEP_FINISH_BIO_REQUESTS = 650, /* 0x021f686c */
    CENTER_STEP_RESUME_CRATE_PAGE_B = 654, /* 0x021eec90 */
    CENTER_STEP_FINISH_CRATE_DELETE_REQUESTS = 658, /* 0x021ee618 */
    CENTER_STEP_CHECK_CRATE_ITEM = 659, /* 0x021ee9ec */
    CENTER_STEP_UNPACK_CRATE_ITEM = 660, /* 0x021ee960 */
    /* The ones LoadCenterScreen (0x021E1134) stores. */
    CENTER_STEP_GO_FORWARD_IN_NOTICE = 90, /* 0x021e4224 */
    CENTER_STEP_FINISH_PAGE_SLIDE = 253, /* 0x021fbb44 */
    CENTER_STEP_PRESS_FOOTER_BUTTON = 257, /* 0x02201898 */
    CENTER_STEP_UPDATE_CASE_PREVIEW = 581, /* 0x022022e4 */
    CENTER_STEP_DO_NOTHING = 582, /* 0x021fc8e8 */
    CENTER_STEP_SELECT_HOST = 583, /* 0x021fdadc */
    CENTER_STEP_SCROLL_BOARD_SCREENS = 585, /* 0x021fbbb4 */
    CENTER_STEP_FINISH_PAGE_SLIDE_2 = 586, /* 0x021fbb44 */
    CENTER_STEP_SCROLL_BOARD_SCREENS_2 = 587, /* 0x021fbbb4 */
    CENTER_STEP_LEAVE_CENTER = 588, /* 0x021e3e84 */
    CENTER_STEP_PRESS_CHALLENGE_NOTICE_BACK_2 = 589, /* 0x021f1e04 */
    CENTER_STEP_GO_BACK_IN_NOTICE = 590, /* 0x021e414c */
    CENTER_STEP_PRESS_CHALLENGE_NOTICE_NEXT_2 = 591, /* 0x021f1d2c */
    CENTER_STEP_SCROLL_TOP_NOTICE = 594 /* 0x021fbc68 */
};
#define gCenterStepShowFriendEntryPage target_022050c8 /* entry 37: 0x021f8690 */
#define gCenterStepShowBioPage target_02205128 /* entry 49: 0x021f69a4 */
#define gCenterStepShowWfcMenu target_02205160 /* entry 56: 0x021ea2b8 */
#define gCenterStepLeaveCrateOffline target_022051b0 /* entry 66: 0x021ee20c */
#define gCenterStepReturnToCrateChoice target_02205200 /* entry 76: 0x021ee2c4 */
#define gCenterStepLeaveStoreMenuOffline target_02205220 /* entry 80: 0x021f142c */
#define gCenterStepResetStoreMenuChoice target_02205238 /* entry 83: 0x021f15b0 */
#define gCenterStepShowWfcMenuAfterStore target_02205258 /* entry 87: 0x021f17b0 */
#define gCenterStepLeaveCrateOffline_2 target_022052c8 /* entry 101: 0x021ee20c */
#define gCenterStepReturnToCrateChoice_2 target_02205340 /* entry 116: 0x021ee2c4 */
#define gCenterStepLeaveCrateFriendsOffline target_02205380 /* entry 124: 0x021ecc78 */
#define gCenterStepShowWirelessRegistration target_02205440 /* entry 148: 0x021f9440 */
#define gCenterStepShowFriendEntryPage_2 target_02205448 /* entry 149: 0x021f8690 */
#define gCenterStepShowWfcMenu_2 target_02205460 /* entry 152: 0x021ea2b8 */
#define gCenterStepShowStoreShelf target_022054e8 /* entry 169: 0x021f2860 */
#define gCenterStepShowStoreShelf_2 target_022054f8 /* entry 171: 0x021f2860 */
#define gCenterStepReturnToStoreShelfFromBio target_02205500 /* entry 172: 0x021f6c98 */
#define gCenterStepEnterBioPage target_02205520 /* entry 176: 0x021f6970 */
#define gCenterStepShowWfcMenuAfterChallenge target_02205548 /* entry 181: 0x021f1bc0 */
#define gCenterStepReturnToChallengeFromNotice target_02205598 /* entry 191: 0x021f2004 */
#define gCenterStepShowWfcMenu_3 target_022055d0 /* entry 198: 0x021ea2b8 */
#define gCenterStepLeaveShelfOffline target_02205660 /* entry 216: 0x021fa3e0 */
#define gCenterStepPackChallengeGame target_02205690 /* entry 222: 0x021f2424 */
#define gCenterStepShowChallengePage target_022056a0 /* entry 224: 0x021f17ec */
#define gCenterStepShowChallengePage_2 target_022056b0 /* entry 226: 0x021f17ec */
#define gCenterStepShowChallengeShelf target_022056e0 /* entry 232: 0x021f2088 */
#define gCenterStepOpenChallengeShelf target_022056f8 /* entry 235: 0x021f2058 */
#define gCenterStepShowStoreMenu target_02205718 /* entry 239: 0x021f0da8 */
#define gCenterStepShowStoreMenu_2 target_02205720 /* entry 240: 0x021f0da8 */
#define gCenterStepOpenChallengeNotice target_02205730 /* entry 242: 0x021f1c24 */
#define gCenterStepReturnToStoreMenuFromChallenge target_02205738 /* entry 243: 0x021f1b8c */
#define gCenterStepLeaveChallengeOffline target_02205740 /* entry 244: 0x021f1b44 */
#define gCenterStepShowWfcMenu_4 target_02205760 /* entry 248: 0x021ea2b8 */
#define gCenterStepOpenStoreChoice target_02205790 /* entry 254: 0x021f1684 */
#define gCenterStepResumeStoreMenu target_022057a0 /* entry 256: 0x021f1718 */
#define gCenterStepOpenCrateShipShelf target_022057d0 /* entry 262: 0x021ee3dc */
#define gCenterStepShowCratePage target_02205840 /* entry 276: 0x021ecfc0 */
#define gCenterStepShowCratePlacement target_02205870 /* entry 282: 0x021ef77c */
#define gCenterStepRequestCrateDownload target_022058c8 /* entry 293: 0x021ee8b0 */
#define gCenterStepRequestCrateDelete target_02205908 /* entry 301: 0x021ee530 */
#define gCenterStepShowCrateShipShelf target_02205910 /* entry 302: 0x021eed24 */
#define gCenterStepShowCrateOwnerPage target_02205918 /* entry 303: 0x021eb764 */
#define gCenterStepReturnToCrateOwnerPage target_02205920 /* entry 304: 0x021ee398 */
#define gCenterStepShowWfcMenuAfterCrate target_02205930 /* entry 306: 0x021ee34c */
#define gCenterStepShowWfcMenuAfterCrate_2 target_02205950 /* entry 310: 0x021ee34c */
#define gCenterStepLeaveCrateOffline_3 target_02205990 /* entry 318: 0x021ee20c */
#define gCenterStepOpenCratePage target_022059b0 /* entry 322: 0x021ec298 */
#define gCenterStepShowCrateOwnerPage_3 target_022059d0 /* entry 326: 0x021eb764 */
#define gCenterStepShowCrateFriendPage_2 target_02205a30 /* entry 338: 0x021ec8f8 */
#define gCenterStepOpenCratePage_2 target_02205a38 /* entry 339: 0x021ec298 */
#define gCenterStepLeaveCrateOwnerOffline target_02205a48 /* entry 341: 0x021eba90 */
#define gCenterStepRefreshCrateFriends target_02205a80 /* entry 348: 0x021ebd90 */
#define gCenterStepLeaveStoreShelfOffline target_02205b28 /* entry 369: 0x021f5f64 */
#define gCenterStepStepBioRequest target_02205ca0 /* entry 416: 0x021f678c */
#define gCenterStepReturnToStoreMenuFromShelf target_02205da0 /* entry 448: 0x021f5fd4 */
#define gCenterStepShowWfcMenuAfterStoreShelf target_02205db0 /* entry 450: 0x021f6008 */
#define gCenterStepShowStoreMenu_3 target_02205db8 /* entry 451: 0x021f0da8 */
#define gCenterStepShowStoreMenu_4 target_02205df0 /* entry 458: 0x021f0da8 */
#define gCenterStepStepStoreGameRequest target_02205e08 /* entry 461: 0x021f6368 */
#define gCenterStepLeaveStoreShelfOffline_2 target_02206028 /* entry 529: 0x021f5f64 */
#define gCenterStepStartCrateDoorAnimation target_02206278 /* entry 603: 0x021ed19c */
#define gCenterStepShowCratePage_2 target_02206280 /* entry 604: 0x021ecfc0 */
#define gCenterStepTryStoreGame target_02206298 /* entry 607: 0x021f6708 */
#define gCenterStepLeaveShelfOffline_2 target_022062c0 /* entry 612: 0x021fa3e0 */
#define gCenterStepRequestCrateSlotRecord target_02206330 /* entry 626: 0x021ef03c */
#define gCenterStepOpenStorePlacement target_02206338 /* entry 627: 0x021f6774 */
#define gCenterStepStartCrateDoorAnimation_2 target_02206340 /* entry 628: 0x021ed19c */
#define gCenterStepShowStorePlacement target_022063a0 /* entry 640: 0x021f6ccc */
#define gCenterStepOpenCratePlacement target_022063d0 /* entry 646: 0x021eecdc */
#define gCenterStepTryCrateItem target_022063e0 /* entry 648: 0x021eec68 */
#define gCenterStepLeaveStoreShelfOffline_3 target_02206408 /* entry 653: 0x021f5f64 */

#endif
