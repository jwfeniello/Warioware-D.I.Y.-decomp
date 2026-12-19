/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MIi_CpuClearFast target_02095568
#define gGameApp target_021a2cd4
#define G3X_Init target_020914a4
#define G3X_InitTable target_02091698
#define OS_EnableIrqMask target_0209281c
#define GX_SetBankForSubBGExtPltt target_02090af0
#define GX_SetBankForSubOBJExtPltt target_02090b70
#define OS_SetIrqFunction target_0209264c
#define RunSceneLoop target_02027d34
#define FS_TryLoadTable target_02099220
#define gMainHeap target_020c88a0
#define OS_InitTick target_02094564
#define OS_InitAlarm target_02094790
#define FX_Init target_0208fbc0
#define GX_Init target_0208fbc4
#define GX_DispOff target_0208fd44
#define TP_Init target_0209a95c
#define RTC_Init target_0209c4ac
#define HandleVBlankIrq target_02001114
#define HandleIrq2000 target_02001140
#define GX_VBlankIntr target_0208fd10
#define GX_DisableBankForLCDC target_02090e70
#define G3X_InitMtxStack target_020915d8
#define InitializeBackgrounds target_02000ef0
#define OS_WaitVBlankIntr target_02094be8
#define GX_DispOn target_0208fd80
#define FS_Init target_02098a70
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
#define G3X_SetClearColor target_02091670
#define ShutdownGameSystems target_02027ed0
#define FreeHeapLocked target_0200274c
#define CheckMainHeap target_0200283c
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

/* The application object CGameApp (GameApp in wwdiy/scene_manager.h) as its
 * vtable; slot 2 is InitGameStartup. */
struct AppMethods {
    void (**table)(AppMethods *);
};
#define APP_SLOT_START 2

extern "C" {
extern AppMethods gGameApp;
extern u8 gMainHeap[];
void OS_InitTick(), OS_InitAlarm(), FX_Init(), GX_Init(), GX_DispOff(), G3X_Init(),
    G3X_InitTable(), TP_Init(), RTC_Init(), HandleVBlankIrq(), HandleIrq2000(),
    GX_VBlankIntr(), GX_DisableBankForLCDC(), G3X_InitMtxStack(), InitializeBackgrounds(),
    OS_WaitVBlankIntr(), GX_DispOn();
void OS_EnableIrqMask(int), FS_Init(int dma), GX_SetBankForLCDC(int),
    GX_SetBankForBG(int), GX_SetBankForOBJ(int), GX_SetBankForBGExtPltt(int),
    GX_SetBankForOBJExtPltt(int), GX_SetBankForTex(int), GX_SetBankForTexPltt(int),
    GX_SetBankForSubBG(int), GX_SetBankForSubOBJ(int), GX_SetBankForSubBGExtPltt(int),
    GX_SetBankForSubOBJExtPltt(int), CARD_SetThreadPriority(int);
void OS_SetIrqFunction(int irqs, void (*)()), MIi_CpuClearFast(int value, u32 address, int bytes),
    /* (colour, alpha, depth, polygon ID, fog) of the 3D clear plane */
    G3X_SetClearColor(int, int, int, int, int), RunSceneLoop(AppMethods *),
    ShutdownGameSystems(AppMethods *), FreeHeapLocked(int), CheckMainHeap(u8 *);
/* Loads the cartridge's file tables into memory: returns the bytes needed. */
int FS_TryLoadTable(int memory, int bytes);
int AllocWithFlags(int bytes, int flags);
}

/* Registers written directly. */
#define REG32(address) (*(volatile u32 *)(address))
#define REG16(address) (*(volatile u16 *)(address))
#define REG_DISPCNT_MAIN REG32(0x4000000u)
#define REG_DISPCNT_SUB REG32(0x4001000u)
#define DISPCNT_DISPLAY_ON 0x10000
/* Sprite characters: 1D mapping (bit 4) with 128 KB (bits 20-21). */
#define DISPCNT_OBJ_MAPPING 0x300010
#define DISPCNT_OBJ_1D 0x10
#define DISPCNT_OBJ_128K 0x200000
#define REG_IME REG16(0x4000208u)
#define REG_DISP3DCNT REG16(0x4000060u)
#define DISP3D_ERROR_FLAGS 0x3000  /* written as 0 to leave them alone */
#define DISP3D_HIGHLIGHT 2
#define DISP3D_ALPHA_BLEND 8
#define DISP3D_ANTI_ALIAS 16
#define REG_SWAP_BUFFERS REG32(0x4000540u)
#define CLEAR_DEPTH_FAR 0x7fff

#define IRQ_VBLANK 1
#define IRQ_CARTRIDGE 0x2000
#define FILE_SYSTEM_DMA 2
#define CARD_THREAD_PRIORITY 17
#define VRAM_ALL_BANKS 511         /* A-I */
#define LCDC_VRAM 0x6800000
#define LCDC_VRAM_BYTES 0xa4000
#define OAM_HIDDEN 192             /* an OBJ at y 192, below the screen */
#define OAM_BYTES 1024
#define PALETTE_BYTES 1024
#define MAIN_PALETTES 0x5000000
#define SUB_PALETTES 0x5000400
#define MAIN_OAM 0x7000000
#define SUB_OAM 0x7000400

/* main: sets up the hardware and the SDK libraries, then runs the game.
 * The displays are off until the end; VRAM, palettes and OAM are cleared;
 * the VRAM banks go A main BG, B main OBJ, C sub BG, D sub OBJ, G and F the
 * main, H and I the sub extended palettes; the main engine draws on the
 * bottom screen. The file tables are kept in heap memory. RunSceneLoop
 * never returns, so the clean-up after it does not run. */
extern "C" void main_02000c50_usa_NitroMain() {
    OS_InitTick();
    OS_InitAlarm();
    FX_Init();
    GX_Init();
    GX_DispOff();
    REG_DISPCNT_SUB &= ~DISPCNT_DISPLAY_ON;
    G3X_Init();
    G3X_InitTable();
    TP_Init();
    RTC_Init(); /* the real-time clock */
    OS_SetIrqFunction(IRQ_VBLANK, HandleVBlankIrq);
    OS_EnableIrqMask(IRQ_VBLANK);
    OS_SetIrqFunction(IRQ_CARTRIDGE, HandleIrq2000);
    OS_EnableIrqMask(IRQ_CARTRIDGE);
    REG_IME; /* OS_EnableIrq: read, then set */
    REG_IME = 1;
    GX_VBlankIntr();
    FS_Init(FILE_SYSTEM_DMA);
    int tableBytes = FS_TryLoadTable(0, 0);
    int fileTables = AllocWithFlags(tableBytes, 0);
    FS_TryLoadTable(fileTables, tableBytes);
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, LCDC_VRAM, LCDC_VRAM_BYTES);
    GX_DisableBankForLCDC(); /* takes the banks back from the LCDC */
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_BYTES);
    MIi_CpuClearFast(0, MAIN_PALETTES, PALETTE_BYTES);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_BYTES);
    MIi_CpuClearFast(0, SUB_PALETTES, PALETTE_BYTES);
    G3X_Init();
    G3X_InitTable();
    G3X_InitMtxStack();
    GX_SetBankForBG(VRAM_BANK_A);
    GX_SetBankForOBJ(VRAM_BANK_B);
    GX_SetBankForBGExtPltt(VRAM_BANK_G);
    GX_SetBankForOBJExtPltt(VRAM_BANK_F);
    GX_SetBankForTex(0);
    GX_SetBankForTexPltt(0);
    REG_DISPCNT_MAIN =
        (REG_DISPCNT_MAIN & ~DISPCNT_OBJ_MAPPING) | DISPCNT_OBJ_1D | DISPCNT_OBJ_128K;
    GX_SetBankForSubBG(VRAM_BANK_C);
    GX_SetBankForSubOBJ(VRAM_BANK_D);
    GX_SetBankForSubBGExtPltt(0);
    GX_SetBankForSubOBJExtPltt(0);
    GX_SetBankForSubBGExtPltt(VRAM_BANK_H);
    GX_SetBankForSubOBJExtPltt(VRAM_BANK_I);
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~DISPCNT_OBJ_MAPPING) | DISPCNT_OBJ_1D | DISPCNT_OBJ_128K;
    REG_DISP3DCNT &= ~(DISP3D_ERROR_FLAGS | DISP3D_HIGHLIGHT);
    REG_DISP3DCNT = (REG_DISP3DCNT & ~DISP3D_ERROR_FLAGS) | DISP3D_ANTI_ALIAS;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~DISP3D_ERROR_FLAGS) | DISP3D_ALPHA_BLEND;
    G3X_SetClearColor(0, 0, CLEAR_DEPTH_FAR, 0, 0);
    REG_SWAP_BUFFERS = 0;
    REG16(REG_POWCNT1) &= ~POWCNT1_DISPLAY_SWAP;
    InitializeBackgrounds();
    OS_WaitVBlankIntr();
    GX_DispOn();
    REG_DISPCNT_SUB |= DISPCNT_DISPLAY_ON;
    CARD_SetThreadPriority(CARD_THREAD_PRIORITY);
    gGameApp.table[APP_SLOT_START](&gGameApp);
    RunSceneLoop(&gGameApp);
    ShutdownGameSystems(&gGameApp);
    if (fileTables)
        FreeHeapLocked(fileTables);
    CheckMainHeap(gMainHeap);
}
