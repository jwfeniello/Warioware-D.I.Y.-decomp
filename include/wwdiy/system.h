/* The core engine objects of the main binary, 0x02000000-0x02008000: the
 * task base and pointer vectors of the update lists, the scene manager
 * (the stack of scene modes), the DMA queue, the display settings block
 * (gScreens seen whole), the NAND save chip driver of the game card and
 * the backup device that serialises its use, the touch history, the sound
 * system and the effects of its sound stream, and the palette buffers.
 * Field notes: docs/engine.md (the scratch notes of the core pass until
 * then).
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. SYSTEM_FIELD checks each named field's offset
 * when a source includes this header. C and C++ compatible, plain C types
 * only, no other includes. Names of globals that the symbol files do not
 * name yet are proposals (see the renames of the core pass). */
#ifndef WWDIY_SYSTEM_H
#define WWDIY_SYSTEM_H

#define SYSTEM_CAT2(a, b) a##b
#define SYSTEM_CAT(a, b) SYSTEM_CAT2(a, b)
#define SYSTEM_FIELD(type, field, offset) \
    typedef char SYSTEM_CAT(system_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define SYSTEM_CHECK(condition) \
    typedef char SYSTEM_CAT(system_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Tasks and pointer vectors -----------------------------------------
 * The base class of the scene manager and of the objects kept in the update
 * lists (ConstructTask, 0x0200138c, vtable gTaskVtable, builds
 * it). The update-list classes inherit it virtually: their code finds it
 * through the virtual base offset at vtable[-3] (TASK_OF). */
typedef struct Task {
    void *vtable;
    int unknown4;                  /* 0x04 0 at construction */
    int unknown8;                  /* 0x08 0 at construction */
    unsigned char unknownC;        /* 0x0C 0 at construction */
    unsigned char padD[3];
    int unknown10;                 /* 0x10 0 at construction */
    /* 0x14 while set the frame update does nothing (UpdateTask,
     * ComponentAdvanceAndUpdate). */
    unsigned char paused;
    /* 0x15 while set the draw calls are skipped (CallVirtualUpdateIfActive). */
    unsigned char hidden;
    unsigned char pad16[2];
    int time;                      /* 0x18 the sum of frameTime over the updates */
    int frameTime;                 /* 0x1C the time of the current frame, set by the update */
    int frames;                    /* 0x20 the number of updates */
} Task;
SYSTEM_FIELD(Task, paused, 0x14);
SYSTEM_FIELD(Task, hidden, 0x15);
SYSTEM_FIELD(Task, time, 0x18);
SYSTEM_FIELD(Task, frameTime, 0x1C);
SYSTEM_FIELD(Task, frames, 0x20);
SYSTEM_CHECK(sizeof(Task) == 0x24);

/* The Task of an object that inherits it virtually: the vtable's word -3
 * holds the offset of the virtual base. */
#define TASK_OF(object) \
    ((Task *)((unsigned char *)(object) + (*(int **)(object))[-3]))

/* A vector of pointers (the update lists, the scene widget lists): its
 * growth (GetPointerVectorCapacity) and erase (ErasePointerVectorItem) are
 * MSL std::vector code. */
typedef struct PointerVector {
    void **data;
    unsigned int size;
    unsigned int capacity;
} PointerVector;
SYSTEM_CHECK(sizeof(PointerVector) == 0xC);
/* The largest element count: a vector of more aborts with the message at
 * gVectorLengthErrorText. */
#define POINTER_VECTOR_MAX 0x3FFFFFFF

/* ---- The scene manager -------------------------------------------------
 * A Task that keeps a stack of scene modes (UpdateSceneStack, 0x020022d0;
 * constructor ConstructSceneManager, 0x020021d4, vtable gSceneManagerVtable).
 * Scenes get it as SceneBase.manager (wwdiy/scene.h). The scene objects
 * themselves are built by the factory (`factory`, slot 0, CreateScene at
 * 0x02026e10 switches on the mode).
 *
 * A request only sets a flag and the mode; UpdateSceneStack, once a frame,
 * acts on it before it updates the active scene:
 *   ReplaceSceneMode (0x02002288)       replace, nextMode
 *   RequestSceneMode (0x02002298)       push, keep = 0, nextMode
 *   ReturnToPreviousScene (0x020022b0)  pop
 *   ResetSceneStack (0x020022bc)       reset, rootMode (name is wrong)
 * `unwind` and `destination` are set by code outside this range. */
struct SceneObject;                /* the scene (C++ class with a vtable) */
struct SceneFactory;               /* C++ class: create(mode), left, suspended, resumed */
typedef struct SceneManager {
    Task task;                     /* 0x00; task.frameTime is passed to the scene's update */
    struct SceneObject *active;    /* 0x24 the scene on top; null between scenes */
    /* 0x28 the factory: slot 0 builds the scene of a mode, slots 1-3 are
     * told the mode of a scene that left, was suspended or came back. */
    struct SceneFactory *factory;
    /* 0x2C the suspended scenes below the active one, [0] at the bottom;
     * null for a scene that was deleted and is rebuilt when it comes back
     * (RequestSceneMode clears `keep`, so all of them in this game). */
    struct SceneObject *suspended[8];
    int modes[8];                  /* 0x4C the modes of the suspended scenes */
    int depth;                     /* 0x6C the number of suspended scenes */
    int nextMode;                  /* 0x70 the mode a replace or push builds */
    /* 0x74 the mode of the scene that left or was suspended last; screens
     * read it when they start to see where they came back from. */
    int previousMode;
    int rootMode;                  /* 0x78 the mode a reset builds */
    /* 0x7C handed to the scene the next pop brings back (its parameters at
     * +0x18) and cleared; the factory call copies them to a new scene too. */
    int parameters[8];
    int destination;               /* 0x9C unwind pops down to the scene of this mode */
    unsigned char replace;         /* 0xA0 */
    unsigned char push;            /* 0xA1 */
    unsigned char pop;             /* 0xA2 */
    unsigned char unwind;          /* 0xA3 pop several, down to `destination` */
    unsigned char reset;           /* 0xA4 leave all and build rootMode */
    unsigned char keep;            /* 0xA5 a push keeps the suspended scene alive */
    unsigned char padA6[2];
} SceneManager;
SYSTEM_FIELD(SceneManager, active, 0x24);
SYSTEM_FIELD(SceneManager, factory, 0x28);
SYSTEM_FIELD(SceneManager, suspended, 0x2C);
SYSTEM_FIELD(SceneManager, modes, 0x4C);
SYSTEM_FIELD(SceneManager, depth, 0x6C);
SYSTEM_FIELD(SceneManager, nextMode, 0x70);
SYSTEM_FIELD(SceneManager, previousMode, 0x74);
SYSTEM_FIELD(SceneManager, rootMode, 0x78);
SYSTEM_FIELD(SceneManager, parameters, 0x7C);
SYSTEM_FIELD(SceneManager, destination, 0x9C);
SYSTEM_FIELD(SceneManager, replace, 0xA0);
SYSTEM_FIELD(SceneManager, keep, 0xA5);
#define SCENE_STACK_DEPTH 8
#define SCENE_PARAMETERS 8
#define SCENE_NO_MODE (-1)         /* nextMode, previousMode, rootMode, destination at construction */

/* The part of every scene object the manager uses (a scene is a SceneBase,
 * wwdiy/scene.h). */
#define SCENE_OBJECT_MANAGER_OFFSET 0x10    /* SceneBase.manager */
#define SCENE_OBJECT_MODE_OFFSET 0x14       /* the mode it was built for */
#define SCENE_OBJECT_PARAMETERS_OFFSET 0x18 /* int[8] */

/* ---- The DMA queue -----------------------------------------------------
 * gDmaQueue (data_020c88a4): transfers queued during the frame
 * (QueueDmaCopy, QueueDmaFill (named QueueDmaFill) and
 * EnqueueDmaRequest) and run by ProcessDmaQueue. */
typedef struct DmaTarget {
    unsigned int address : 28;
    unsigned int channel : 2;      /* always 3 */
    unsigned int wide : 1;         /* 32-bit units; 16-bit when clear */
    unsigned int fill : 1;         /* fill with `value` instead of copying */
} DmaTarget;
typedef struct DmaCommand {
    unsigned int source;           /* 0x00 the source address, or the fill value */
    DmaTarget dest;                /* 0x04 */
    unsigned int size;             /* 0x08 bytes; 0 for an empty entry */
    void *owned;                   /* 0x0C a heap block freed after the copy, or null */
} DmaCommand;
SYSTEM_CHECK(sizeof(DmaCommand) == 0x10);
#define DMA_QUEUE_LENGTH 192
typedef struct DmaQueue {
    DmaCommand commands[DMA_QUEUE_LENGTH];
    unsigned int count;            /* 0xC00 cleared by ClearDmaQueue and ProcessDmaQueue */
} DmaQueue;
SYSTEM_FIELD(DmaQueue, count, 0xC00);
#define DMA_QUEUE_CHANNEL 3
#define DMA_WIDTH_16 16            /* width argument for 16-bit units (DMA_WIDTH_32 in canvas.h) */

/* ---- The display settings ----------------------------------------------
 * gScreens (data_020c94f4) as ApplyDisplaySettings (0x02003e9c) reads it:
 * the whole state of both display engines, written to the registers in
 * one go. wwdiy/scene.h views the same block as ScreenSettings[2] with a
 * stride of 0x128; here the main screen's part starts at 0x0C and the
 * sub screen's at 0x134, both a DisplayScreen, after the modes that only
 * one engine has. The names of the arguments follow the NitroSDK calls
 * the values are passed to (G2_SetBG0Control and so on). */
typedef struct DisplayBg01 {       /* BG0 and BG1: always text */
    int screenSize;
    int colorMode;
    int screenBase;
    int charBase;
} DisplayBg01;
typedef struct DisplayBg23 {       /* BG2 and BG3: the BG mode picks which size is used */
    int textSize;                  /* +0x00 */
    int affineSize;                /* +0x04 */
    int extendedSize;              /* +0x08 BG2 256x16-colour extended; BG3 bitmap */
    int colorMode;                 /* +0x0C text only */
    int screenBase;                /* +0x10 */
    int charBase;                  /* +0x14 */
} DisplayBg23;
typedef struct DisplayAffine {     /* G2_SetBG2Affine/BG3 arguments */
    int matrix[4];
    int centerX;
    int centerY;
    int x;
    int y;
} DisplayAffine;
typedef struct DisplayWindowPlanes {
    int layers;                    /* DISPCNT-style layer bits */
    unsigned char effect;          /* the colour effect is enabled in the window */
    unsigned char pad5[3];
} DisplayWindowPlanes;
typedef struct DisplayScreen {
    int brightness;                /* 0x00 master brightness, -16..16 */
    int layers;                    /* 0x04 the visible layers (DISPCNT bits 8-12) */
    DisplayBg01 bg01[2];           /* 0x08 */
    DisplayBg23 bg2;               /* 0x28 */
    DisplayBg23 bg3;               /* 0x40 */
    int priority[4];               /* 0x58 BG0-BG3 */
    DisplayAffine affine[2];       /* 0x68 BG2, BG3 */
    int scroll[4][2];              /* 0xA8 BG0-BG3 x, y */
    int windows[2][4];             /* 0xC8 left, top, right, bottom (SCREEN_WINDOW_*) */
    /* 0xE8 the layers inside window 0, window 1, the OBJ window and
     * outside all windows (WININ, WINOUT). */
    DisplayWindowPlanes planes[4];
    int windowEnable;              /* 0x108 DISPCNT bits 13-15 */
    int blendMode;                 /* 0x10C enum DisplayBlendMode */
    /* 0x110 the blend arguments: for DISPLAY_BLEND_ALPHA the two layer
     * masks and the two weights, for DISPLAY_BLEND_BRIGHTNESS the two
     * masks, two weights and the brightness. */
    int blend[5];
} DisplayScreen;
SYSTEM_FIELD(DisplayScreen, bg2, 0x28);
SYSTEM_FIELD(DisplayScreen, priority, 0x58);
SYSTEM_FIELD(DisplayScreen, affine, 0x68);
SYSTEM_FIELD(DisplayScreen, scroll, 0xA8);
SYSTEM_FIELD(DisplayScreen, windows, 0xC8);
SYSTEM_FIELD(DisplayScreen, planes, 0xE8);
SYSTEM_FIELD(DisplayScreen, windowEnable, 0x108);
SYSTEM_FIELD(DisplayScreen, blend, 0x110);
SYSTEM_CHECK(sizeof(DisplayScreen) == 0x124);
enum DisplayPlanes {
    DISPLAY_WINDOW0 = 0,
    DISPLAY_WINDOW1 = 1,
    DISPLAY_OBJ_WINDOW = 2,
    DISPLAY_OUTSIDE = 3
};
enum DisplayBlendMode {
    DISPLAY_BLEND_NONE = 0,        /* BLDCNT cleared */
    DISPLAY_BLEND_ALPHA = 1,       /* G2x_SetBlendAlpha_ (0x020913d4) */
    DISPLAY_BLEND_BRIGHTNESS = 2   /* G2x_SetBlendBrightnessExt_ (0x02091418) */
};
/* A DMA fill that RunPendingDmaFill (0x02004d94) runs on DMA channel 0. */
typedef struct DisplayFill {
    unsigned char pending;         /* +0x00 */
    unsigned char halfwords;       /* +0x01 16-bit fill; 32-bit when clear */
    unsigned char pad2[2];
    void *dest;                    /* +0x04 */
    unsigned int value;            /* +0x08 */
    unsigned int size;             /* +0x0C bytes */
} DisplayFill;
typedef struct DisplaySettings {
    int displayMode;               /* 0x000 main engine (GX_SetGraphicsMode) */
    int bgMode;                    /* 0x004 main engine BG mode 0-5 */
    int bg0Mode;                   /* 0x008 main BG0: 2D or 3D */
    DisplayScreen main;            /* 0x00C */
    int subBgMode;                 /* 0x130 sub engine BG mode 0-5 */
    DisplayScreen sub;             /* 0x134 */
    DisplayFill fill;              /* 0x258 */
} DisplaySettings;
SYSTEM_FIELD(DisplaySettings, main, 0x00C);
SYSTEM_FIELD(DisplaySettings, main.scroll, 0x0B4);
SYSTEM_FIELD(DisplaySettings, main.blendMode, 0x118);
SYSTEM_FIELD(DisplaySettings, subBgMode, 0x130);
SYSTEM_FIELD(DisplaySettings, sub, 0x134);
SYSTEM_FIELD(DisplaySettings, sub.blend, 0x244);
SYSTEM_FIELD(DisplaySettings, fill, 0x258);
SYSTEM_FIELD(DisplaySettings, fill.size, 0x264);
SYSTEM_CHECK(sizeof(DisplaySettings) == 0x268);

/* ---- The game card's NAND save chip ------------------------------------
 * WarioWare D.I.Y. saves to NAND memory on the game card. The driver at
 * 0x02002c04-0x02003acc sends the card commands through the card registers
 * and keeps its state in gCardNand (data_020c94a8, 0x4C bytes). */
#define CARD_REG_COMMAND ((volatile unsigned char *)0x040001A1) /* [0] AUXSPICNT high byte, [7..14] the command bytes */
#define CARD_CONTROL (*(volatile unsigned int *)0x040001A4)      /* ROMCTRL */
#define CARD_DATA (*(volatile unsigned int *)0x04100010)         /* the data port */
#define CARD_DATA_ADDRESS 0x04100010
#define CARD_CONTROL_BUSY 0x80000000u   /* set while a transfer runs */
#define CARD_CONTROL_READY 0x00800000u  /* a data word is ready */
#define CARD_CONTROL_START_READ 0xA1000000u  /* start, 512-byte block */
#define CARD_CONTROL_START_READ_DMA 0xA1800000u
#define CARD_CONTROL_START_WRITE 0xE1000004u /* start, write direction */
#define CARD_SECTOR_SIZE 0x200          /* bytes a read command returns */
#define CARD_PAGE_WORDS 128             /* words a command moves */
#define CARD_PAGE_SIZE 0x800            /* bytes a program command writes (4 x 512) */
/* Card commands, in the top byte of the first command word. */
#define CARD_CMD_PROGRAM_PAGE 0x81000000u
#define CARD_CMD_82 0x82000000u
#define CARD_CMD_84 0x84000000u
#define CARD_CMD_85 0x85000000u
#define CARD_CMD_8B 0x8B000000u         /* PollCardTransfer: ends an open read */
#define CARD_CMD_READ_ID 0x94000000u
#define CARD_CMD_SET_READ_ADDRESS 0xB2000000u
#define CARD_CMD_B5 0xB5000000u
#define CARD_CMD_READ_DATA 0xB7000000u
#define CARD_CMD_READ_STATUS 0xD6000000u
/* Bits of the status byte (CardReadStatusByte). */
#define CARD_STATUS_FAILED 0x01         /* probably: a program command retries while set */
#define CARD_STATUS_10 0x10
#define CARD_STATUS_READY 0x20          /* WaitCardReadStatus waits for it */
#define CARD_STATUS_ERROR 0x80
typedef struct CardNandState {
    /* 0x00 the end of the read-only area: header byte 0x94 (its halfword)
     * in 128 KB units (ReadCardHeaderMemoryInfo). */
    unsigned int romEnd;
    /* 0x04 the start of the save area: header halfword 0x96 in 128 KB
     * units; WriteCardData adds it to the offsets it is given. */
    unsigned int saveStart;
    unsigned int readAddress;      /* 0x08 the address of the open read (StartCardRead) */
    unsigned int unknownC;
    unsigned int id[4];            /* 0x10 words 6-9 of the 0x94 reply (ReadCardResponseWords) */
    /* 0x20 the chip size: 128 KB << header byte 0x14; CheckCardNandLayout
     * lowers it by 6 MB. */
    unsigned int capacity;
    unsigned int saveSize;         /* 0x24 capacity - saveStart */
    /* 0x28 the last error: 0 none, 1 bad arguments, 2 bad layout, 4 no ID
     * reply, 5 after a failed retry, 0x8x and 0x95 for the step that
     * failed. */
    int error;
    unsigned int statusBits;       /* 0x2C bits 2-3 of the last status byte */
    unsigned int status;           /* 0x30 the last status byte */
    unsigned int unknown34;
    /* 0x38 a count WriteCardData sends with command 0x85 (0x10 more
     * each page) and raises by 1-3 at a failure; 0-3 at some failures;
     * on success the address of the last page written. */
    int progress;
    int readOpen;                  /* 0x3C 1 while a read command is open */
    unsigned int romControl;       /* 0x40 header word 0x60 (ROMCTRL) & 0x7F7FFF */
    unsigned int commandFlags;     /* 0x44 romControl & 0x406000, or-ed into ROMCTRL */
    unsigned short timeout;        /* 0x48 20 */
    unsigned char pad4A[2];
} CardNandState;
SYSTEM_FIELD(CardNandState, readAddress, 0x08);
SYSTEM_FIELD(CardNandState, id, 0x10);
SYSTEM_FIELD(CardNandState, capacity, 0x20);
SYSTEM_FIELD(CardNandState, error, 0x28);
SYSTEM_FIELD(CardNandState, status, 0x30);
SYSTEM_FIELD(CardNandState, progress, 0x38);
SYSTEM_FIELD(CardNandState, readOpen, 0x3C);
SYSTEM_FIELD(CardNandState, commandFlags, 0x44);
SYSTEM_FIELD(CardNandState, timeout, 0x48);
SYSTEM_CHECK(sizeof(CardNandState) == 0x4C);
#define CARD_NAND_MIN_CAPACITY 0x08000000u  /* 128 MB */
#define CARD_NAND_RESERVED 0x600000u        /* taken off the end of the chip */

/* The DMA registers of channel n (DMAnSAD, DMAnDAD, DMAnCNT). */
typedef struct DmaRegisters {
    volatile unsigned int source;
    volatile unsigned int destination;
    volatile unsigned int control;
} DmaRegisters;
#define DMA_REGISTERS ((DmaRegisters *)0x040000B0)

/* ---- The backup device -------------------------------------------------
 * gBackupDevice (0x0219f920): the save-chip access of the game, used from
 * the main thread and from a worker thread (the Start*Thread functions at
 * 0x02006ec8-0x020074dc). The card bus lock (OS_LockCard) is taken around
 * each chip operation (AcquireDeviceLock) and the mutex around each whole
 * read or write. */
typedef struct BackupDevice {
    unsigned char pad0[0xC];
    /* 0x0C the worker thread (an OSThread); its id (0x78, thread + 0x6C)
     * is 0 until it is created. */
    unsigned char thread[0x6C];
    int threadId;                  /* 0x78 */
    unsigned char pad7C[0x10CC - 0x7C];
    int lockId;                    /* 0x10CC from OS_GetLockID (OS_GetLockID) */
    unsigned char ready;           /* 0x10D0 the card header was read; else every call fails */
    unsigned char busy;            /* 0x10D1 a worker request runs */
    unsigned char pad10D2[2];
    unsigned char mutex[0x18];     /* 0x10D4 an OSMutex */
} BackupDevice;
SYSTEM_FIELD(BackupDevice, thread, 0x0C);
SYSTEM_FIELD(BackupDevice, threadId, 0x78);
SYSTEM_FIELD(BackupDevice, lockId, 0x10CC);
SYSTEM_FIELD(BackupDevice, ready, 0x10D0);
SYSTEM_FIELD(BackupDevice, busy, 0x10D1);
SYSTEM_FIELD(BackupDevice, mutex, 0x10D4);
#define BACKUP_RETRIES 16
/* Below this priority (larger numbers are lower) the caller polls the card
 * lock with 5 ms sleeps instead of blocking. */
#define BACKUP_POLL_PRIORITY 19
#define BACKUP_SLEEP_MS 5
/* gCardSectorBuffer (data_0219f120): one program page, the bounce buffer
 * for transfers that do not start or end on a page. */
#define CARD_SECTOR_BUFFER_SIZE 0x800

/* ---- Touch input -------------------------------------------------------
 * The touch history (data_020c97d8, updated once a frame by
 * UpdateTouchSamples): a ring of the last 256 samples, or a recorded
 * sequence played back in its place (StartTouchPlayback). */
typedef struct TouchSample {       /* the SDK's TPData */
    unsigned short x;
    unsigned short y;
    unsigned short down;           /* 0x4 the pen touches */
    unsigned short invalid;        /* 0x6 bits 0 and 1: x and y are not measured; 3 while the pen is up */
} TouchSample;
#define TOUCH_HISTORY 256
typedef struct TouchInput {
    int newest;                    /* 0x000 the ring index of the newest sample */
    int newSamples;                /* 0x004 samples added this frame */
    TouchSample history[TOUCH_HISTORY]; /* 0x008 */
    TouchSample latest;            /* 0x808 the newest sample, filtered */
    unsigned char pressed;         /* 0x810 the pen went down this frame */
    unsigned char released;        /* 0x811 the pen went up this frame */
    unsigned char paused;          /* 0x812 while set UpdateTouchSamples does nothing */
    unsigned char sampling;        /* 0x813 the touch panel is being sampled */
    int playing;                   /* 0x814 1 while a recorded sequence plays */
    int untouchedFrames;           /* 0x818 frames since the last touch */
    TouchSample *playback;         /* 0x81C the recorded samples */
    int playbackPosition;          /* 0x820 */
    int playbackLength;            /* 0x824 */
    int samplesPerFrame;              /* 0x828 recorded samples played per frame */
} TouchInput;
SYSTEM_FIELD(TouchInput, history, 0x008);
SYSTEM_FIELD(TouchInput, latest, 0x808);
SYSTEM_FIELD(TouchInput, paused, 0x812);
SYSTEM_FIELD(TouchInput, playing, 0x814);
SYSTEM_FIELD(TouchInput, playback, 0x81C);
SYSTEM_FIELD(TouchInput, samplesPerFrame, 0x828);

/* ---- The sound system --------------------------------------------------
 * gSound (data_020ca010, built by InitSoundManager from a static
 * initialiser): the sound archive, its heaps, the background music handle
 * and the effect of the microphone sound stream. */
typedef struct SoundEffectState {  /* the argument of the stream effects */
    unsigned int counter;          /* +0x00 counts the stream callbacks */
    unsigned char level;           /* +0x04 0-127 */
    unsigned char pad5[3];
    short *samples;                /* +0x08 effect 0/5 work area, or the noise file */
    unsigned int *rate;            /* +0x0C a period setting; 0 or null for the default */
} SoundEffectState;
typedef struct SoundSystem {
    unsigned char heapArea[0xD4000];   /* 0x00000 the sound heap's memory */
    void *blocks[2];               /* 0xD4000 two 100 KB blocks (AllocateWorkBuffers) */
    unsigned char unknownD4008[0xD5000 - 0xD4008]; /* passed to ConstructStreamBuffer */
    unsigned char unknownD5000[0x28];
    int streamBuffer;              /* 0xD5028 address of the 4 KB stream buffer: the 32-byte aligned part of unknownD4008 */
    void *effectBuffer;            /* 0xD502C the effect work area or noise file */
    void *heap;                    /* 0xD5030 the sound heap on heapArea */
    void *heaps[2];                /* 0xD5034 heaps on blocks[] */
    unsigned char archive[0xD50D0 - 0xD503C]; /* 0xD503C NNS_SndArcInit's archive */
    unsigned char unknownD50D0;    /* 1 at construction */
    unsigned char unknownD50D1;    /* 1 at construction */
    unsigned char musicStarted;    /* 0xD50D2 StartScreenFadeOnce plays the music once */
    unsigned char fadingOut;       /* 0xD50D3 UpdateSoundVolumeFade lowers the volume */
    int volume;                    /* 0xD50D4 0-127, 4 a frame towards the target */
    int minVolume;                 /* 0xD50D8 the fade-out stops here */
    int restoredMasterVolume;              /* 127 at construction */
    unsigned char musicHandle[4];  /* 0xD50E0 an NNSSndHandle */
    unsigned char unknownD50E4;
    unsigned char padD50E5[3];
    SoundEffectState effect;       /* 0xD50E8 */
} SoundSystem;
SYSTEM_FIELD(SoundSystem, blocks, 0xD4000);
SYSTEM_FIELD(SoundSystem, unknownD5000, 0xD5000);
SYSTEM_FIELD(SoundSystem, streamBuffer, 0xD5028);
SYSTEM_FIELD(SoundSystem, heap, 0xD5030);
SYSTEM_FIELD(SoundSystem, heaps, 0xD5034);
SYSTEM_FIELD(SoundSystem, archive, 0xD503C);
SYSTEM_FIELD(SoundSystem, musicStarted, 0xD50D2);
SYSTEM_FIELD(SoundSystem, volume, 0xD50D4);
SYSTEM_FIELD(SoundSystem, musicHandle, 0xD50E0);
SYSTEM_FIELD(SoundSystem, effect, 0xD50E8);
SYSTEM_CHECK(sizeof(SoundSystem) == 0xD50F8);
#define SOUND_HEAP_SIZE 0xD4000
#define SOUND_BLOCK_SIZE 0x19000
#define SOUND_MAX_VOLUME 127
#define SOUND_FADE_STEP 4
/* Stream effects (the callback table gStreamEffects, SetStreamEffect). */
enum SoundEffect {
    SOUND_EFFECT_0 = 0,            /* 0x0200626c, 32 KB work area */
    SOUND_EFFECT_WAVE = 1,         /* 0x02006384 volume follows a triangle wave */
    SOUND_EFFECT_PULSE = 2,        /* 0x02006480 volume drops every other period */
    SOUND_EFFECT_NOISE = 3,        /* 0x020065ac mixes in /Sound/NoiseData1_32k.bin */
    SOUND_EFFECT_DISTORT = 4,      /* 0x02006688 gain, clipping and NoiseData2 */
    SOUND_EFFECT_5 = 5,            /* 0x0200681c, 32 KB work area */
    SOUND_EFFECT_COUNT = 6
};
#define SOUND_EFFECT_PERIOD 15     /* stream callbacks in a default period */
#define FX_ONE 0x1000              /* 1.0 in 20.12 fixed point */

/* ---- Palette buffers ---------------------------------------------------
 * The palettes (PaletteBuffer in wwdiy/scene.h, gPalettes) and the colour
 * helpers. A colour is BGR555. */
#define COLOR_MAX 31
#define COLOR_R(c) ((c) & 31)
#define COLOR_G(c) (((c) >> 5) & 31)
#define COLOR_B(c) (((c) >> 10) & 31)
#define PALETTE_COUNT 7            /* the palette buffer array of ConstructPaletteBuffers */
#define PALETTE_BYTES 0x200        /* 256 colours */

/* ---- Globals -----------------------------------------------------------
 * gTouchInput is named in the symbol files; the other names are
 * proposals. Some
 * elements are linked as symbols of their own, and the code that loads
 * their address directly keeps them so the relocations stay the same. */
#define gCardNand target_020c94a8         /* data_020c94a8 */
#define gCardNandId target_020c94b8       /* data_020c94b8, gCardNand.id */
#define gTouchInput target_020c97d8       /* data_020c97d8 */
#define gSound target_020ca010            /* data_020ca010 */
/* gCardSectorBuffer (data_0219f120) is declared by its users: the backup
 * code reaches it through member calls (Object_0219f120). */
#ifdef __cplusplus
extern "C" {
#endif
extern CardNandState gCardNand;
extern unsigned int gCardNandId[4];
extern TouchInput gTouchInput;
extern SoundSystem gSound;
#ifdef __cplusplus
}
#endif

#endif
