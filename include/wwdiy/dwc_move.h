/* Types and calls of the Wi-Fi code at ov030 0x0223b74c-0x0224bc24:
 *   dwcutilui  - the parts under the Wi-Fi settings screens: access point
 *                scan, settings being edited, sound, windows, cells, fonts,
 *                heap, input, tasks;
 *   dwcutil    - "move the user ID": the settings sent to another DS as a
 *                DS Download Play parent (dwc_moveid, dwc_mov_mbp, dwc_mov_wh);
 *   DWC base   - friend data and user data (dwc_account);
 *   NHTTP      - the HTTP client with its own thread;
 *   DWC nd     - the download server client;
 *   DWC gdb    - the game database client, over GameSpy Sake.
 * Function names are the library's where the code agrees with it; members
 * marked "probably" follow from their use. Every u8 unusedXX[] is a range no
 * source of this area reads. C and C++ compatible. */
#ifndef WWDIY_DWC_MOVE_H
#define WWDIY_DWC_MOVE_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

#ifndef NULL
#define NULL 0
#endif

#define DWC_MOVE_CHECK_2(line, condition) typedef char dwc_move_check_##line[(condition) ? 1 : -1]
#define DWC_MOVE_CHECK_1(line, condition) DWC_MOVE_CHECK_2(line, condition)
#define DWC_MOVE_SIZE(type, size) DWC_MOVE_CHECK_1(__LINE__, sizeof(type) == (size))
#define DWC_MOVE_FIELD(type, member, offset) \
    DWC_MOVE_CHECK_1(__LINE__, (u32)&((type *)0)->member == (offset))

/* ---- Hardware and system words ------------------------------------------ */

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BLEND_MAIN ((volatile void *)0x04000050)
#define REG_BLEND_SUB ((volatile void *)0x04001050)
#define REG_KEYINPUT (*(volatile u16 *)0x04000130)
/* The keys of the ARM7 (X, Y, lid) in the shared work area. */
#define SHARED_KEYS (*(volatile u16 *)0x027FFFA8)
#define SHARED_KEYS_LID 0x8000                      /* set while the DS is closed */

/* ---- The wireless manager ----------------------------------------------- */

typedef void (*WmCallback)(void *arg);
#define WM_ERRCODE_SUCCESS 0
#define WM_ERRCODE_OPERATING 2
#define WM_ERRCODE_NOMORE_CHANNEL 24
#define WM_STATE_IDLE 2                             /* ApScan.wmState */

/* What every wireless callback gets. */
typedef struct WmResult {
    u16 apiId;
    u16 errcode;                   /* 0x02 WM_ERRCODE_* */
} WmResult;

/* One station found by a scan. */
typedef struct WmBssDesc {
    u16 length;
    u16 rssi;
    u8 bssid[6];                   /* 0x04 */
    u16 ssidLength;                /* 0x0A */
    u8 ssid[32];                   /* 0x0C */
    u16 capaInfo;                  /* 0x2C */
    u8 unused2e[0x3C - 0x2E];
    u16 gameInfoLength;            /* 0x3C not 0: a DS game, not an access point */
} WmBssDesc;
DWC_MOVE_FIELD(WmBssDesc, capaInfo, 0x2C);
DWC_MOVE_FIELD(WmBssDesc, gameInfoLength, 0x3C);
#define WM_CAPA_PRIVACY 0x10

/* What the scan callback gets. */
typedef struct WmScanResult {
    u8 unused00[0xE];
    u16 bssDescCount;              /* 0x0E */
    WmBssDesc *bssDesc[16];        /* 0x10 */
    u16 linkLevel[16];             /* 0x50 */
} WmScanResult;
DWC_MOVE_FIELD(WmScanResult, linkLevel, 0x50);

/* The optional elements of a station's beacon. */
typedef struct WmElement {
    u8 id;
    u8 length;
    u8 pad[2];
    u8 *body;
} WmElement;
typedef struct WmOtherElements {
    u8 count;
    u8 pad[3];
    WmElement element[16];
} WmOtherElements;
#define WM_ELEMENT_RSN 0x30                         /* WPA2 */
#define WM_ELEMENT_VENDOR 0xDD                      /* WPA, when its body starts with gWpaOui */

/* ---- search.c: the access point scan ------------------------------------ */

enum ApSecurity { AP_SECURITY_OPEN = 0, AP_SECURITY_WEP = 1, AP_SECURITY_WPA = 2 };
#define AP_SCAN_MAX 20

typedef struct ApEntry {
    u8 ssid[32];
    u8 bssid[6];                   /* 0x20 all 0: free */
    u16 linkLevel;                 /* 0x26 */
    u8 security;                   /* 0x28 enum ApSecurity */
} ApEntry;
DWC_MOVE_SIZE(ApEntry, 0x2A);

typedef struct ApScan {
    u8 wmBuffer[0xF00];
    u8 scanBuffer[0x400];          /* 0x0F00 */
    ApEntry entries[AP_SCAN_MAX];  /* 0x1300 */
    u8 param[0x44];                /* 0x1648 the WM scan parameters */
    u16 wmState;                   /* 0x168C the start of the WM status */
    u8 unused168e[0x1E5C - 0x168E];
    s8 stopping;                   /* 0x1E5C */
} ApScan;
DWC_MOVE_FIELD(ApScan, param, 0x1648);
DWC_MOVE_FIELD(ApScan, stopping, 0x1E5C);

/* ---- setting.c: the connection settings being edited -------------------- */

/* One of the three saved connections (and the one being edited). */
typedef struct ApSetting {
    u8 unused00[0x40];
    u8 ssid[32];                   /* 0x40 */
    u8 unused60[0x20];
    u8 wepKey[4][16];              /* 0x80 */
    u8 ip[4];                      /* 0xC0 all 0: obtained automatically */
    u8 gateway[4];                 /* 0xC4 */
    u8 dnsPrimary[4];              /* 0xC8 all 0: obtained automatically */
    u8 dnsSecondary[4];            /* 0xCC */
    u8 netmaskLength;              /* 0xD0 */
    u8 unusedD1[0xE6 - 0xD1];
    u8 wepMode;                    /* 0xE6 bits 0-1: the size of the key */
    u8 setType;                    /* 0xE7 enum ApSetType */
    u8 unusedE8[0xF0 - 0xE8];
} ApSetting;
DWC_MOVE_SIZE(ApSetting, 0xF0);
DWC_MOVE_FIELD(ApSetting, setType, 0xE7);
/* For copying one: retail copies it as plain bytes. */
typedef struct ApSettingBytes {
    u8 data[sizeof(ApSetting)];
} ApSettingBytes;
enum ApSetType { AP_SET_BY_RAKU = 2 };              /* set by "Rakuraku WLAN Start" */

typedef struct ApSettingSlot {
    ApSetting setting;
    u8 unusedF0[0x10];
} ApSettingSlot;

/* gSettingWork */
typedef struct SettingWork {
    ApSettingSlot saved[4];        /* 0x000 as they are in the DS's flash memory */
    ApSetting edit;                /* 0x400 */
    u8 netmask[4];                 /* 0x4F0 edit.netmaskLength as an address */
    u8 index;                      /* 0x4F4 the slot being edited */
    u8 autoAddress;                /* 0x4F5 */
    u8 autoDns;                    /* 0x4F6 */
    u8 unused4f7;
    u16 crcTable[256];             /* 0x4F8 */
} SettingWork;
DWC_MOVE_SIZE(SettingWork, 0x6F8);
DWC_MOVE_FIELD(SettingWork, netmask, 0x4F0);

/* What Rakuraku WLAN Start hands over. */
typedef struct RakuResult {
    u8 ssid[32];
    s32 wepMode;                   /* 0x20 1: 5-byte key, 2: 13 bytes, 3: 16 bytes */
    s32 unused24;
    u8 wepKey[4][32];              /* 0x28 */
} RakuResult;

/* ---- task.c, list.c, deque.c: the utility's building blocks ------------- */

typedef struct UtilNode {
    struct UtilNode *prev;
    struct UtilNode *next;
} UtilNode;
typedef struct UtilList {
    UtilNode head;
    UtilNode tail;                 /* 0x08 */
} UtilList;

/* A ring of free items. */
typedef struct UtilStack {
    u16 capacity;
    u8 head;                       /* 0x2 */
    u8 tail;                       /* 0x3 */
    void *items[1];                /* 0x4 */
} UtilStack;

typedef struct UtilTask UtilTask;
typedef void (*UtilTaskFunc)(UtilTask *task, void *arg);
struct UtilTask {
    UtilTask *prev;
    UtilTask *next;
    UtilTaskFunc func;             /* 0x08 */
    void *arg;                     /* 0x0C */
    u8 priority;                   /* 0x10 lower ones run first */
    u8 freeArg;                    /* 0x11 free `arg` with the task */
};
DWC_MOVE_SIZE(UtilTask, 20);

/* The two task lists: run in the frame, or in the V-blank interrupt. */
enum UtilTaskList { TASKS_MAIN = 0, TASKS_VBLANK = 1 };
typedef struct UtilTaskPool {
    UtilStack *freeTasks;
    UtilStack *deleted;            /* 0x04 probably the tasks to be removed */
    UtilList *list;                /* 0x08 */
    UtilTask first;                /* 0x0C */
    UtilTask last;                 /* 0x20 */
    s32 capacity;                  /* 0x34 */
    u8 active;                     /* 0x38 */
    u8 pad39[3];
    UtilTask *tasks;               /* 0x3C */
} UtilTaskPool;
DWC_MOVE_SIZE(UtilTaskPool, 0x40);

/* ---- Display: cells, texts, windows ------------------------------------- */

typedef struct OamAttr {
    u16 attr0;                     /* bits 0-7: y */
    u16 attr1;                     /* bits 0-8: x */
    u16 attr2;                     /* bits 10-11: priority */
    u16 attr3;
} OamAttr;

/* The sprites of one picture. */
typedef struct UtilCell {
    struct UtilCell *prev;
    struct UtilCell *next;
    OamAttr *oam;                  /* 0x08 */
    u8 count;                      /* 0x0C */
} UtilCell;

typedef struct OamBuffer {
    OamAttr oam[2][128];
    UtilStack *freeOam[2];         /* 0x800 */
    UtilTask *task;                /* 0x808 */
} OamBuffer;
DWC_MOVE_SIZE(OamBuffer, 0x80C);

/* A piece of object VRAM, in units of four characters. */
typedef struct VramBlock {
    struct VramBlock *prev;
    struct VramBlock *next;
    u16 offset;                    /* 0x08 */
    u16 size;                      /* 0x0A */
} VramBlock;
typedef struct VramPool {
    VramBlock blocks[32];
    VramBlock head;                /* 0x180 */
    VramBlock tail;                /* 0x18C */
    UtilList *list;                /* 0x198 */
    UtilStack *freeBlocks;         /* 0x19C */
} VramPool;
DWC_MOVE_SIZE(VramPool, 0x1A0);

/* A picture that text is drawn into: sprites, or a screen's BG0. */
typedef struct UtilText {
    u8 canvas[0x28];
    void *buffer;                  /* 0x28 the VRAM block (sprites) or the characters (BG) */
    union {
        UtilTask *task;            /* 0x2C BG: uploads `buffer` */
        struct {
            u16 charName;          /* 0x2C */
            u8 width;              /* 0x2E in characters */
            u8 height;             /* 0x2F */
        } obj;
    } u;
} UtilText;
DWC_MOVE_SIZE(UtilText, 0x30);

typedef struct TextWork {
    u8 fonts[2][8];
    UtilText objTexts[32];         /* 0x010 */
    UtilText bgTexts[2];           /* 0x610 main screen, sub screen */
    UtilStack *freeObjTexts;       /* 0x670 */
    void *fontFiles[2];            /* 0x674 */
    u8 dirty[2];                   /* 0x67C bgTexts[i] is to be uploaded */
} TextWork;
DWC_MOVE_FIELD(TextWork, bgTexts, 0x610);
DWC_MOVE_FIELD(TextWork, dirty, 0x67C);

typedef struct UtilPoint {
    u16 x, y;
} UtilPoint;
typedef struct UtilRect {
    u16 left, top, right, bottom;
} UtilRect;

/* window.c: the dialog box. */
enum DialogResult {
    DIALOG_HIDDEN = -2,
    DIALOG_NONE = -1,              /* shown, no button pushed yet */
    DIALOG_BUTTON_FIRST = 0,
    DIALOG_BUTTON_SECOND = 1
};
typedef struct DialogWork {
    UtilCell *frame;
    UtilCell *textCell;            /* 0x04 */
    UtilCell *buttons[2];          /* 0x08 */
    UtilText *text;                /* 0x10 */
    UtilTask *task;                /* 0x14 */
    u8 unused18[2];
    s8 brightness;                 /* 0x1A of the screen behind */
    s8 result;                     /* 0x1B enum DialogResult */
    u8 layout;                     /* 0x1C */
    u8 frames;                     /* 0x1D */
    u8 darken;                     /* 0x1E darken the screen behind first */
} DialogWork;
DWC_MOVE_FIELD(DialogWork, layout, 0x1C);
DWC_MOVE_SIZE(DialogWork, 0x20);

/* effect.c: a fade of one screen. */
typedef struct UtilFade {
    UtilTask *task;
    s16 frame;                     /* 0x04 */
    u16 length;                    /* 0x06 */
    u8 type;                       /* 0x08 index of gFadeTable */
    u8 active;                     /* 0x09 */
} UtilFade;
DWC_MOVE_SIZE(UtilFade, 0xC);
typedef struct UtilFadeTable {
    s8 finalLevel[4];
    u8 flags[4];                   /* 1: count down to 0, 0x10: darker, not brighter */
} UtilFadeTable;

/* scrollbar.c */
typedef struct ScrollBarWork {
    u8 unused00[0x1A];
    u8 pos;                        /* 0x1A */
    u8 unused1b;
    s8 pushed;                     /* 0x1C the part that was pushed */
    s8 interval;                   /* 0x1D probably the frames to the next step */
} ScrollBarWork;

/* step.c: the step shown on the sub screen. */
typedef struct StepRow {
    UtilCell *cells[5];
    UtilTask *task;                /* 0x14 0: the animation is over */
    s8 leaving;                    /* 0x18 */
} StepRow;
typedef struct StepWork {
    void *screenData;
    StepRow *row;                  /* 0x04 */
} StepWork;

/* usbap.c: the search for the Nintendo Wi-Fi USB Connector. */
typedef struct UsbConnector {
    u8 bssid[6];
    u8 ready;                      /* 0x6 */
} UsbConnector;
typedef struct UsbScan {
    u8 wmBuffer[0xF00];
    u8 scanBuffer[0x400];          /* 0x0F00 */
    UsbConnector connectors[16];   /* 0x1300 */
    void (*callback)(int ready);   /* 0x1370 */
    u8 param[0x44];                /* 0x1374 the WM scan parameters */
    u8 unused13b8[0x1B95 - 0x13B8];
    u8 pending;                    /* 0x1B95 a result no callback took yet */
} UsbScan;
DWC_MOVE_FIELD(UsbScan, callback, 0x1370);
DWC_MOVE_FIELD(UsbScan, pending, 0x1B95);

/* sound.c */
typedef struct UtilSound {
    u8 archive[0x94];
    u32 handle;                    /* 0x94 */
    void *data;                    /* 0x98 */
    UtilTask *task;                /* 0x9C */
} UtilSound;
DWC_MOVE_SIZE(UtilSound, 0xA0);
enum UtilSoundId { UTIL_SOUND_CANCEL = 6, UTIL_SOUND_DECIDE = 7 };

/* input.c */
#define UTIL_KEY_COUNT 14
#define UTIL_KEY_MASK 0x2FFF
#define UTIL_REPEAT_START 40       /* frames */
#define UTIL_REPEAT_NEXT 47
typedef struct UtilInput {
    u8 samples[0x28];
    UtilPoint point;               /* 0x28 */
    UtilPoint prevPoint;           /* 0x2C */
    u16 held;                      /* 0x30 keys */
    u16 pressed;                   /* 0x32 */
    u16 repeated;                  /* 0x34 */
    u16 released;                  /* 0x36 */
    u8 touching : 1;               /* 0x38 */
    u8 touchTrigger : 1;
    u8 touchRepeat : 1;
    u8 touchRelease : 1;
} UtilInput;
DWC_MOVE_FIELD(UtilInput, held, 0x30);
typedef struct UtilInputState {
    u8 lidClosed;
    u8 repeatCount;
    UtilInput *input;              /* 0x04 */
} UtilInputState;

/* interrupt.c and sub.c: what the utility puts back when it ends. */
typedef struct SavedInterrupts {
    void *vblank;
    u32 enabled;                   /* 0x04 */
} SavedInterrupts;
typedef struct SavedVramBanks {
    s32 bg;
    s32 obj;                       /* 0x04 */
    s32 bgExtPltt;                 /* 0x08 */
    s32 objExtPltt;                /* 0x0C */
    s32 tex;                       /* 0x10 */
    s32 texPltt;                   /* 0x14 */
    s32 clearImage;                /* 0x18 */
    s32 subBg;                     /* 0x1C */
    s32 subObj;                    /* 0x20 */
    s32 subBgExtPltt;              /* 0x24 */
    s32 subObjExtPltt;             /* 0x28 */
    s32 arm7;                      /* 0x2C */
    s32 lcdc;                      /* 0x30 */
} SavedVramBanks;

/* archive.c: the files in rom:/dwc/utility.bin, under "dwc:/". */
typedef struct FileHandle {
    u8 unused00[0x24];
    u32 top;                       /* 0x24 */
    u32 bottom;                    /* 0x28 */
    u8 unused2c[0x48 - 0x2C];
} FileHandle;
DWC_MOVE_SIZE(FileHandle, 0x48);
typedef struct FileArchive {
    u8 unused00[0x28];
    u32 base;                      /* 0x28 where the archive starts in the card */
    u8 unused2c[0x5C - 0x2C];
} FileArchive;
typedef struct UtilArchive {
    void *tables;
    void *openFiles[32];           /* 0x04 */
    UtilStack *openFileStack;      /* 0x84 */
    FileArchive archive;           /* 0x88 */
    u16 lockId;                    /* 0xE4 */
} UtilArchive;
DWC_MOVE_SIZE(UtilArchive, 0xE8);
DWC_MOVE_FIELD(UtilArchive, archive, 0x88);

/* ---- dwc_mov_mbp.c: the Download Play parent ---------------------------- */

enum MovMbpStateId {
    MOV_MBP_STATE_STOP, MOV_MBP_STATE_IDLE, MOV_MBP_STATE_ENTRY, MOV_MBP_STATE_DATASENDING,
    MOV_MBP_STATE_REBOOTING, MOV_MBP_STATE_COMPLETE, MOV_MBP_STATE_CANCEL, MOV_MBP_STATE_ERROR
};
/* The state and the children in each stage, one bit per aid. */
typedef struct MovMbpState {
    u16 state;
    u16 connected;                 /* 0x02 */
    u16 requested;                 /* 0x04 */
    u16 entered;                   /* 0x06 */
    u16 downloading;               /* 0x08 */
    u16 bootable;                  /* 0x0A */
    u16 rebooting;                 /* 0x0C */
} MovMbpState;

/* The parent as the children see it. */
typedef struct MbUser {
    u8 color : 4;
    u8 player : 4;                 /* its number */
    u8 nameLength;
    u16 name[10];
} MbUser;
/* The DS's owner, from its settings. */
typedef struct OwnerInfo {
    u8 language;
    u8 favoriteColor;
    u8 birthMonth;
    u8 birthDay;
    u16 nickName[11];
    u16 nickNameLength;
    u16 comment[27];
} OwnerInfo;
/* The child program and how it is shown on the other DS. */
typedef struct MbGame {
    const char *romFilePath;
    u16 *gameName;
    u16 *gameIntroduction;
    const char *iconCharPath;
    const char *iconPalettePath;
    u32 ggid;                      /* 0x14 */
    u8 maxPlayers;                 /* 0x18 */
} MbGame;
#define MOV_MBP_FILE_SIZE 0x10000

typedef struct MovMbpWork {
    MovMbpState state;
    u8 childInfo[0x2C - 0xE];      /* 0x0E */
    u8 fileBuffer[MOV_MBP_FILE_SIZE]; /* 0x2C the child program */
    u8 unused1002c[0x14];
    u8 mbBuffer[0xB100];           /* 0x10040 */
    void *mbBufferUsed;            /* 0x1B140 mbBuffer */
    void *fileBufferUsed;          /* 0x1B144 fileBuffer */
    u8 unused1b148[0x18];
    u8 wireless[1];                /* 0x1B160 a MovWhWork */
} MovMbpWork;
DWC_MOVE_FIELD(MovMbpWork, mbBuffer, 0x10040);
DWC_MOVE_FIELD(MovMbpWork, mbBufferUsed, 0x1B140);
DWC_MOVE_FIELD(MovMbpWork, wireless, 0x1B160);

/* ---- dwc_mov_wh.c: the wireless link ------------------------------------ */

enum MovWhState {
    MOV_WH_STOP, MOV_WH_IDLE, MOV_WH_SCANNING, MOV_WH_BUSY, MOV_WH_CONNECTED, MOV_WH_DATASHARING,
    MOV_WH_KEYSHARING, MOV_WH_MEASURECHANNEL, MOV_WH_CONNECT_FAIL, MOV_WH_ERROR, MOV_WH_FATAL
};
typedef struct MovWhWork {
    void *userGameInfo;            /* 0x00 the WM parent parameters start here */
    u16 userGameInfoLength;        /* 0x04 */
    u16 pad06;
    u32 ggid;                      /* 0x08 */
    u8 unused0c[0x40 - 0x0C];
    u32 state;                     /* 0x40 enum MovWhState */
    u32 connectMode;               /* 0x44 */
    s32 unknown48;
    void *judgeAccept;             /* 0x4C asked whether a child may connect */
    u16 aid;                       /* 0x50 */
    u16 bitmap;                    /* 0x52 the connected machines, bit 0: this one */
    s32 lastError;                 /* 0x54 */
    u32 seed;                      /* 0x58 random, chooses among equally free channels */
    u16 channel;                   /* 0x5C */
    u16 minBusy;                   /* 0x5E in percent */
    u16 bestChannels;              /* 0x60 one bit per channel */
    u8 unused62[0x80 - 0x62];
    u8 wmBuffer[0xF00];            /* 0x80 */
    u8 sendBuffer[0xE0];           /* 0xF80 */
    u8 recvBuffer[0x240];          /* 0x1060 */
    s32 sendBufferSize;            /* 0x12A0 */
    s32 recvBufferSize;            /* 0x12A4 */
    u8 unused12a8[0x13A8 - 0x12A8];
    s32 unknown13a8;
    s32 wepKeySetup;               /* 0x13AC a function that fills the WEP key, or 0 */
    s32 unknown13b0;
    u8 unused13b4[0x13E0 - 0x13B4];
    u8 dataSharing[0x1C00 - 0x13E0]; /* 0x13E0 */
    u8 dataSet[0x200];             /* 0x1C00 */
    u8 keySharing[1];              /* 0x1E00 */
} MovWhWork;
DWC_MOVE_FIELD(MovWhWork, state, 0x40);
DWC_MOVE_FIELD(MovWhWork, wmBuffer, 0x80);
DWC_MOVE_FIELD(MovWhWork, recvBufferSize, 0x12A4);
DWC_MOVE_FIELD(MovWhWork, wepKeySetup, 0x13AC);
DWC_MOVE_FIELD(MovWhWork, keySharing, 0x1E00);
typedef struct MovWh {
    void *logPrint;
    MovWhWork *work;               /* 0x04 */
} MovWh;

/* ---- dwc_moveid.c: sending the user ID ---------------------------------- */

enum MoveIdState {
    MOVE_ID_READY = 0x01,
    MOVE_ID_START_WIRELESS = 0x02,
    MOVE_ID_CHILD_ENTERED = 0x05,
    MOVE_ID_SENDING = 0x06,
    MOVE_ID_CONNECT = 0x08,
    MOVE_ID_DONE = 0x0C,
    MOVE_ID_ENDED_CANCEL = 0x1A,
    MOVE_ID_ENDED_ERROR = 0x1D
};
typedef struct MoveIdFrame {
    u16 code;
    u16 arg;
    u8 data[0x40];
} MoveIdFrame;
typedef struct MoveIdWork {
    MoveIdFrame sendFrame;         /* 0x000 */
    u8 unused44[0x100 - 0x44];
    MoveIdFrame received[2];       /* 0x100 from this DS and from the other one */
    u8 unused188[0x200 - 0x188];
    u16 shareStep;                 /* 0x200 */
    u16 childCode;                 /* 0x202 */
    u32 messageCount;              /* 0x204 */
    u8 unused208[0x648 - 0x208];
    u16 tgid;                      /* 0x648 */
    u16 channel;                   /* 0x64A */
    u8 backupPages[0x404];         /* 0x64C */
    u8 dataHead[0x40];             /* 0xA50 the first part of sendData */
    u8 state;                      /* 0xA90 enum MoveIdState */
    u8 prevState;                  /* 0xA91 */
    u8 maxPlayers;                 /* 0xA92 */
    u8 host;                       /* 0xA93 */
    u32 hostCount;                 /* 0xA94 */
    u32 entryFrames;               /* 0xA98 */
    s32 timer;                     /* 0xA9C */
    void *childInfo[1];            /* 0xAA0 */
    u8 *sendData;                  /* 0xAA4 */
    u8 unusedAA8[8];
    MoveIdFrame *sendFrameUsed;    /* 0xAB0 sendFrame */
    MbGame game;                   /* 0xAB4 */
    u8 unusedAD0[0xB00 - 0xAD0];
    u8 parent[1];                  /* 0xB00 a MovMbpWork */
} MoveIdWork;
DWC_MOVE_FIELD(MoveIdWork, received, 0x100);
DWC_MOVE_FIELD(MoveIdWork, messageCount, 0x204);
DWC_MOVE_FIELD(MoveIdWork, state, 0xA90);
DWC_MOVE_FIELD(MoveIdWork, game, 0xAB4);
DWC_MOVE_FIELD(MoveIdWork, parent, 0xB00);

/* ---- dwc_account.c: friend data and user data --------------------------- */

/* The kind of friend data, the low two flag bits. */
enum AccDataType { ACC_NO_DATA = 0, ACC_LOGIN_ID = 1, ACC_FRIEND_KEY = 2, ACC_PROFILE_ID = 3 };
#define ACC_FLAGS_SHIFT 11
#define ACC_FLAGS_MASK 0x1FFFFF
#define ACC_USER_ID_HIGH_MASK 0x7FF
#define ACC_TYPE_MASK 3
#define ACC_IS_BUDDY 4
#define ACC_BUDDY_FLAG 8
#define ACC_FLAG_4 0x10
#define ACC_FLAG_5 0x20

/* One friend: a login ID, a friend key or a profile ID. */
typedef struct FriendData {
    u32 flags;                     /* 0x0 bits 0-10: high part of the user ID; 11-31: ACC_* */
    u32 low;                       /* 0x4 the user ID's low part, the friend key or the profile ID */
    u32 high;                      /* 0x8 the player ID or the friend key's high part */
} FriendData;

/* This DS's account for the game. */
typedef struct UserData {
    s32 size;
    FriendData tempLogin;          /* 0x04 */
    FriendData login;              /* 0x10 */
    s32 profileId;                 /* 0x1C */
    u32 flags;                     /* 0x20 */
    u32 gameCode;                  /* 0x24 */
    u8 unused28[0x3C - 0x28];
    u32 crc;                       /* 0x3C of everything before it */
} UserData;
DWC_MOVE_SIZE(UserData, 0x40);
#define USER_DATA_DIRTY 1          /* UserData.flags: has to be saved */

/* ---- NHTTP --------------------------------------------------------------- */

typedef void *(*NetAlloc)(int size, int align);
typedef void (*NetFree)(void *block);

/* Named after where the thread sets them. */
enum NhttpError {
    NHTTP_ERROR_NONE = 0,
    NHTTP_ERROR_MEMORY = 1,
    NHTTP_ERROR_CONNECTION = 3,    /* no socket */
    NHTTP_ERROR_ADDRESS = 4,       /* bad URL or unknown host */
    NHTTP_ERROR_CONNECT = 5,
    NHTTP_ERROR_BUFFER_FULL = 6,
    NHTTP_ERROR_RESPONSE = 7,      /* the header makes no sense */
    NHTTP_ERROR_CANCELED = 8,
    NHTTP_ERROR_SYSTEM = 9,        /* mutex or thread */
    NHTTP_ERROR_NETWORK = 10,
    NHTTP_ERROR_PARAMETER = 11
};
enum NhttpMethod { NHTTP_GET = 0, NHTTP_POST = 1, NHTTP_HEAD = 2 };
/* What the socket calls return. */
#define NHTTP_SOCKET_ERROR (-1001)
#define NHTTP_SOCKET_CANCELED (-1002)
#define NHTTP_SOCKET_BUFFER_FULL (-1003)
#define SOCKET_NOT_CONNECTED (-56)                  /* the server closed the connection */
#define SOCKET_IN_PROGRESS (-26)

/* A header field or a post value, in a ring. */
typedef struct HttpField {
    struct HttpField *prev;
    struct HttpField *next;
    char *label;                   /* 0x08 */
    char *value;                   /* 0x0C */
    int length;                    /* 0x10 of a post value */
    int isBinary;                  /* 0x14 */
} HttpField;

#define HTTP_HEADER_FIRST 0x400
#define HTTP_HEADER_BLOCK 0x200
typedef struct HttpHeaderBlock {
    struct HttpHeaderBlock *next;
    s8 data[HTTP_HEADER_BLOCK];
} HttpHeaderBlock;

typedef struct HttpResponse {
    volatile int headerLength;
    volatile int received;         /* 0x04 bytes of the body */
    int complete;                  /* 0x08 */
    int bufferSize;                /* 0x0C */
    void *allHeaders;              /* 0x10 */
    char *field;                   /* 0x14 the last header field asked for */
    char *buffer;                  /* 0x18 the caller's, for the body */
    HttpHeaderBlock *extraHeader;  /* 0x1C what does not fit in `header` */
    s8 header[HTTP_HEADER_FIRST];  /* 0x20 */
} HttpResponse;
DWC_MOVE_SIZE(HttpResponse, 0x420);

typedef struct HttpSsl {
    u8 connection[0x800];
    char *host;                    /* 0x800 */
    u8 unused804[0x810 - 0x804];
    u32 (*authCallback)(u32 result); /* 0x810 */
    void *rootCa;                  /* 0x814 */
    int rootCaCount;               /* 0x818 */
    u8 unused81c[0x830 - 0x81C];
} HttpSsl;
DWC_MOVE_SIZE(HttpSsl, 0x830);

typedef void (*HttpCallback)(int error, HttpResponse *response, void *param);
#define HTTP_BOUNDARY_LENGTH 20
typedef struct HttpRequest {
    int sent;
    int canceled;                  /* 0x04 */
    int https;                     /* 0x08 */
    int hostEnd;                   /* 0x0C offsets in `url` */
    int pathStart;                 /* 0x10 */
    int contentLength;             /* 0x14 -1: the server did not tell */
    int rootCaCount;               /* 0x18 */
    void *rootCa;                  /* 0x1C */
    HttpSsl *ssl;                  /* 0x20 */
    char *url;                     /* 0x24 */
    int port;                      /* 0x28 */
    void *param;                   /* 0x2C for `callback` */
    HttpResponse *response;        /* 0x30 */
    HttpField *headers;            /* 0x34 */
    HttpField *posts;              /* 0x38 */
    HttpCallback callback;         /* 0x3C */
    int method;                    /* 0x40 enum NhttpMethod */
    s8 boundary[HTTP_BOUNDARY_LENGTH]; /* 0x44 of a multipart post: "--" and 18 characters */
} HttpRequest;
DWC_MOVE_SIZE(HttpRequest, 0x58);
DWC_MOVE_FIELD(HttpRequest, boundary, 0x44);

/* A request that waits for the thread or is being run. */
typedef struct HttpQueued {
    struct HttpQueued *prev;
    struct HttpQueued *next;
    int id;                        /* 0x08 */
    HttpRequest *request;          /* 0x0C */
    int socket;                    /* 0x10 -1: none yet */
} HttpQueued;

/* NHTTP's variables in a row, as the startup and cleanup see them; the other
 * functions reach them through symbols of their own (gNhttpError ...). */
typedef struct NhttpState {
    int started;
    int error;                     /* 0x04 enum NhttpError */
    NetAlloc alloc;                /* 0x08 */
    NetFree free;                  /* 0x0C */
    HttpQueued *current;           /* 0x10 */
    int quit;                      /* 0x14 */
    void *stack;                   /* 0x18 */
    int nextId;                    /* 0x1C */
    HttpQueued *queue;             /* 0x20 */
} NhttpState;

/* Sockets that were closed but may still be closing, with their SSL work. */
#define CLOSED_SOCKET_MASK 7
typedef struct ClosedSocket {
    int socket;
    HttpSsl *ssl;
} ClosedSocket;
enum ClosedRingIndex { CLOSED_HEAD = 0, CLOSED_TAIL = 1 };  /* of gNhttpClosedRing */

/* ---- DWC nd: the download server ---------------------------------------- */

/* Named after where these sources set them. */
enum NdError {
    ND_ERROR_NONE = 0,
    ND_ERROR_MEMORY = 1,
    ND_ERROR_BUSY = 2,
    ND_ERROR_HTTP = 3,
    ND_ERROR_BUFFER_FULL = 4,
    ND_ERROR_SERVER = 5,           /* the server answered with "returncd" */
    ND_ERROR_CANCELED = 6,
    ND_ERROR_PARAMETER = 7,
    ND_ERROR_SYSTEM = 8
};
enum NdReason { ND_REASON_COUNT = 1, ND_REASON_LIST = 2, ND_REASON_FILE = 3 };
typedef void (*NdCallback)(int reason, int error, int serverError);

typedef struct NdFileInfo {
    char name[33];
    char pad21;
    u16 description[51];           /* 0x22 */
    char attr1[11];                /* 0x88 */
    char attr2[11];                /* 0x93 */
    char attr3[11];                /* 0x9E */
    char padA9[3];
    u32 size;                      /* 0xAC */
} NdFileInfo;
DWC_MOVE_SIZE(NdFileInfo, 0xB0);

typedef struct NdRequest {
    int id;
    int reason;                    /* 0x04 enum NdReason */
    NdCallback callback;           /* 0x08 */
    void *threadEvent;             /* 0x0C a message queue to wake, or 0 */
    union {
        int *count;                /* 0x10 ND_REASON_COUNT: where the number goes */
        struct {
            NdFileInfo *files;     /* 0x10 */
            int count;             /* 0x14 */
            char *buffer;          /* 0x18 */
            char *offsetText;      /* 0x1C base64 */
            char *countText;       /* 0x20 base64 */
        } list;
        struct {
            char *nameText;        /* 0x10 base64 */
            u32 size;              /* 0x14 */
        } file;
    } u;
} NdRequest;
DWC_MOVE_SIZE(NdRequest, 0x24);

typedef struct NdContext {
    void (*cleanedUp)(void);
    int hasApInfo;                 /* 0x04 */
    char *token;                   /* 0x08 */
    NetAlloc alloc;                /* 0x0C */
    char *url;                     /* 0x10 */
    int running;                   /* 0x14 */
    NdCallback callback;           /* 0x18 */
    int error;                     /* 0x1C enum NdError */
    NetFree free;                  /* 0x20 */
    int requestId;                 /* 0x24 -1: none */
    char *attrs[3];                /* 0x28 base64 */
} NdContext;

/* What DWC_GetApInfo tells of the access point. */
typedef struct ApInfo {
    int type;
    int areaCode;                  /* 0x4 probably */
    char name[9];                  /* 0x8 */
} ApInfo;

/* ---- DWC gdb: the game database ----------------------------------------- */

enum GdbStateId { GDB_STATE_NOT_INITIALIZED, GDB_STATE_READY, GDB_STATE_IN_ASYNC, GDB_STATE_DWC_ERROR };
/* Their names are in gGdbOperationNames. */
enum GdbOperation {
    GDB_NONE, GDB_INITIALIZE, GDB_CREATE_RECORD, GDB_DELETE_RECORD, GDB_UPDATE_RECORD,
    GDB_DOWNLOAD_FILE, GDB_UPLOAD_FILE, GDB_GET_MY_RECORDS, GDB_GET_RECORD_LIMIT, GDB_GET_RECORDS,
    GDB_RATE_RECORD, GDB_SEARCH_RECORDS, GDB_GET_RANDOM_RECORD, GDB_GET_RECORD_COUNT
};
/* What a call returns at once; only the codes these sources set are named. */
enum GdbError {
    GDB_ERROR_NONE = 0,
    GDB_ERROR_MEMORY = 1,
    GDB_ERROR_LOGIN_TICKET = 4,
    GDB_ERROR_UNKNOWN = 17,
    GDB_ERROR_ALREADY_INITIALIZED = 18,
    GDB_ERROR_NOT_INITIALIZED = 19,
    GDB_ERROR_IN_ASYNC = 20,
    GDB_ERROR_GHTTP = 21,
    GDB_ERROR_IN_DWC_ERROR = 22
};
/* What DWC_GdbGetAsyncResult returns later. */
enum GdbAsyncResult {
    GDB_RESULT_NONE = 0,
    GDB_RESULT_SUCCESS = 1,
    GDB_RESULT_UNKNOWN = 22,
    GDB_RESULT_FILE_UNKNOWN = 28,
    GDB_RESULT_GHTTP = 29
};
/* The DWC error that a failure is reported as. */
enum GdbDwcError { GDB_DWC_NONE = 0, GDB_DWC_NETWORK = 8, GDB_DWC_MEMORY = 9, GDB_DWC_GDB = 20 };

typedef struct GdbContext {
    void *sake;
    int state;                     /* 0x4 enum GdbStateId */
    int operation;                 /* 0x8 enum GdbOperation */
    int result;                    /* 0xC enum GdbAsyncResult */
} GdbContext;

typedef void (*GdbRecordsCallback)(int count, void *records, void *param);
/* The running request: what Sake is asked, then what the answer needs. */
typedef struct GdbRecordsRequest {
    const char *table;
    void *fieldNames;
    int fieldCount;
    GdbRecordsCallback callback;   /* 0x0C */
} GdbRecordsRequest;
typedef union GdbRequest {
    int words[17];
    struct {
        const char *table;
        void *fields;
        int fieldCount;            /* 0x8 */
        int *recordId;             /* 0xC */
    } create;
    struct {
        const char *table;
        int recordId;
    } remove;
    struct {
        const char *table;
        int recordId;              /* 0x4 */
        void *fields;
        int fieldCount;            /* 0xC */
    } update;
    struct {
        int handle;
        void (*callback)(void *data, int size, void *param); /* 0x4 */
    } download;
    struct {
        void *post;
        int handle;                /* 0x4 */
        int *fileId;               /* 0x8 */
    } upload;
    GdbRecordsRequest getMy;
    struct {
        const char *table;
        int *limit;
        int *owned;
    } recordLimit;
    struct {
        const char *table;
        void *recordIds;
        int recordCount;
        void *fieldNames;
        int fieldCount;
        GdbRecordsCallback callback; /* 0x14 */
    } getRecords;
    struct {
        const char *table;
        int recordId;
        u8 rating;                 /* 0x8 */
    } rate;
    struct {
        const char *table;
        void *fieldNames;
        int fieldCount;
        int options[9];            /* 0x0C */
        GdbRecordsCallback callback; /* 0x30 */
    } search;
    struct {
        const char *table;
        int unused04[3];
        GdbRecordsCallback callback; /* 0x10 */
    } random;
    struct {
        const char *table;
        int unused04[2];
        int *count;                /* 0x0C */
    } recordCount;
} GdbRequest;

/* ---- Calls --------------------------------------------------------------- */

#ifdef __cplusplus
extern "C" {
#endif

/* System library. */
int OS_DisableIrqMask(int mask);
int OS_EnableIrqMask(int mask);
int OS_SetIrqMask(int mask);
int OS_ResetRequestIrqMask(int mask);
int OS_EnableInterrupts(int enable, ...);
void *OS_GetIrqFunction(int mask);
void OS_SetIrqFunction(int mask, void (*handler)(void));
void OS_Terminate(void);
u64 OS_GetTick(void);
void OS_GetMacAddress(void *address);
void OS_GetOwnerInfo(OwnerInfo *info);
void OS_GetLowEntropyData(void *buffer);
void OS_Sleep(int milliseconds);
int OS_IsThreadAvailable(void);
void OS_CreateThread(void *thread, void (*entry)(void *), void *arg, void *stackTop, int stackSize, int priority);
void OS_WakeupThreadDirect(void *thread);
void OS_JoinThread(void *thread);             /* waits for the thread's end */
void OS_InitMessageQueue(void *queue, void *messages, int count);
int OS_SendMessage(void *queue, int message, int block);
int OS_ReceiveMessage(void *queue, void *message, int block);
void OS_InitMutex(void *mutex);               /* makes a mutex */
void OS_LockMutex(void *mutex);
void OS_UnlockMutex(void *mutex);
int OS_SNPrintf(char *dest, int size, const char *format, ...);
int OS_SPrintf(char *dest, const char *format, ...);
int OS_GetLockID(void);
void CARD_LockRom(u16 lockId);                      /* the card bus */
void CARD_UnlockRom(u16 lockId);
void DC_InvalidateRange(void *address, u32 size);
void DC_FlushRange(const void *address, u32 size);
void MI_CpuFill8(void *dest, int value, u32 size);
void MI_CpuCopy8(const void *source, void *dest, u32 size);
void MIi_CpuClearFast(u32 value, void *dest, u32 size);
void MIi_CpuClear16(u32 value, void *dest, u32 size);
void MI_UncompressLZ8(const void *source, void *dest);
int memcmp(const void *left, const void *right, u32 size) __attribute__((pure)); /* only reads memory */
int STD_GetStringLength(const char *text);
int STD_CompareString(const char *left, const char *right);
int STD_CompareNString(const char *left, const char *right, int count);
int FX_DivS32(int dividend, int divisor);
int FX_ModS32(int dividend, int divisor);
void MATHi_CRC8InitTable(void *table, int polynomial);
void MATHi_CRC16InitTableRev(void *table, int polynomial);
void MATHi_CRC32InitTableRev(void *table, u32 polynomial);
u8 MATH_CalcCRC8(const void *table, const void *data, int size); /* CRC-8 */
u32 MATH_CalcCRC32(const void *table, const void *data, int size);
void DGT_Hash1Reset(void *context);
void MATH_MD5Update(void *context, const void *data, int size);
void DGT_Hash1GetDigest_R(void *digest, void *context);
int PM_SetLCDPower(int on);
int PM_GetLEDPattern(int *blink);                    /* the power LED's blinking */
void PMi_SendLEDPatternCommand(int blink);
void KeepVersionText(const char *text);

/* Files and the card. */
void FS_InitFile(FileHandle *file);
int FS_OpenFile(FileHandle *file, const char *path);
int FS_ReadFile(FileHandle *file, void *dest, int size);
int FS_CloseFile(FileHandle *file);           /* closes the file */
int FS_ChangeDir(const char *path);
void FS_InitArchive(FileArchive *archive);
int FS_RegisterArchiveName(FileArchive *archive, const char *name, int nameLength);
void FS_SetArchiveProc(FileArchive *archive, int (*proc)(FileHandle *file, int command), u32 flags);
int FS_LoadArchive(FileArchive *archive, u32 base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize,
                   int (*read)(FileArchive *archive, void *dest, u32 position, u32 size),
                   int (*write)(void));
int FS_LoadArchiveTables(FileArchive *archive, void *dest, int size);
void FS_NotifyArchiveAsyncEnd(FileArchive *archive, int result);
void CARDi_ReadRom(int dma, u32 source, void *dest, u32 size, void (*callback)(FileArchive *), void *arg, int async);

/* Display and sound. */
void G2x_SetBlendBrightness_(volatile void *registers, int planes, int level);
void G2x_ChangeBlendBrightness_(volatile void *registers, int level);
void *G2_GetBG0CharPtr(void);
void GX_LoadOAM(const void *source, u32 offset, u32 size);
void GXS_LoadOAM(const void *source, u32 offset, u32 size);
void GX_LoadBG0Char(const void *source, u32 offset, u32 size);
void GXS_LoadBG0Char(const void *source, u32 offset, u32 size);
void GX_SetBankForLCDC(int banks);
int GX_DisableBankForLCDC(void);
void NNS_SndInit(void);                     /* starts the sound library */
void NNS_SndMain(void);
void NNS_SndArcInitOnMemory(void *archive, void *data);
int NNS_SndArcPlayerSetup(void *heap);
int NNS_SndArcPlayerStartSeqArc(u32 *handle, int seqArc, int index);
void NNS_SndHandleInit(u32 *handle);
void NNS_SndPlayerSetVolume(u32 *handle, int volume);
void NNS_SndPlayerSetTrackPitch(u32 *handle, int tracks, int pitch);
void NNS_SndPlayerStopSeq(u32 *handle, int fadeFrames);
void NNS_SndPlayerSetPlayerVolume(int player, int volume);
void NNS_SndPlayerSetPlayableSeqCount(int player, int count);
void NNS_SndPlayerSetAllocatableChannel(int player, u32 channels);
void *NNS_FndCreateExpHeapEx(void *start, u32 size, u32 options);
void NNS_FndDestroyExpHeap(void *heap);
void *NNS_FndAllocFromExpHeapEx(void *heap, u32 size, int align);
void NNS_FndFreeToExpHeap(void *heap, void *block);
int NNS_G2dCharCanvasDrawChar(void *canvas, void *font, int x, int y, int color, u16 character);
int NNS_G2dArrangeOBJ1D(OamAttr *oam, int width, int height, int x, int y, int color, int charName, int option);
void TP_RequestAutoSamplingStopAsync(void);
void TP_WaitBusy(int requests);
int TP_CheckError(int requests);

/* The VRAM banks: each "disable" returns the banks that were in use. */
int GX_DisableBankForBG(void);                    /* main BG */
int GX_DisableBankForOBJ(void);                    /* main OBJ */
int GX_DisableBankForBGExtPltt(void);             /* BG extended palettes */
int GX_DisableBankForOBJExtPltt(void);                 /* OBJ extended palettes */
int GX_DisableBankForTex(void);                    /* textures */
int GX_DisableBankForTexPltt(void);                    /* texture palettes */
int GX_DisableBankForClearImage(void);                    /* clear image */
int GX_DisableBankForSubBG(void);                    /* sub BG */
int GX_DisableBankForSubOBJ(void);                    /* sub OBJ */
int GX_DisableBankForSubBGExtPltt(void);               /* sub BG extended palettes */
int GX_DisableBankForSubOBJExtPltt(void);                /* sub OBJ extended palettes */
int GX_DisableBankForARM7(void);                    /* ARM7 */
void GX_SetBankForBG(int banks);
void GX_SetBankForOBJ(int banks);
void GX_SetBankForBGExtPltt(int banks);
void GX_SetBankForOBJExtPltt(int banks);
void GX_SetBankForTex(int banks);
void GX_SetBankForTexPltt(int banks);
void GX_SetBankForClearImage(int banks);
void GX_SetBankForARM7(int banks);
void GX_SetBankForSubBG(int banks);
void GX_SetBankForSubOBJ(int banks);
void GX_SetBankForSubBGExtPltt(int banks);
void GX_SetBankForSubOBJExtPltt(int banks);

/* Wireless. */
int WM_StartScanEx(WmCallback callback, const void *param);
void WM_ReadStatus(void *status);
void WM_GetOtherElements(WmOtherElements *elements, WmBssDesc *desc);
int WM_Reset(WmCallback callback);
int WM_End(WmCallback callback);
int WM_SetIndCallback(WmCallback callback);
int WM_SetParentParameter(WmCallback callback, void *parameter);
int WM_StartParent(WmCallback callback);
int WM_EndParent(WmCallback callback);
int WM_EndMP(WmCallback callback);
int WM_StartMP(WmCallback callback, void *recvBuffer, int recvSize, void *sendBuffer, int sendSize, int frequency);
int WM_Disconnect(WmCallback callback, int aid);
int WM_MeasureChannel(WmCallback callback, int mode, int threshold, int channel, int milliseconds);
void *WM_GetSharedDataAddress(void *sharing, void *dataSet, int aid);
u16 WM_GetNextTgid(void);
int WM_Initialize(void *buffer, WmCallback callback, int dma); /* WM_Initialize */
int WM_StartKeySharing(void *buffer, int port);     /* starts the key sharing */
int WM_EndKeySharing(void *buffer);                /* ends the key sharing */
int MB_Init(void *work, const MbUser *user, u32 ggid, u32 tgid, int dma);
int MB_StartParentFromIdle(u16 channel);
int MB_GetSegmentLength(FileHandle *file);
int MB_ReadSegment(FileHandle *file, void *buffer, u32 size);
int MB_RegisterFile(const MbGame *game, const void *segment);
int MB_CommIsBootable(int aid);
void MB_EndToIdle(void);              /* ends the Download Play parent */
void MB_SetParentCommSize(int size, int times);  /* MB_SetParentCommParam */
void MB_CommSetParentStateCallback(void *callback);     /* MB_CommSetParentStateCallback */
void *MB_CommGetChildUser(int aid);         /* MB_CommGetChildUser */

/* Sockets and SSL. */
int SOC_Close(int socket);
int SOC_Shutdown(int socket, int how);
int SOC_InetAtoN(const char *text, u32 *address);
u32 SOCL_Resolve(const char *name);
int SOCL_EnableSsl(int socket, HttpSsl *ssl);
void CPS_SslAddRandomSeed(const void *seed, int size);

/* The rest of DWC. */
int DWCi_BACKUPlRead(void *pages);
void DWCi_BACKUPlConvMaskAddr(int length, void *address);
int DWCi_BACKUPlConvMaskCidr(const void *address);
int DWC_BM_Init(void *work);
void DWCi_BM_GetWiFiInfo(void *info);
int DWC_Auth_CheckWiFiIDNeedCreate(void);
void DWCi_AUTH_MakeWiFiID(void *work);
int DWC_GetApInfo(ApInfo *info);
int DWCi_IsError(void);
int DWC_GetLastError(int *errorCode);
void DWCi_SetError(int error, int errorCode);
void *DWCi_GsMalloc(u32 size);
void *DWCi_GsRealloc(void *block, u32 size);
void DWCi_GsFree(void *block);
void *DWCi_GsMemalign(u32 align, u32 size);
void gsiMemoryCallbacksSet(void *(*allocate)(u32), void (*release)(void *), void *(*resize)(void *, u32),
                           void *(*align)(u32, u32));
void gsCoreThink(int milliseconds);
void gsCoreShutdown(void);
int gsCoreIsShutdown(void);

/* dwcutilui. */
void DWCi_ChangeScene(void (*scene)(void));
void *DWCi_MSGlGetEx(int file, int message, int slot, int value);
int DWCi_CMNlFontFlag(void);
void scenesetusbready1_procBoth1(void);
void search_callback(void *arg);
int search_startScan(void);
void search_renewInfo(WmScanResult *result);
void DWCi_SETTINGlConvAddress(const u8 *digits, u8 *address);
void DWCi_SETTINGlSet(void);
u8 *DWCi_SETTINGlGetMemMap(void);
void setting_write(int index);
void scrollbar_calcRect(int part, UtilRect *rect);
void DWCi_SNDlPlay(int sound);
void DWCi_SNDlSetVolume(int volume);
void DWCi_SNDlSetPitch(int tracks, int pitch);
void DWCUtilSound_UpdateTask(UtilTask *task, void *arg);
void step_taskEnd0(UtilTask *task, void *arg);
void usbap_cbWm(void *arg);
void DWCi_WINlEnd(void);
int DWCi_WINlGet(void);                            /* enum DialogResult */
void window_taskV(UtilTask *task, void *arg);
void window_taskMove(UtilTask *task, void *arg);
void window_taskEnd1(UtilTask *task, void *arg);
void window_taskEnd3(UtilTask *task, void *arg);
void window_disp(int y);
void window_dispCell(UtilCell *cell, int y);
void *DWCi_ARClReadEx(const char *path, u32 *size, int align);
int archive_cmpBack(const char *path, const char *ending, int length);
int archive_userProc(FileHandle *file, int command);
int archive_cbRead(FileArchive *archive, void *dest, u32 position, u32 size);
void archive_cbReadRom(FileArchive *archive);
int DWCUtilRomResource_WriteArchive(void);
UtilCell *DWCi_CELLlForm(int screen, int count, int fromFront);
OamAttr *DWCi_CELLlGetObj(UtilCell *cell, int index);
int DWCi_CELLlGetObjNum(UtilCell *cell);
void DWCi_CELLlSetEffect(UtilCell *cell, int index, int effect, int affine);
void DWCi_CELLlSetPalette(UtilCell *cell, int index, int mode, int palette);
void DWCi_CELLlSetPosition(UtilCell *cell, int index, int x, int y);
void DWCi_CELLlSetPriority(UtilCell *cell, int index, int priority);
void DWCi_CELLlGetPosition(UtilCell *cell, int index, int *x, int *y);
void DWCi_CEINlSet(int screen, int id, OamAttr *oam);
UtilCell *DWCi_CEINlSetExCell(int screen, int id, int fromFront);
UtilStack *DWCi_QUElForm(int count);
UtilStack *DWCi_QUElFormEx(int count, void *first, int stride);
void DWCi_QUElPushBack(UtilStack *stack, void *item);
void *DWCi_QUElPopBack(UtilStack *stack);
void effect_taskWait(UtilTask *task, void *arg);
UtilText *DWCi_FNTlFormEx(int screen, int width, int height, int fromFront, int *cellCount, int font);
void DWCi_FNTlDeleteBg(UtilText *text);
void DWCi_FNTlDrawRect(UtilText *text, int x, int y, int width, int height, int color, int flags, const void *message);
void DWCi_FNTlDisp(UtilText *text, int x, int y, UtilCell *cell, int priority);
void DWCi_InputRect(int left, int top, int right, int bottom, UtilRect *rect);
void DWCi_GXlSetWndPlane(int screen, int window, int planes, int effect);
void DWCi_GXlSetWndPosition(int screen, int window, const void *rect);
void *DWCi_HEAPlAlloc(int size, int align);
void *DWCi_HEAPlAllocEx(int size, int align);
void DWCi_HEAPlFree_(void *pointer);
void input_readKey(void);
void input_readTouch(void);
int DWCi_TPlCheckTrigger(const UtilRect *rect);
int DWCi_TPlCheckRepeat(const UtilRect *rect);
void interrupt_intrVBlank(void);
UtilList *DWCi_LSTlForm(void);
void DWCi_LSTlErase(void *node);
void DWCi_LSTlInsert(void *position, void *node);
void DWCi_LSTlPushBack(UtilList *list, void *node);
void DWCi_LSTlPushFront(UtilList *list, void *node);
OamAttr *DWCi_OBJlFormGx(int screen);
void obj_taskTransfer(UtilTask *task, void *arg);
void DWCi_OVRlFree(VramBlock *block);
void DWCi_ClearVramBanks(void);
void DWCi_TSKlAct(int list);
UtilTask *DWCi_TSKlForm(int list, UtilTaskFunc func, void *arg, int priority);
UtilTask *task_formTask(int list, UtilTaskFunc func, void *arg, int priority, int freeArg);
void DWCi_TSKlChangeFunc(UtilTask *task, UtilTaskFunc func);
void DWCi_TSKlDelete(int list, UtilTask *task);
void DWCi_TSKlDeleteEx(int list, UtilTask *task);
void task_deleteTcb(int list, UtilTask *task);

/* dwcutil: moving the user ID. */
void DWCi_MOV_MBP_MemInit(MovMbpWork *work);
void DWCi_MOV_MBP_Init(u32 ggid, u32 tgid);
int DWCi_MOV_MBP_RegistFile(const MbGame *game);
void DWCi_MOV_MBP_StartDownloadAll(void);
void DWCi_MOV_MBP_ChangeState(int state);
void dwc_mov_mbp_ParentStateCallback(void);
void *DWCi_MOV_MBP_GetChildInfo(int aid);
int DWCi_MOV_MBP_GetPlayerNo(const u8 *macAddress);
void DWCi_MOV_WH_MemInit(void *work);
void DWCi_MOV_WH_ChangeSysState(int state);
void DWCi_MOV_WH_SetError(int error);
void DWCi_MOV_WH_StateOutSetParentParam(void *arg);
int DWCi_MOV_WH_StateInSetParentWEPKey(void);
int DWCi_MOV_WH_StateInStartParent(void);
void DWCi_MOV_WH_StateOutStartParent(void *arg);
void DWCi_MOV_WH_StateOutStartParentMP(void *arg);
void DWCi_MOV_WH_StateOutEndParentMP(void *arg);
void DWCi_MOV_WH_StateOutEndParent(void *arg);
void DWCi_MOV_WH_StateOutEndChildMP(void *arg);
int DWCi_MOV_WH_StateInEndChild(void);
void DWCi_MOV_WH_StateOutEndChild(void *arg);
int DWCi_MOV_WH_StateInReset(void);
void DWCi_MOV_WH_StateOutReset(void *arg);
void DWCi_MOV_WH_StateOutEnd(void *arg);
void DWCi_MOV_WH_SetGgid(u32 ggid);
int DWCi_MOV_WH_GetSystemState(void);
int DWCi_MOV_WH_StateInMeasureChannel(int channel);
typedef enum MovInitResult {
    MOV_INIT_FAILED,
    MOV_INIT_OK
} MovInitResult;
MovInitResult DWCi_MOV_WH_Initialize(void);
int DWCi_MOV_WH_StateInInitialize(void);
void DWCi_MOV_WH_IndicateHandler(void *arg);
void DWCi_MOV_WH_StateOutInitialize(void *arg);
void DWCi_MOV_WH_SetJudgeAcceptFunc(void *judge);
void DWCi_MOV_WH_Reset(void);
void DWCi_MOV_WH_Finalize(void);
int DWCi_MOV_WH_End(void);
void _DWCi_MOVPrepare(void);
int dwc_moveid_JudgeConnectableChild(void *child);
void Parent_InitDataShare(void);

/* dwc_account.c */
int DWCi_Acc_SetMaskBits(u32 *bits, u32 value, int shift, u32 mask);
void DWCi_Acc_SetFriendKey(FriendData *data, u64 friendKey);
void DWCi_Acc_SetGsProfileId(FriendData *data, u32 profileId);
int DWCi_Acc_GetFlags(const FriendData *data);
int DWCi_Acc_GetFlag_DataType(const FriendData *data);
int DWCi_Acc_IsBuddyData(const FriendData *data);
int DWCi_Acc_IsBuddyFlag(const FriendData *data);
void DWCi_Acc_SetFlags(FriendData *data, u32 flags);
void DWCi_Acc_SetFlag_DataType(FriendData *data, int type);
int DWC_Acc_CheckFriendKey(u64 friendKey, u32 gameCode, int method);
void DWCi_Acc_CreateUserData(UserData *user, u32 gameCode);
int DWC_IsValidFriendData(const FriendData *data);
int DWCi_Acc_IsDirty(const UserData *user);
void DWCi_Acc_ClearDirty(UserData *user);
void DWC_ReportFriendData(const UserData *user, const FriendData *data);

/* NHTTP. */
int NHTTP_Startup(NetAlloc alloc, NetFree free, int threadPriority);
void NHTTP_CleanupAsync(void (*finished)(void));
void NHTTPi_CleanupThreadProc(void *finished);
int NHTTPi_addHdrList(HttpField **list, char *label, char *value, int size);
HttpQueued *NHTTPi_getHdrFromList(void *list);
s8 incAscii(u8 character);
int NHTTPi_checkTagPost(void *request, const char *value, int length);
int NHTTP_AddHeaderField(HttpRequest *request, const char *label, const char *value);
int NHTTP_AddPostDataAscii(HttpRequest *request, const char *label, const char *value);
int NHTTP_SetRootCA(HttpRequest *request, const void *list, int count);
int NHTTPi_setReqQueue(HttpRequest *request);
HttpQueued *NHTTPi_findReqQueue(int id);
int NHTTPi_freeReqQueue(int id);
void NHTTPi_allFreeReqQueue(void);
HttpQueued *NHTTPi_getReqFromReqQueue(void);
int NHTTPi_initLockReqList(void);
void NHTTPi_exitLockReqList(void);
void NHTTPi_lockReqList(void);
void NHTTPi_unlockReqList(void);
int NHTTPi_createCommThread(int priority, void *stack);
void NHTTPi_destroyCommThread(void);
void NHTTPi_idleCommThread(void);
void NHTTPi_kickCommThread(void);
void setupGetcharFromHdrRecvBuf(HttpResponse *response, int position, HttpHeaderBlock **block, int *index);
int getcharFromHdrRecvBuf(HttpResponse *response, HttpHeaderBlock **block, int *index);
int NHTTPi_findNextLineHdrRecvBuf(HttpResponse *response, int position, int end, int *colon);
int NHTTPi_skipSpaceHdrRecvBuf(HttpResponse *response, int position, int end);
int NHTTPi_compareTokenN_HdrRecvBuf(HttpResponse *response, int position, int end, const void *token, int delimiter);
int NHTTPi_loadFromHdrRecvBuf(HttpResponse *response, void *dest, int position, int length);
int NHTTPi_isRecvBufFull(HttpResponse *response, u32 position);
int NHTTPi_RecvBuf(HttpRequest *request, int socket, int position, int flags);
int NHTTPi_RecvBufN(HttpRequest *request, int socket, u32 position, int size, int flags);
int NHTTP_DestroyRequest(HttpRequest *request);
void NHTTPi_deleteStrList(HttpField *list);
int NHTTPi_destroyRequestObject(HttpRequest *request);
int NHTTP_SendRequestAsync(HttpRequest *request);
int NHTTP_CancelRequestAsync(int id);
void NHTTPi_cancelAllRequests(void);
u32 NHTTPi_resolveHostname(HttpRequest *request);
void NHTTP_DestroyResponse(HttpResponse *response);
int NHTTPi_getHeaderValue(HttpResponse *response, const void *label, int *position);
int NHTTP_GetHeaderField(HttpResponse *response, const char *label, char **value);
int NHTTP_GetBodyAll(HttpResponse *response, char **body);
u32 NHTTPi_CpsAuthCallback(u32 result);
void NHTTPi_SetSSLseed(void);
int NHTTPi_SocOpen(HttpRequest *request);
int NHTTPi_SocClose(HttpRequest *request, int socket);
int NHTTPi_SocWaitClose(HttpRequest *request, int socket);
int NHTTPi_SocConnect(HttpRequest *request, int socket, u32 address, int port);
int NHTTPi_SocRecv(HttpRequest *request, int socket, void *dest, int size, int flags);
int NHTTPi_SocSend(HttpRequest *request, int socket, const void *data, int size, int flags);
void NHTTPi_SocCancel(HttpRequest *request, int socket);
int NHTTPi_strcmp(const char *left, const char *right);
int NHTTPi_strnicmp(const void *left, const void *right, int count);
int NHTTPi_strlen(const char *text);
void NHTTPi_memclr(void *dest, int size);
void NHTTPi_memcpy(void *dest, const void *source, int size);
int NHTTP_GetProgress(u32 *received, u32 *total);
int NHTTPi_SaveBuf(HttpRequest *request, int socket, int *used, const void *data, int size);
int NHTTPi_SkipLineBuf(HttpRequest *request, int socket);
void NHTTPi_FreeSSL(HttpSsl *ssl);
void NHTTPi_PushClosedSocket(int socket, HttpSsl **ssl);
void NHTTPi_FlushClosedSockets(void);
void NHTTPi_CommThreadProc(void *arg);
int NHTTPi_getUrlEncodedSize(const char *text);
int NHTTPi_encodeUrlChar(s8 *dest, int character);
int NHTTPi_strToHex(const void *text, int length);
int NHTTPi_strToInt(const void *text, int length);
int NHTTPi_intToStr(void *dest, u32 value);
int NHTTPi_compareToken(const void *left, const void *right);
int NHTTPi_strtonum(const char *text, int length);
int NHTTPi_memfind(const void *data, int size, const void *pattern, int patternSize);

/* DWC nd. */
void DWCi_Ndi_freeAttr(void);
int nd_setAttr(int index, const char *text);
int nd_getNchar(u8 *group, const u8 *text, int count);
int nd_decodeChar(int character);
int DWCi_Ndi_getDecodeLenBASE64(int length);
int DWCi_Ndi_getEncodeLenBASE64(int length);
int DWCi_Ndi_encodeBASE64(char *dest, const void *data, int size);
int DWCi_Ndi_decodeBASE64(void *dest, const void *text, int length);
char *nd_strAlloc(const char *text);
void nd_nhttpCleanupCallback(void);
int DWCi_Ndi_getApInfo(char *dest);
int DWCi_Ndi_getDSdesc(char *romCode, char *userId);
void DWCi_Ndi_getUserAgent(char *dest);
HttpRequest *NHTTP_CreateRequest(char *url, int method, void *buffer, int size, HttpCallback callback, void *param);
void nd_freeHttp(NdRequest *request, HttpRequest *http);
int nd_setupHttp(NdRequest **request, HttpRequest **http, const char *action, void *buffer, int size,
                 const char *logData);
int nd_runHttp(NdRequest *request, HttpRequest *http);
int DWCi_Ndi_response_count(HttpResponse *response, NdRequest *request);
int DWCi_Ndi_response_contents(HttpResponse *response, NdRequest *request);
int DWCi_Ndi_response_list(HttpResponse *response, NdRequest *request);
int DWCi_Ndi_initLockGlobal(void);
void DWCi_Ndi_freeLockGlobal(void);
void DWCi_Ndi_lockGlobal(void);
void DWCi_Ndi_unlockGlobal(void);
int DWCi_Ndi_initHttpCallback(void);
void DWCi_Ndi_freeHttpCallback(void);
int DWCi_Ndi_prepareHttpCallback(void);
void DWCi_Ndi_unprepareHttpCallback(void);
void DWCi_Ndi_kickThread(void *queue);
void DWCi_Ndi_getMacAddress(char *dest);
int DWCi_Ndi_strlen(const char *text);
int DWCi_Ndi_strncmp(const char *left, const char *right, int count);
void DWCi_Ndi_memclr(void *dest, int size);
void DWCi_Ndi_memcpy(void *dest, const void *source, int size);
int DWCi_Ndi_strToInt(const char *text, int length);
int DWCi_Ndi_intToStr(char *dest, u32 value);
int DWCi_Ndi_intToStrFigure(char *dest, u64 value, int digits);

/* DWC gdb and Sake. */
typedef void (*SakeCallback)(void *sake, void *request, int result, void *input, int *output, void *param);
typedef void (*GhttpCallback)(const char *buffer, int size, int error, void *param);
int DWC_GetGHTTPDataEx(const char *url, void *buffer, int size, int clearBuffer, GhttpCallback callback, void *param);
int DWC_PostGHTTPData(const char *url, void **post, GhttpCallback callback, void *param);
void DWC_GHTTPNewPost(void **post);
int ghttpPostAddFileFromMemoryA(void *post, const char *name, const void *data, int size,
                                const char *reportName, const char *contentType);
void DWCi_GdbPrintf(int line, const char *format, ...);
int DWCi_GdbCheckStateForAsyncProcess(int *error);
void DWCi_GdbShutdownGsCore(void);
void DWCi_GdbSakeRequestCallback(void *sake, void *request, int result, void *input, int *output, void *param);
void DWCi_GdbUploadCallback(const char *buffer, int size, int error, void *param);
void DWCi_GdbDownloadCallback(const char *buffer, int size, int error, void *param);
int DWCi_GdbStartupResultToError(int sakeResult, int *dwcError);
int DWCi_GdbStartRequestResultToError(int sakeResult, int *dwcError);
int DWCi_GdbGetStartRequestErrorCode(int operation, int error);
int DWCi_GdbHandleStartupResult(int sakeResult);
int DWCi_GdbHandleStartRequestResult(int operation, int sakeResult);
int DWCi_GdbRequestResultToAsyncResult(int sakeResult, int *dwcError);
int DWCi_GdbFileResultToAsyncResult(int fileResult, int *dwcError);
int DWCi_GdbGetRequestResultErrorCode(int operation, int result);
int DWCi_GdbHandleRequestResult(int operation, int sakeResult);
int DWCi_GdbHandleFileResult(int operation, int fileResult);
void DWCi_GdbSetAsyncStatus(int operation);
int sakeStartup(void **sake);
void sakeShutdown(void *sake);
void sakeSetGame(void *sake, const char *name, int id, const char *key);
void sakeSetProfile(void *sake, int profileId, const char *loginTicket);
int sakeGetStartRequestResult(void *sake);

/* ---- Variables ----------------------------------------------------------- */

extern ApScan *gDwcUtilApScan;
extern SettingWork *gDwcUtilSettings;
extern ScrollBarWork *gDwcUtilScrollBar;
extern UtilSound *gDwcUtilSound;
extern StepWork gDwcUtilStepScreen;
extern UsbScan *gDwcUtilUsbAp;
extern u8 gDwcUtilUsbState;
extern DialogWork *gDwcUtilWindow;
extern int gDwcUtilMessageFile;
extern MovMbpWork *gMovMbp;
extern MovWh gMovWh;
extern MoveIdWork *gMoveId;
extern UtilArchive *gDwcUtilArchive;
extern UtilFade *gDwcUtilFades;                     /* sub screen, main screen */
extern TextWork *gDwcUtilText;
extern void *gDwcUtilHeap;
extern UtilInputState gDwcUtilInput;
extern UtilInput *gDwcUtilInputWork;                /* gDwcUtilInput.input */
extern u8 gDwcUtilKeyRepeats[UTIL_KEY_COUNT];
extern SavedInterrupts gDwcUtilSavedInterrupts;
extern SavedVramBanks gDwcUtilSavedVramBanks;
extern OamBuffer *gDwcUtilOam;
extern VramPool *gDwcUtilVram;
extern UtilTaskPool *gDwcUtilTasks;

extern const u8 gDwcUtilWpaOui[4];                  /* 00 50 F2 01 */
extern const u8 gDwcUtilNoBssid[6];
extern const u8 gDwcUtilNoAddress[4];               /* 0.0.0.0 */
extern const UtilFadeTable gDwcUtilFadeTable;
/* window.c: the five layouts of the dialog box (constants; not declared const because retail does not order their loads that way). */
typedef struct WindowPlanes {
    u8 effect[6];
} WindowPlanes;
typedef struct UtilSize {
    u16 width, height;
} UtilSize;
extern u8 gDwcUtilWindowTextOffset[];         /* two u16, then the WindowPlanes */
extern const UtilRect gDwcUtilWindowTextArea;
extern const u8 gDwcUtilWindowButtonPlaces[5][2];
extern const u8 gDwcUtilWindowButtonCells[5][2];
extern const UtilSize gDwcUtilWindowTextSizes[];
extern const UtilPoint gDwcUtilWindowPositions[];
extern const UtilSize gDwcUtilWindowSizes[];
extern const UtilPoint gDwcUtilWindowButtonPositions[5][2];
extern const u8 gDwcUtilWindowFrameCells[];
extern const u8 gDwcUtilWindowButtonCounts[];
extern const u8 gDwcUtilTaskCapacity[2];
extern const char gDwcUtilArchiveName[];            /* "dwc" */
extern const char str_sound_sound_data_sdat_l[];
extern const char str_NWCUSBAP_0224eed4[];
extern const char str_rom_dwc_utility_bin[];
extern const char str_012llu[];
extern const char str_http_02251ed4[];              /* "http://" */
extern const char str_https_02251edc[];             /* "https://" */
extern const char str_HTTPSTATUSCODE_02251ee8[];
typedef struct NhttpPowersOfTen {
    u32 value[9];                  /* from 1000000000 down to 10 */
} NhttpPowersOfTen;
extern const NhttpPowersOfTen gNhttpPowersOfTen;
extern const s8 str_t9Sf4yfjf1RtvDu3AA[];            /* the boundary of multipart posts */

extern NhttpState gNhttp;
extern int gNhttpError;                             /* enum NhttpError */
extern NetAlloc gNhttpAlloc;
extern NetFree gNhttpFree;
extern HttpQueued *gNhttpCurrent;
extern volatile int gNhttpQuit;
extern int gNhttpNextId;
extern HttpQueued *gNhttpQueue;
extern u8 gNhttpCleanupThread[];
extern u8 gNhttpMessageBuffer[];
extern u8 gNhttpMutex[];
extern u8 gNhttpMessageQueue[];
extern u8 gNhttpThread[];
extern u8 gNhttpSslSeed[];
extern u32 gNhttpClosedRing[2];                     /* enum ClosedRingIndex */
extern ClosedSocket gNhttpClosedSockets[];
/* gNhttpClosedSockets from its first `ssl` on, as retail reaches that. */
typedef struct ClosedSslSlot {
    HttpSsl *ssl;
    int nextSocket;
} ClosedSslSlot;
extern ClosedSslSlot gNhttpClosedSsl[];
extern s8 gNhttpBuffer[];                           /* what is being sent or parsed */

extern NdContext gNd;
extern int gNdHasApInfo;
extern char *gNdToken;
extern NetAlloc gNdAlloc;
extern char *gNdUrl;
extern NdCallback gNdCallback;
extern int gNdError;                                /* enum NdError */
extern NetFree gNdFree;
extern int gNdRequestId;
extern char *gNdAttrs[3];
extern char gNdGameCodeText[];
extern char gNdMacAddressText[];
extern char gNdApInfoText[];
extern char gNdPasswordText[];
extern char gNdUserAgent[];
extern char gNdRomCodeText[];
extern char gNdUserIdText[];
extern char gNdLogDataText[];
extern char gNdCountBuffer[];
extern int gNdHttpBusy;
extern ApInfo gNdApInfo;
extern char gNdApName[];                            /* gNdApInfo.name */
extern const u64 gNdPowersOfTen[];                  /* from 10^16 down to 10 */
extern const u8 gNdRootCa[];
extern u8 gNdHttpMutex[];
extern u8 gNdMutex[];

extern GdbContext gGdb;
extern GdbRequest gGdbRequest;
extern const char *gGdbOperationNames[];
/* Some functions reach the request through the context just before it. */
typedef struct GdbWork {
    GdbContext context;
    GdbRequest request;
} GdbWork;

/* Texts: NHTTP, nd, gdb. */
extern const char str_GET_ov030[];
extern const char str_POST_ov030[];
extern const char str_HEAD_ov030[];
extern const char gNhttpTextRoot[];
extern const char str_HTTP_1_1[];
extern const char str_Host_ov030[];
extern const char gNhttpTextLineEnd[];
extern const char gNhttpTextColon[];
extern const char str_Content_Type_multipart_form_data_boundary[];
extern const char str_Content_Type_application_x_www_form_urlencoded[];
extern const char str_Content_Length_02251f94[];
extern const char str_Content_Disposition_form_data_name[];
extern const char gNhttpTextQuoteEnd[];
extern const char str_Content_Type_application_octet_stream_Content_Tr[];
extern const char gNhttpTextBoundaryEnd[];
extern const char gNhttpTextEquals[];
extern const char gNhttpTextAnd[];
extern const char str_HTTP[];
extern const char str_Content_Length_02251fc4[];
extern const char str_Connection_02251fd4[];
extern const char str_Keep_Alive_ov030[];
extern const char str_Transfer_Encoding[];
extern const char str_chunked[];
extern const char str_Nitro_WiFi_SDK_d_d_022520f0[];
extern const char str_HTTPSTATUSCODE_0225210c[];
extern const char str_returncd_0225211c[];
extern const char str_User_Agent_02252128[];
extern const char str_gamecd_02252134[];
extern const char str_rhgamecd[];
extern const char str_passwd_02252148[];
extern const char str_token_02252150[];
extern const char str_userid_02252158[];
extern const char str_macadr_02252160[];
extern const char str_action_02252168[];
extern const char str_attr1[];
extern const char str_attr2[];
extern const char str_attr3[];
extern const char str_apinfo_02252188[];
extern const char str_optionallogdata[];
extern const char str_Y291bnQ[];
extern const char str_bGlzdA[];
extern const char str_Y29udGVudHM[];
extern const char str_offset_ov030[];
extern const char str_num_022521a8[];
extern const char str_contents[];
extern const char str_Content_Length_022521b8[];
extern const char str_not_initialized[];
extern const char str_DWCi_GetLoginTicket_failed[];
extern const char str_sakeStartup_failed_d[];
extern const char str_sakeCreateRecord_failed_d[];
extern const char str_sakeDeleteRecord_failed_d[];
extern const char str_sakeUpdateRecord_failed_d[];
extern const char str_sakeGetFileDownloadURL_failed[];
extern const char str_DWC_GetGHTTPDataEx_failed_d[];
extern const char str_sakeGetFileUploadURL_failed[];
extern const char str_DWC_GHTTPNewPost_failed[];
extern const char str_data_02252400[];
extern const char str_ghttpPostAddFileFromMemory_failed[];
extern const char str_DWC_PostGHTTPData_failed_d[];
extern const char str_sakeGetMyRecords_failed_d[];
extern const char str_sakeGetSpecificRecords_failed_d[];
extern const char str_sakeSearchForRecords_failed_d[];
extern const char str_in_dwc_error_d[];
extern const char str_in_async_process[];
extern const char str_s_failed_d[];
extern const char str_table_field_num_record_id[];
extern const char str_table_record_id[];
extern const char str_table_record_id_field_num[];
extern const char str_record_num_d[];
extern const char str_table_limit_num_owned_num[];
extern const char str_table_record_id_rating[];
extern const char str_record_num_1[];
extern const char str_record_num_0[];
extern const char str_count_d[];
extern const char str_illegal_process_d[];
extern const char str_file_upload_failed_d[];
extern const char str_failed_to_find_Sake_File_Result_header[];
extern const char str_failed_to_upload_file_Sake_File_Result_d[];
extern const char str_unable_to_parse_Sake_File_Id_header[];
extern const char str_file_download_failed_d[];
extern const char str_DWCGdbError_d[];
extern const char str_DWCGdbAsyncResult_d[];

#ifdef __cplusplus
}
#endif

#endif
