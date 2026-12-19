/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32 target_02095568
#define gGameApp target_021a2cd4
#define G3X_Init target_020914a4
#define G3X_InitTable target_02091698
#define EnableIrqMask target_0209281c
#define GX_SetBankForSubBGExtPltt target_02090af0
#define GX_SetBankForSubOBJExtPltt target_02090b70
#define OS_SetIrqFunction target_0209264c
#define InitArenaHeap target_02099220
#define OS_InitTick target_02094564
#define OS_InitAlarm target_02094790
#define DoNothing_0208fbc0 target_0208fbc0
#define GX_Init target_0208fbc4
#define GX_DispOff target_0208fd44
#define TP_Init target_0209a95c
#define InitPxiSubsystemOnce target_0209c4ac
#define HandleVBlankIrq target_02001114
#define HandleIrq2000 target_02001140
#define GX_VBlankIntr target_0208fd10
#define ClearIrqFlag_021d45a0 target_02090e70
#define G3X_InitMtxStack target_020915d8
#define InitializeBackgrounds target_02000ef0
#define OS_WaitVBlankIntr target_02094be8
#define GX_DispOn target_0208fd80
#define InitFileSystemOnce target_02098a70
#define GX_SetBankForLCDC target_020909b8
#define GX_SetBankForBG target_0208ff8c
#define GX_SetBankForOBJ target_0209021c
#define GX_SetBankForBGExtPltt target_0209036c
#define GX_SetBankForOBJExtPltt target_0209046c
#define GX_SetBankForTex target_02090518
#define GX_SetBankForTexPltt target_020906f0
#define GX_SetBankForSubBG target_020909d8
#define GX_SetBankForSubOBJ target_02090a80
#define CARD_SetThreadPriority target_0209d428
#define SetCaptureControl target_02091670
#define RunSceneLoop target_02027d34
#define ShutdownGameSystems target_02027ed0
#define FreeHeapLocked target_0200274c
#define DoNothing_0200283c target_0200283c
#define AllocWithFlags target_02002730
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Game {
    void (**table)(Game *);
};

extern "C" {
extern Game gGameApp;
extern u8 target_020c88a0[];
void OS_InitTick(), OS_InitAlarm(), DoNothing_0208fbc0(), GX_Init(), GX_DispOff(), G3X_Init(),
    G3X_InitTable(), TP_Init(), InitPxiSubsystemOnce(), HandleVBlankIrq(), HandleIrq2000(),
    GX_VBlankIntr(), ClearIrqFlag_021d45a0(), G3X_InitMtxStack(), InitializeBackgrounds(),
    OS_WaitVBlankIntr(), GX_DispOn();
void EnableIrqMask(int), InitFileSystemOnce(int), GX_SetBankForLCDC(int), GX_SetBankForBG(int),
    GX_SetBankForOBJ(int), GX_SetBankForBGExtPltt(int), GX_SetBankForOBJExtPltt(int),
    GX_SetBankForTex(int), GX_SetBankForTexPltt(int), GX_SetBankForSubBG(int),
    GX_SetBankForSubOBJ(int), GX_SetBankForSubBGExtPltt(int), GX_SetBankForSubOBJExtPltt(int),
    CARD_SetThreadPriority(int);
void OS_SetIrqFunction(int, void (*)()), MemFill32(int, u32, int),
    SetCaptureControl(int, int, int, int, int), RunSceneLoop(Game *), ShutdownGameSystems(Game *),
    FreeHeapLocked(int), DoNothing_0200283c(u8 *);
int InitArenaHeap(int, int), AllocWithFlags(int, int);
}

extern "C" void main_02000c50_usa_NitroMain() {
    OS_InitTick();
    OS_InitAlarm();
    DoNothing_0208fbc0();
    GX_Init();
    GX_DispOff();
    (*(volatile u32 *)0x4001000u) &= ~0x10000;
    G3X_Init();
    G3X_InitTable();
    TP_Init();
    InitPxiSubsystemOnce();
    OS_SetIrqFunction(1, HandleVBlankIrq);
    EnableIrqMask(1);
    OS_SetIrqFunction(8192, HandleIrq2000);
    EnableIrqMask(8192);
    (*(volatile u16 *)0x4000208u);
    (*(volatile u16 *)0x4000208u) = 1;
    GX_VBlankIntr();
    InitFileSystemOnce(2);
    int previous = InitArenaHeap(0, 0);
    int heap = AllocWithFlags(previous, 0);
    InitArenaHeap(heap, previous);
    GX_SetBankForLCDC(511);
    MemFill32(0, 0x6800000, 0xa4000);
    ClearIrqFlag_021d45a0();
    MemFill32(192, 117440512, 1024);
    MemFill32(0, 83886080, 1024);
    MemFill32(192, 117441536, 1024);
    MemFill32(0, 83887104, 1024);
    G3X_Init();
    G3X_InitTable();
    G3X_InitMtxStack();
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetBankForBGExtPltt(64);
    GX_SetBankForOBJExtPltt(32);
    GX_SetBankForTex(0);
    GX_SetBankForTexPltt(0);
    (*(volatile u32 *)0x4000000u) = ((*(volatile u32 *)0x4000000u) & 0xffcfffef) | 0x10 | 0x200000;
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0);
    GX_SetBankForSubOBJExtPltt(0);
    GX_SetBankForSubBGExtPltt(128);
    GX_SetBankForSubOBJExtPltt(256);
    (*(volatile u32 *)0x4001000u) = ((*(volatile u32 *)0x4001000u) & 0xffcfffef) | 0x10 | 0x200000;
    (*(volatile u16 *)0x4000060u) &= ~0x3002;
    (*(volatile u16 *)0x4000060u) = ((*(volatile u16 *)0x4000060u) & ~0x3000) | 16;
    (*(volatile u16 *)0x4000060u) = ((*(volatile u16 *)0x4000060u) & ~0x3000) | 8;
    SetCaptureControl(0, 0, 0x7fff, 0, 0);
    (*(volatile u32 *)0x4000540u) = 0;
    (*(volatile u16 *)0x4000304u) &= ~0x8000;
    InitializeBackgrounds();
    OS_WaitVBlankIntr();
    GX_DispOn();
    (*(volatile u32 *)0x4001000u) |= 0x10000;
    CARD_SetThreadPriority(17);
    gGameApp.table[2](&gGameApp);
    RunSceneLoop(&gGameApp);
    ShutdownGameSystems(&gGameApp);
    if (heap)
        FreeHeapLocked(heap);
    DoNothing_0200283c(target_020c88a0);
}