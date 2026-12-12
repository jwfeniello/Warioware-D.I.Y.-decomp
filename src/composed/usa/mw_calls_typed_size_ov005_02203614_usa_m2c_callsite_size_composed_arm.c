/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTransferDeviceAndDisplay ov005_02203614_usa_m2c_callsite_size_composed
#define OS_WaitVBlankIntr target_02094be8
#define GetTransferContext_020263b8 target_020263b8
#define GX_VBlankIntr target_0208fd10
#define EnableIrq target_02094b58
#define PM_SetLCDPower target_0209c234
#define EnableInterrupts_021ea1ec target_021ea1ec
#define SetSceneDirtyFlag target_020022b0_a2
#define ApplyDisplaySettings target_02003e9c_a2
#define Call_InitSaveWorkerSession target_020263d8_a5
#define InitWideStringNameEntry target_02020b98
#define DoNothing_0200283c target_0200283c
#define InitDeviceOnce target_02005a70
#define StopCameraIfActive target_02005ab4
#define InitSoundStreamHeapAndThread target_02005cb4
#define ShutdownSoundSystem_02005d5c target_02005d5c
#define GX_DispOn target_0208fd80
#define InitializeUoreSettings target_021e0bbc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK * GetTransferContext_020263b8();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_020ca010;
extern s32 target_020c88a0;
s32 GX_VBlankIntr();
s32 EnableIrq();
s32 OS_WaitVBlankIntr();
s32 PM_SetLCDPower();
u16 EnableInterrupts_021ea1ec();
void  SetSceneDirtyFlag();
void  ApplyDisplaySettings();
void  Call_InitSaveWorkerSession();
void * InitWideStringNameEntry();
void DoNothing_0200283c();
void InitDeviceOnce();
void StopCameraIfActive();
void InitSoundStreamHeapAndThread();
void ShutdownSoundSystem_02005d5c();
void GX_DispOn();
void InitializeUoreSettings();

void InitTransferDeviceAndDisplay(void *arg0) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[108];
    } frame;
    s32 outgoing_0;

    s32 *temp_r4;

    temp_r4 = GetTransferContext_020263b8();
    StopCameraIfActive(&target_020c97d8);
    ShutdownSoundSystem_02005d5c(&target_020ca010);
    OS_WaitVBlankIntr();
    DoNothing_0200283c(&target_020c88a0);
    InitWideStringNameEntry(&frame.sp4);
    InitializeUoreSettings(&frame.sp4);
    outgoing_0 = 0;
    Call_InitSaveWorkerSession(temp_r4, (s32) &frame.sp4, 1, 0, outgoing_0);
    GX_VBlankIntr(1);
    EnableInterrupts_021ea1ec();
    EnableIrq();
    InitDeviceOnce(&target_020c97d8);
    InitSoundStreamHeapAndThread(&target_020ca010);
    M2C_FIELD(&target_020c94f4, s32 *, 0xC) = 0x10;
    M2C_FIELD(&target_020c94f4, s32 *, 0x134) = 0x10;
    ApplyDisplaySettings((s32) &target_020c94f4, 0x10);
    do {

    } while (PM_SetLCDPower(1) == 0);
    OS_WaitVBlankIntr();
    GX_DispOn();
    *(s32 *)0x04001000 |= 0x10000;
    SetSceneDirtyFlag(M2C_FIELD(arg0, void **, 0x10), 0x04001000);
}

