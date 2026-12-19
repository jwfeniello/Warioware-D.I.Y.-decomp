/* Records of the libraries at the end of the main binary
 * (0x02088000-0x020B8000): NitroSystem, NitroSDK and the C runtime. Only the
 * fields the cleaned-up sources use are named; the offsets come from the
 * retail code. C and C++ compatible. */
#ifndef WWDIY_NITRO_LIBS_H
#define WWDIY_NITRO_LIBS_H

typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef int BOOL;
#ifndef NULL
#define NULL 0
#endif
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#define NITRO_FIELD(type, field, offset) \
    typedef char type##_##field##_Check[(int)&((type *)0)->field == (offset) ? 1 : -1]
#define NITRO_SIZE(type, size) typedef char type##_SizeCheck[sizeof(type) == (size) ? 1 : -1]

/* Register access */
#define REG16(address) (*(volatile u16 *)(address))
#define REG32(address) (*(volatile u32 *)(address))

/* ---- NitroSystem fnd: the frame heap ---- */

/* A saved heap position (NNS_FndRecordStateForFrmHeap). */
typedef struct FrameHeapState {
    u32 tag;                       /* 0x00 */
    void *head;                    /* 0x04 */
    void *tail;                    /* 0x08 */
    struct FrameHeapState *previous; /* 0x0C */
} FrameHeapState;

/* Memory is handed out from both ends of [start, end). */
typedef struct FrameHeap {
    u8 unused00[0x18];
    void *start;                   /* 0x18 */
    void *end;                     /* 0x1C */
    u8 unused20[4];
    void *head;                    /* 0x24 next block from the start */
    void *tail;                    /* 0x28 next block from the end */
    FrameHeapState *state;         /* 0x2C last saved position */
} FrameHeap;
NITRO_FIELD(FrameHeap, start, 0x18);
NITRO_FIELD(FrameHeap, state, 0x2C);

/* ---- NitroSystem g2d: animations and cells ---- */

/* The header in front of every block of a 2D resource file. */
typedef struct G2dBlockHeader {
    u32 kind;                      /* 0x00 four letters, e.g. 'CHAR' */
    u32 size;                      /* 0x04 */
} G2dBlockHeader;

typedef struct G2dAnimSequence {
    u8 unused00[0x0C];
    struct G2dAnimFrame *frames;   /* 0x0C 8 bytes each */
} G2dAnimSequence;

typedef struct G2dAnimFrame {
    void *content;                 /* 0x00 */
    u32 duration;                  /* 0x04 */
} G2dAnimFrame;

typedef struct G2dCallBackFunctor {
    s32 type;                      /* 0x00 */
    u32 param;                     /* 0x04 */
    void *function;                /* 0x08 */
    u16 frame;                     /* 0x0C */
} G2dCallBackFunctor;

/* Plays one animation sequence. */
typedef struct G2dAnimCtrl {
    G2dAnimFrame *currentFrame;    /* 0x00 */
    G2dAnimFrame *shownFrame;      /* 0x04 last frame that was really shown */
    BOOL reverse;                  /* 0x08 */
    BOOL active;                   /* 0x0C */
    s32 currentTime;               /* 0x10 */
    s32 speed;                     /* 0x14 4096 = 1.0 */
    s32 playMode;                  /* 0x18 overrides the sequence's own, 0 for none */
    G2dAnimSequence *sequence;     /* 0x1C */
    G2dCallBackFunctor callback;   /* 0x20 */
} G2dAnimCtrl;
NITRO_FIELD(G2dAnimCtrl, callback, 0x20);

/* Scale, rotation and translation of a node. */
typedef struct G2dSrtControl {
    s32 type;                      /* 0x00 1: plain values */
    s32 scaleX, scaleY;            /* 0x04 4096 = 1.0 */
    s16 x, y;                      /* 0x0C */
    u16 rotation;                  /* 0x10 */
    u16 enabled;                   /* 0x12 G2D_SRT_* */
    u8 unused14[8];
} G2dSrtControl;
NITRO_SIZE(G2dSrtControl, 0x1C);
NITRO_FIELD(G2dSrtControl, enabled, 0x12);

/* ---- NitroSystem snd ---- */

/* Doubly linked list of NitroSystem; the link is inside the objects. */
typedef struct NNSFndList {
    void *head;                    /* 0x00 */
    void *tail;                    /* 0x04 */
    u16 count;                     /* 0x08 */
    u16 linkOffset;                /* 0x0A */
} NNSFndList;

typedef struct SndHeap {
    void *frameHeap;               /* 0x00 */
    NNSFndList sections;           /* 0x04 one per saved state */
} SndHeap;

/* One playing sequence. */
typedef struct SndSeqPlayer {
    u8 unused00[4];
    struct SndPlayer *player;      /* 0x04 */
    struct SndPlayerHeap *heap;    /* 0x08 */
    u8 unused0c[0x20];
    u8 status;                     /* 0x2C 1 playing, 2 fading out */
    u8 unused2d[2];
    u8 startFlag;                  /* 0x2F */
    u32 commandTag;                /* 0x30 tag of the start command */
    u8 unused34[8];
    u8 playerNo;                   /* 0x3C ARM7 player number */
    u8 priority;                   /* 0x3D */
} SndSeqPlayer;
NITRO_FIELD(SndSeqPlayer, status, 0x2C);
NITRO_FIELD(SndSeqPlayer, priority, 0x3D);

/* The game's handle to a playing sequence; NULL once it ended. */
typedef struct SndHandle {
    SndSeqPlayer *player;
} SndHandle;

/* A sound player of the sound archive. */
typedef struct SndPlayer {
    u8 unused00[0x0C];
    NNSFndList freeHeaps;          /* 0x0C */
    u8 unused18[4];
    u32 allocatableChannels;       /* 0x1C bit per channel, 0 for all */
    u8 unused20[4];
} SndPlayer;
NITRO_SIZE(SndPlayer, 0x24);

typedef struct SndPlayerHeap {
    u8 unused00[8];
    SndHeap *heap;                 /* 0x08 */
    SndSeqPlayer *player;          /* 0x0C */
} SndPlayerHeap;

/* A value that moves to a target in a number of steps. */
typedef struct SndFader {
    s32 start;                     /* 0x00 */
    s32 target;                    /* 0x04 */
    s32 counter;                   /* 0x08 */
    s32 frames;                    /* 0x0C */
} SndFader;

typedef struct SndArcFileEntry {
    u32 offset;                    /* 0x00 */
    u32 size;                      /* 0x04 */
    void *address;                 /* 0x08 NULL while not in memory */
    u32 reserved;                  /* 0x0C */
} SndArcFileEntry;

typedef struct SndArcFat {
    u8 unused00[0x0C];
    SndArcFileEntry files[1];      /* 0x0C */
} SndArcFat;

/* An open sound archive (SDAT). */
typedef struct SndArc {
    u8 unused00[0x84];
    SndArcFat *fat;                /* 0x84 */
    void *symbols;                 /* 0x88 */
    void *info;                    /* 0x8C */
} SndArc;
NITRO_FIELD(SndArc, fat, 0x84);

/* ---- NitroSDK gx ---- */

/* gGXState: which VRAM banks (bit 0: A ... bit 8: I) each use has. */
typedef struct GXState {
    u16 lcdc;                      /* 0x00 mapped for the CPU */
    u16 bg;                        /* 0x02 */
    u16 obj;                       /* 0x04 */
    u16 arm7;                      /* 0x06 */
    u16 texture;                   /* 0x08 */
    u16 texturePalette;            /* 0x0A */
    u16 clearImage;                /* 0x0C */
    u16 bgExtPalette;              /* 0x0E */
    u16 objExtPalette;             /* 0x10 */
    u16 subBg;                     /* 0x12 */
    u16 subObj;                    /* 0x14 */
    u16 subBgExtPalette;           /* 0x16 */
    u16 subObjExtPalette;          /* 0x18 */
} GXState;
NITRO_FIELD(GXState, subObjExtPalette, 0x18);

/* ---- NitroSDK os: threads, mutexes, messages ---- */

typedef struct OSThreadQueue {
    struct OSThread *head;         /* 0x00 */
    struct OSThread *tail;         /* 0x04 */
} OSThreadQueue;

typedef struct OSMutex {
    OSThreadQueue queue;           /* 0x00 waiting threads */
    struct OSThread *owner;        /* 0x08 */
    s32 depth;                     /* 0x0C */
    struct OSMutex *next;          /* 0x10 of the owner's mutexes */
    struct OSMutex *previous;      /* 0x14 */
} OSMutex;

typedef struct OSMutexQueue {
    OSMutex *head;                 /* 0x00 */
    OSMutex *tail;                 /* 0x04 */
} OSMutexQueue;

enum { OS_THREAD_STATE_WAITING, OS_THREAD_STATE_READY, OS_THREAD_STATE_TERMINATED };

typedef struct OSThread {
    u8 unused00[0x64];
    u32 state;                     /* 0x64 OS_THREAD_STATE_* */
    struct OSThread *next;         /* 0x68 */
    u32 id;                        /* 0x6C */
    u32 priority;                  /* 0x70 0 highest, 31 lowest */
    void *profiler;                /* 0x74 */
    OSThreadQueue *queue;          /* 0x78 the queue it sleeps in */
    struct OSThread *previousInQueue; /* 0x7C */
    struct OSThread *nextInQueue;  /* 0x80 */
    OSMutex *mutex;                /* 0x84 the mutex it waits for */
    OSMutexQueue mutexes;          /* 0x88 the mutexes it holds */
    u32 stackTop;                  /* 0x90 */
    u32 stackBottom;               /* 0x94 */
    u32 stackWarningOffset;        /* 0x98 */
    OSThreadQueue joinQueue;       /* 0x9C threads in OS_JoinThread */
    u8 unusedA4[0xB0 - 0xA4];
    void *sleepAlarm;              /* 0xB0 alarm that ends OS_Sleep */
    void *destructor;              /* 0xB4 */
    u8 unusedB8[0xC0 - 0xB8];
} OSThread;
NITRO_FIELD(OSThread, mutexes, 0x88);
NITRO_FIELD(OSThread, joinQueue, 0x9C);
NITRO_SIZE(OSThread, 0xC0);

/* OSi_ThreadInfo, read by the interrupt handler. */
typedef struct OSThreadInfo {
    u16 isNeedRescheduling;        /* 0x00 */
    u16 irqDepth;                  /* 0x02 */
    OSThread *current;             /* 0x04 */
    OSThread *list;                /* 0x08 */
    void *switchCallback;          /* 0x0C */
} OSThreadInfo;

/* Numbers and addresses the linker puts in, as the addresses of symbols; each
 * source declares them with the type it needs. */
#define gLinkerSystemStackSize target_00000000
#define gLinkerIrqStackSize target_00000800
#define gLinkerDtcm target_027e0000         /* 16 KB of fast memory for data */
#define gLinkerDtcmDataEnd target_027e0080  /* the stacks come behind it */
#define gLinkerMainMemoryEnd target_023e0000
#define gLinkerSharedAreaEnd target_027ff680
#define gLinkerArm9WorkRamEnd target_037f8000

/* gOSArenaWork */
typedef struct OSArenaWork {
    u32 unk00;                     /* 0x00 */
    BOOL useExtendedMemory;        /* 0x04 the program asks for more than 4 MB */
} OSArenaWork;

/* ---- NitroSDK snd ---- */

/* Commands to the ARM7's sound driver (PushCommand_impl). */
enum SndCommand {
    SND_COMMAND_START_SEQ, SND_COMMAND_STOP_SEQ, SND_COMMAND_PREPARE_SEQ,
    SND_COMMAND_START_PREPARED_SEQ, SND_COMMAND_PAUSE_SEQ, SND_COMMAND_SKIP_SEQ,
    SND_COMMAND_PLAYER_PARAM, SND_COMMAND_TRACK_PARAM, SND_COMMAND_MUTE_TRACK,
    SND_COMMAND_ALLOCATABLE_CHANNEL, SND_COMMAND_PLAYER_LOCAL_VAR,
    SND_COMMAND_PLAYER_GLOBAL_VAR, SND_COMMAND_START_TIMER, SND_COMMAND_STOP_TIMER,
    SND_COMMAND_SETUP_CHANNEL_PCM, SND_COMMAND_SETUP_CHANNEL_PSG,
    SND_COMMAND_SETUP_CHANNEL_NOISE, SND_COMMAND_SETUP_CAPTURE, SND_COMMAND_SETUP_ALARM,
    SND_COMMAND_CHANNEL_TIMER, SND_COMMAND_CHANNEL_VOLUME, SND_COMMAND_CHANNEL_PAN,
    SND_COMMAND_SURROUND_DECAY, SND_COMMAND_MASTER_VOLUME, SND_COMMAND_MASTER_PAN,
    SND_COMMAND_OUTPUT_SELECTOR, SND_COMMAND_LOCK_CHANNEL, SND_COMMAND_UNLOCK_CHANNEL,
    SND_COMMAND_STOP_UNLOCKED_CHANNEL, SND_COMMAND_SHARED_WORK, SND_COMMAND_INVALIDATE_SEQ,
    SND_COMMAND_INVALIDATE_BANK, SND_COMMAND_INVALIDATE_WAVE, SND_COMMAND_READ_DRIVER_INFO
};

typedef struct SndCommandBlock {
    struct SndCommandBlock *next;
} SndCommandBlock;

/* gSndCommandWork */
typedef struct SndCommandWork {
    SndCommandBlock *freeList;     /* 0x00 */
    u32 finishedTag;               /* 0x04 last list the ARM7 is done with */
    SndCommandBlock *reserveList;  /* 0x08 commands not sent yet */
    u8 unused0c[0x14];
    u32 currentTag;                /* 0x20 tag the next list gets */
} SndCommandWork;
NITRO_FIELD(SndCommandWork, currentTag, 0x20);

/* ---- NitroSDK spi: power management ---- */

/* PMi_Work */
typedef struct PMWork {
    u16 initialized;               /* 0x00 */
    u32 lcdOffCount;               /* 0x04 V-blank count when the screens went off */
    u32 lcdOnCount;                /* 0x08 V-blank count when they came on, probably */
    s32 sleepEnded;                /* 0x0C the ARM7 woke up */
    s32 amp;                       /* 0x10 last PM_SetAmp */
    u8 unused14[8];
    volatile BOOL lock;            /* 0x1C a request is running */
    void (*callback)(u32 result, void *arg); /* 0x20 */
    void *arg;                     /* 0x24 */
    u16 *reply;                    /* 0x28 where a register value goes */
} PMWork;
NITRO_FIELD(PMWork, lock, 0x1C);
NITRO_FIELD(PMWork, reply, 0x28);

/* ---- NitroSDK fs ---- */

enum FSCommand {
    FS_COMMAND_READFILE, FS_COMMAND_WRITEFILE, FS_COMMAND_SEEKDIR, FS_COMMAND_READDIR,
    FS_COMMAND_FINDPATH, FS_COMMAND_GETPATH, FS_COMMAND_OPENFILEFAST, FS_COMMAND_OPENFILEDIRECT,
    FS_COMMAND_CLOSEFILE, FS_COMMAND_ACTIVATE, FS_COMMAND_IDLE, FS_COMMAND_NONE = 14
};

enum FSResult {
    FS_RESULT_SUCCESS, FS_RESULT_FAILURE, FS_RESULT_BUSY, FS_RESULT_CANCELED, FS_RESULT_UNSUPPORTED,
    FS_RESULT_ERROR, FS_RESULT_PROC_ASYNC, FS_RESULT_PROC_DEFAULT, FS_RESULT_PROC_UNKNOWN
};

typedef struct FSFile {
    struct FSFile *next;           /* 0x00 */
    void *arg;                     /* 0x04 */
    struct FSArchive *archive;     /* 0x08 */
    u32 flags;                     /* 0x0C */
    s32 command;                   /* 0x10 last command, 14 for none */
    s32 error;                     /* 0x14 */
    OSThreadQueue waiting;         /* 0x18 */
    u32 fileId;                    /* 0x20 */
    u32 top;                       /* 0x24 position in the archive */
    u32 bottom;                    /* 0x28 */
    u32 position;                  /* 0x2C */
    u32 args[3];                   /* 0x30 arguments of the running command */
} FSFile;
NITRO_FIELD(FSFile, fileId, 0x20);
NITRO_FIELD(FSFile, args, 0x30);

/* ---- NitroSDK wm: wireless ---- */

enum WmErrCode {
    WM_ERRCODE_SUCCESS, WM_ERRCODE_FAILED, WM_ERRCODE_OPERATING, WM_ERRCODE_ILLEGAL_STATE,
    WM_ERRCODE_WM_DISABLE, WM_ERRCODE_NO_DATASET, WM_ERRCODE_INVALID_PARAM
};

enum WmState {
    WM_STATE_READY, WM_STATE_STOP, WM_STATE_IDLE, WM_STATE_CLASS1, WM_STATE_TESTMODE, WM_STATE_SCAN,
    WM_STATE_CONNECT, WM_STATE_PARENT
};

/* Orders to the ARM7; the answer comes to the callback of the same number. */
enum WmApiId {
    WM_APIID_INITIALIZE, WM_APIID_RESET, WM_APIID_END, WM_APIID_ENABLE, WM_APIID_DISABLE,
    WM_APIID_POWER_ON, WM_APIID_POWER_OFF, WM_APIID_SET_P_PARAM, WM_APIID_START_PARENT,
    WM_APIID_END_PARENT, WM_APIID_START_SCAN, WM_APIID_END_SCAN, WM_APIID_SET_MP_DATA = 15,
    WM_APIID_SET_WEPKEY = 20, WM_APIID_SET_BEACON_IND = 25, WM_APIID_SET_LIFETIME = 29,
    WM_APIID_MEASURE_CHANNEL = 30, WM_APIID_INDICATION = 0x80
};

/* Settings of a session, for WM_SetParentParameter. */
typedef struct WMParentParam {
    void *gameInfo;                /* 0x00 */
    u16 gameInfoLength;            /* 0x04 up to 0x70 */
    u16 unused06;
    u32 ggid;                      /* 0x08 tells games apart */
    u16 tgid;                      /* 0x0C tells sessions of one system apart */
    u16 entryFlag;                 /* 0x0E children can join */
    u16 maxEntry;                  /* 0x10 number of children */
    u16 multiBootFlag;             /* 0x12 download play */
    u16 keySharingFlag;            /* 0x14 */
    u16 continuousFlag;            /* 0x16 */
    u16 beaconPeriod;              /* 0x18 10 to 1000 ms */
    u8 unused1a[0x18];
    u16 channel;                   /* 0x32 1 to 14 */
    u8 unused34[0x0C];
} WMParentParam;
NITRO_FIELD(WMParentParam, beaconPeriod, 0x18);
NITRO_FIELD(WMParentParam, channel, 0x32);

/* ---- NitroSDK mb: download play ---- */

#define MB_CHILDREN 15

/* The wireless session under a download. */
typedef struct MBCommParam {
    WMParentParam parent;          /* 0x000 */
    u8 unused040[0x4C0];
    u16 sendSize;                  /* 0x500 bytes the parent sends at a time */
    u16 receiveSize;               /* 0x502 bytes from each child */
    u8 unused504[4];
    void (*callback)();            /* 0x508 for the wireless manager */
    u8 mpBusy;                     /* 0x50C a message is on its way */
    u8 started;                    /* 0x50D */
    u8 unused50e[0x18];
    u16 endRequested;              /* 0x526 */
    u16 mpStarted;                 /* 0x528 */
    u16 children;                  /* 0x52A bit per connected child */
    u8 unused52c[0x1C];
    u16 currentTgid;               /* 0x548 */
} MBCommParam;
NITRO_FIELD(MBCommParam, callback, 0x508);
NITRO_FIELD(MBCommParam, currentTgid, 0x548);

/* A child's owner: colour, name. */
typedef struct MBUserInfo {
    u8 data[22];
} MBUserInfo;

/* State of the parent; starts with the buffer it sends from. */
typedef struct MBParentWork {
    u8 sendBuffer[0x1320];         /* 0x0000 */
    BOOL startedFromIdle;          /* 0x1320 MB_StartParentFromIdle */
    u8 unused1324[0x1C];
    MBUserInfo childUsers[MB_CHILDREN]; /* 0x1340 */
    u8 unused148a[0x5A];
    void (*stateCallback)();       /* 0x14E4 */
    s32 childStates[MB_CHILDREN];  /* 0x14E8 */
    u8 unused1524[0x24E];
    MBUserInfo childUserCopy;      /* 0x1772 */
} MBParentWork;
NITRO_FIELD(MBParentWork, stateCallback, 0x14E4);
NITRO_FIELD(MBParentWork, childUserCopy, 0x1772);

/* gMBWork */
typedef struct MBWork {
    u16 dmaChannel;                /* 0x00 */
    void *buffer;                  /* 0x04 for the wireless manager */
    MBCommParam *param;            /* 0x08 */
    MBParentWork *parent;          /* 0x0C also gMBParentWork */
    u8 unused10[0x16];
    u16 maxScanTime;               /* 0x26 */
} MBWork;
NITRO_FIELD(MBWork, maxScanTime, 0x26);

/* ---- C runtime ---- */

/* gExitWork */
typedef struct ExitWork {
    void (*closeConsole)(void);    /* 0x00 */
    void (*closeFiles)(void);      /* 0x04 */
    volatile s32 functionCount;    /* 0x08 of the atexit functions */
    BOOL aborting;                 /* 0x0C abort() was called */
} ExitWork;

/* The C library's locks, for the threads that share it; each has an owner and a
 * count, so that the owner can take it again. */
enum CriticalRegion { REGION_ATEXIT = 0, REGION_FILES = 3, REGION_SIGNAL = 7, CRITICAL_REGIONS = 9 };

enum { STDIO_UNBUFFERED, STDIO_LINE_BUFFERED, STDIO_FULLY_BUFFERED };
enum { STDIO_CLOSED, STDIO_DISK_FILE, STDIO_CONSOLE };
enum { STDIO_IDLE, STDIO_WRITING, STDIO_READING, STDIO_REREADING };
#define STDIO_WRITE 2              /* a bit of mode.access */

/* FILE */
typedef struct StdioFile {
    u32 handle;                    /* 0x00 */
    struct {                       /* 0x04 */
        unsigned int openMode : 2;
        unsigned int access : 3;   /* STDIO_READ, STDIO_WRITE, STDIO_APPEND */
        unsigned int buffering : 2; /* STDIO_UNBUFFERED ... */
        unsigned int kind : 3;     /* STDIO_CLOSED ... */
        unsigned int orientation : 2; /* 0 open, 1 bytes, 2 wide characters */
        unsigned int binary : 1;
    } mode;
    struct {                       /* 0x08 */
        unsigned int phase : 3;    /* STDIO_IDLE ..., 3 and up: ungetc was used */
        unsigned int ownsBuffer : 1;
        unsigned int unused : 28;  /* keeps atEnd in the next word for every compiler */
        unsigned char atEnd;       /* 0x0C */
        unsigned char error;       /* 0x0D */
    } state;
    u8 unused10[8];
    u32 position;                  /* 0x18 */
    u8 *buffer;                    /* 0x1C */
    u32 bufferSize;                /* 0x20 */
    u8 *bufferPosition;            /* 0x24 */
    u32 bufferLength;              /* 0x28 */
    u32 bufferAlignment;           /* 0x2C */
    u32 unk30;                     /* 0x30 */
    u32 bufferFilePosition;        /* 0x34 file position of the buffer */
} StdioFile;
NITRO_FIELD(StdioFile, bufferAlignment, 0x2C);

/* ---- C++ runtime: exceptions ---- */

/* What a catch block gets; it is in the frame of the function with the catch. */
typedef struct CatchInfo {
    void *object;                  /* 0x00 the thrown object */
    void *type;                    /* 0x04 its type name */
    void *destructor;              /* 0x08 */
    void *caught;                  /* 0x0C what the catch variable refers to */
    void *caughtPointer;           /* 0x10 a thrown pointer, adjusted to the type */
    void *specification;           /* 0x14 the action of a throw() list that was broken */
} CatchInfo;

/* An exception on its way up, and the stack frame it has reached. */
typedef struct ThrowState {
    void *type;                    /* 0x00 NULL to throw the caught one again */
    void *object;                  /* 0x04 */
    void *destructor;              /* 0x08 */
    CatchInfo *rethrown;           /* 0x0C */
    void *address;                 /* 0x10 where it was thrown */
    u8 *stackPointer;              /* 0x14 */
    u8 *frame;                     /* 0x18 base of the variables */
    union {                        /* 0x1C copied as one block */
        u32 words[21];
        struct {
            u32 registers[16];     /* 0x1C */
            u32 unused5c;
            u32 frameSize;         /* 0x60 */
            u32 alignment;         /* 0x64 second number of the record, not used */
            u16 savedRegisters;    /* 0x68 bit per register on the stack */
            u8 savesArguments;     /* 0x6A r0 to r3 are on the stack too */
            u8 hasFramePointer;    /* 0x6B */
            u8 framePointerIsR7;   /* 0x6C instead of r11 */
        };
    };
} ThrowState;
NITRO_FIELD(ThrowState, frameSize, 0x60);
NITRO_SIZE(ThrowState, 0x70);

/* Where a function's exception data is: for every range of its code a chain of
 * actions, which destroy its variables and name its catch blocks. */
typedef struct UnwindInfo {
    u8 *function;                  /* 0x00 start of the function */
    u8 *record;                    /* 0x04 NULL: it has none */
    u8 *action;                    /* 0x08 the next action, NULL: none left */
    struct ExceptionTableEntry *table; /* 0x0C the program's exception table */
    struct ExceptionTableEntry *tableEnd; /* 0x10 */
    u32 unused14;
} UnwindInfo;

/* One function in the exception table, sorted by address. */
typedef struct ExceptionTableEntry {
    u8 *start;                     /* 0x00 */
    u32 size;                      /* 0x04 bit 0: the record is in the next field itself */
    u8 *record;                    /* 0x08 */
} ExceptionTableEntry;

/* Walks through the actions of the functions up the stack. */
typedef struct ActionIterator {
    UnwindInfo info;               /* 0x00 */
    ThrowState state;              /* 0x18 */
} ActionIterator;

/* Low five bits of an action's first byte. Bits 5 and 6: an operand is a
 * register, not an offset in the frame; bit 7: last one of the function. */
enum UnwindAction {
    ACTION_NONE, ACTION_BRANCH, ACTION_DESTROY_LOCAL, ACTION_DESTROY_LOCAL_IF,
    ACTION_DESTROY_POINTER, ACTION_DESTROY_ARRAY, ACTION_DESTROY_BASE, ACTION_DESTROY_MEMBER,
    ACTION_DESTROY_MEMBER_IF, ACTION_DESTROY_MEMBER_ARRAY, ACTION_DELETE, ACTION_DELETE_IF,
    ACTION_CATCH, ACTION_ACTIVE_CATCH, ACTION_TERMINATE, ACTION_SPECIFICATION,
    ACTION_CALL_WITH_ADDRESS, ACTION_CALL_WITH_MEMBER, ACTION_DESTROY_PARTIAL_ARRAY, ACTION_SKIP,
    ACTION_NOT_FOUND = 255
};

/* The numbers an action has after its first byte, in the order of their place
 * on the stack of the two functions that read actions. "Offsets" are from the
 * frame base and can be negative. Most are followed by the function to call. */
typedef struct UnwindOperands {
    struct { u32 value; } skip;
    struct { u32 array, length, size; } partialArray; /* length in bytes */
    struct { u32 pointer, argument, offset, argumentOffset; } callWithMember;
    struct { u32 pointer, offset, addend, address; } callWithAddress;
    struct { u32 count, handler, catchInfo; } specification; /* count type names follow */
    struct { u32 catchInfo; } activeCatch;
    struct { u32 handler, catchInfo; } catchBlock; /* after the type name's address */
    struct { u32 condition, pointer; } deleteIf;
    struct { u32 pointer; } deletePointer;
    struct { u32 pointer, offset, count, size; } memberArray;
    struct { u32 condition, pointer, offset; } memberIf;
    struct { u32 pointer, offset; } member;
    struct { u32 pointer, offset; } base;
    struct { u32 offset, count, size; } array;
    struct { u32 pointer; } pointer;
    struct { u32 condition, offset; } localIf;
    struct { u32 offset; } local;
} UnwindOperands;

/* The number in four bytes that need not be aligned. */
#define UNALIGNED_WORD(p) ((u32)(p)[0] | ((u32)(p)[1] << 8) | ((u32)(p)[2] << 16) | ((u32)(p)[3] << 24))

#endif
