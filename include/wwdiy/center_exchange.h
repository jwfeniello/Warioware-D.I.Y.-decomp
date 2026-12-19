/* The second half of the Distribution Center (ov005, 0x021f7ecc-0x02204600):
 * the friend roster, the shelf page, the deliveries on the top screen, the
 * partner search and the wireless link, the Wi-Fi Connection dialogue, the
 * case and the pack thread. The scene itself is CenterScene in
 * wwdiy/center.h; this header adds the constants and types of that code and
 * names for fields center.h has not named yet.
 *
 * C and C++ compatible. */
#ifndef WWDIY_CENTER_EXCHANGE_H
#define WWDIY_CENTER_EXCHANGE_H
#include "wwdiy/center.h"
#include "wwdiy/transfer_worker.h"

/* ---- Pages, layouts and deliveries ----------------------------------------------------- */
/* A page of the touch screen (CenterScene.page, nextPage) is a member
 * function void (int show, int first, int prepare). It is called with show 0
 * when it is left, with show 1 and prepare 1 when the board starts to slide
 * out (most pages do nothing then) and with show 1 and prepare 0 when it is
 * to place its controls. On leaving, `first` is the next page's. */

/* CenterScene.topLayout (SetTopScreen). */
enum CenterTopLayout {
    CENTER_TOP_LAYOUT_ROSTER = 0,  /* the hall with "'s Friend Code" */
    CENTER_TOP_LAYOUT_HALL = 1,    /* the hall, with the message bar */
    CENTER_TOP_LAYOUT_STREET = 2   /* a delivery: the sky and the street */
};
/* CenterScene.layout (SetBoardScreen): which tilemaps, layer order and
 * headings the touch screen has. */
enum CenterLayout {
    CENTER_LAYOUT_DESK_ONLY = 0,   /* CenterBase */
    CENTER_LAYOUT_BOARD_ONLY = 1,  /* CenterBoard0 */
    /* 2 and 4-7 lay a paper on CenterBoard0, so the board stays in place
     * while the pages change (IsBoardOnPaper) */
    CENTER_LAYOUT_MENU = 2,        /* CenterPaper0 */
    CENTER_LAYOUT_MENU_OPENING = 3, /* the board CenterBoard1 on the desk */
    CENTER_LAYOUT_PAPER0 = 4,      /* 4-7 CenterPaper0-3 with text */
    CENTER_LAYOUT_PAPER1 = 5,
    CENTER_LAYOUT_PAPER2 = 6,
    CENTER_LAYOUT_PAPER3 = 7,
    CENTER_LAYOUT_BOARD1 = 8,      /* 8-10 a board on the desk, with text */
    CENTER_LAYOUT_BOARD2 = 9,
    CENTER_LAYOUT_FRIENDS = 10,    /* CenterBoard5, the friend roster */
    CENTER_LAYOUT_DESK = 11,       /* the desk and text */
    CENTER_LAYOUT_SHELF = 12,      /* the shelf's page tabs: own products or the partner's */
    CENTER_LAYOUT_CRATES = 13,     /* CenterBoxM or CenterBoxO */
    CENTER_LAYOUT_STORE_MENU = 14, /* CenterNtd */
    CENTER_LAYOUT_STORE_T3 = 15,   /* CenterNtdT3 */
    CENTER_LAYOUT_STORE_H0 = 16,   /* 16-18 CenterNtdH0, N0, T0: the store's three lists, probably */
    CENTER_LAYOUT_STORE_N0 = 17,
    CENTER_LAYOUT_STORE_T0 = 18,
    CENTER_LAYOUT_STORE_N2 = 19,   /* CenterNtdN2 */
    CENTER_LAYOUT_NAME = 20,       /* CenterBoard7: typing a new friend's name */
    CENTER_LAYOUT_NAME_AND_CODE = 21, /* CenterBoard3: the same with the friend code above */
    CENTER_LAYOUT_CODE = 22,       /* CenterBoard4: typing a friend code */
    CENTER_LAYOUT_NOTICE0 = 23,    /* CenterAttention0 and 1, the pages of a notice */
    CENTER_LAYOUT_NOTICE1 = 24
};

/* CenterScene.deliveryRoute: the pictures of the top screen while a product is on
 * its way (gCenterDeliveries, 16 bytes each). */
typedef struct CenterDelivery {
    unsigned char incoming;        /* the carrier enters from the right unless deliveryReturns differs */
    unsigned char mirrored;
    unsigned char topScreen;       /* enum CenterTopLayout */
    unsigned char pad3;
    short animation;               /* 0x4 of topSprites[CENTER_TOP_CARRIER] */
    short loadedAnimation;         /* 0x6 with the product in hand; -1 none */
    short y;                       /* 0x8 */
    short boxesAnimation;          /* 0xA of topSprites[CENTER_TOP_BOXES]; -1 none */
    short boxesX;                  /* 0xC where the pile of boxes stands */
    short sound;                   /* 0xE -1 none */
} CenterDelivery;
CENTER_CHECK(sizeof(CenterDelivery) == 0x10);
#define gCenterDeliveries target_02203c80
#define CENTER_DELIVERY_PIXEL 4096

/* CenterScene.caseSource: where the creation on the case comes from. */
enum CenterCaseSource {
    CENTER_CASE_SHELF = 0,         /* the shelf's, loaded in the save's work buffer */
    CENTER_CASE_CRATE = 1,         /* a Storage Crate, its header only */
    CENTER_CASE_CRATE_LOADED = 2,  /* the same with the creation downloaded */
    CENTER_CASE_STORE = 3,         /* the NinSoft Store's list */
    CENTER_CASE_STORE_LOADED = 4
};

/* ---- The wireless link ---------------------------------------------------- */
#define CENTER_PORT_DATA 0             /* CenterLink.dataOut, dataIn */
#define CENTER_PORT_REPLY 12           /* commandOut, commandIn */
/* The GGIDs of the session (OpenLink) and the session keys in the beacon
 * (GetLinkKey): systems only find others on the same screen. */
#define CENTER_GGID_DS 0x401056        /* DS exchange and friend registration */
#define CENTER_GGID_WII 0x401057
enum CenterLinkKey {
    CENTER_LINK_KEY_WII = 1,
    CENTER_LINK_KEY_DS = 2,
    CENTER_LINK_KEY_FRIEND = 3     /* registering a friend wirelessly */
};
/* The shortest time a progress window stays, in frames (timer). */
#define CENTER_WINDOW_FRAMES 60
#define CENTER_NAME_BYTES 0x20         /* ownName, partnerName */
#define CENTER_PACK_STACK_SIZE 0x800

/* ---- The Wi-Fi dialogue, the friend roster and the clock ------------------ */
/* CenterWifiWork.connectState: what RunWifiDialogue does next. */
enum CenterConnectState {
    CENTER_CONNECT_ONLINE = 0,     /* start connecting */
    CENTER_CONNECT_OFFLINE = 1,    /* disconnect, asking first */
    CENTER_CONNECT_OFFLINE_NOW = 2, /* disconnect at once */
    CENTER_CONNECT_RUNNING = 3     /* answer the worker's events until it is done */
};
typedef struct CenterDate {
    unsigned year, month, day, weekday; /* year from 2000 */
} CenterDate;
typedef struct CenterTime {
    unsigned hour, minute, second;
} CenterTime;

/* The first 0x770 bytes of CenterWork (wwdiy/center.h) with the fields its
 * gaps hide. Use it as CENTER_WIFI->field; to be merged into CenterWork. */
typedef struct CenterWifiWork {
    /* 0x000 a request failed although the worker reports no error (a bad
     * file): shown as "A communication error occurred." */
    unsigned char failed;
    unsigned char ownCrateChecked; /* 0x001 */
    unsigned char friendCratesChecked; /* 0x002 */
    unsigned char pad3;
    int connectState;              /* 0x004 enum CenterConnectState */
    int connectGoal;               /* 0x008 the state StartWifiDialogue was asked for */
    SceneCallback onOnline;        /* 0x00C */
    SceneCallback onOffline;       /* 0x014 */
    /* 0x01C-0x699 what the save record keeps of Nintendo WFC, from its
     * offset 0x5C on (CopyWifiDataToSave). */
    TransferUserData userData;
    TransferFriend ownToken;       /* 0x05C the player's exchange token, sent to a new friend */
    TransferFriend ownFriend;      /* 0x068 the player's friend record */
    TransferFriend partnerToken;   /* 0x074 the partner's two, registering wirelessly */
    TransferFriend partnerFriend;  /* 0x080 */
    TransferFriend friends[CENTER_FRIENDS]; /* 0x08C */
    unsigned char friendNames[CENTER_FRIENDS][SAVE_NAME_BYTES]; /* 0x2E4 */
    /* 0x69A, 0x6CC, 0x6FE per friend (CopyFriendFlags): the entry is used;
     * the friend has registered this player, too; the record can be used */
    unsigned char friendUsed[CENTER_FRIENDS];
    unsigned char friendMutual[CENTER_FRIENDS];
    unsigned char friendValid[CENTER_FRIENDS];
    unsigned char typedName[SAVE_NAME_BYTES]; /* 0x730 the friend's name being typed */
    unsigned char pad743;
    union {
        unsigned long long typedCode; /* 0x744 the friend code being typed */
        int typedCodeWords[2];
    };
    /* 0x74C, 0x750 registering wirelessly: can this system and the partner's
     * take the other (enum TransferFriendResult) */
    int friendResult;
    int partnerFriendResult;
    CenterDate date;               /* 0x754 the server's clock (UpdateServerClock) */
    CenterTime time;               /* 0x764 */
} CenterWifiWork;
CENTER_FIELD(CenterWifiWork, onOnline, 0x00C);
CENTER_FIELD(CenterWifiWork, ownFriend, 0x068);
CENTER_FIELD(CenterWifiWork, friendNames, 0x2E4);
CENTER_FIELD(CenterWifiWork, friendUsed, 0x69A);
CENTER_FIELD(CenterWifiWork, typedName, 0x730);
CENTER_FIELD(CenterWifiWork, typedCode, 0x744);
CENTER_FIELD(CenterWifiWork, friendResult, 0x74C);
CENTER_FIELD(CenterWifiWork, date, 0x754);
CENTER_CHECK(sizeof(CenterWifiWork) == 0x770);
#define CENTER_WIFI ((CenterWifiWork *)gCenterWork)
/* SaveRecord offsets of the same data. */
#define CENTER_SAVE_USER_DATA 0x5C
#define CENTER_SAVE_OWN_FRIEND 0x9C
#define CENTER_SAVE_FRIENDS 0xA8
#define CENTER_SAVE_FRIEND_NAMES 0x300

#define gCenterFriendsChanged target_021a2b5f  /* u8: the friend roster must be saved */
#define gCenterUserDataChanged target_021a2b65 /* u8: the Wi-Fi user data must be saved */


/* Two address forms that compile as the original does where the plain ones do
 * not: a footer button, and the per-friend flags and names
 * (CENTER_FRIEND(index)->friendUsed[0]). */
#define CENTER_FOOTER_BUTTON(scene, button) \
    ((MenuSprite *)((unsigned)(scene)->footerButtons + (button) * sizeof(MenuSprite)))
#define CENTER_FRIEND_NAMES_OFFSET 0x2E4 /* CenterWifiWork.friendNames */
#define CENTER_FRIEND(index) ((CenterWifiWork *)((unsigned char *)gCenterWork + (index)))

/* A button of CenterScene.footerButtons and the like: the keyframe animation
 * runs forward (in) or backward (out); bit 0 of MenuSprite.motionFlags. */
#define CENTER_MOTION_FORWARD 1
/* The callback of entry i of gCenterSteps2 is entry 512 + i of the table. */
#define CENTER_STEPS2(entry) gCenterSteps2[(entry) - 512]
#endif
