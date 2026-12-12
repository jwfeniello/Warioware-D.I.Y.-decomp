/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockMutex_021d4a04 main_0209633c_usa_m2c
#define InitSoundSystemOnce main_020962f0_usa_m2c
#define SendSoundCommand17 main_020961f4_usa_m2c
#define LockMutex_021d4a04 main_02096328_usa_m2c
#define SendSoundCommand20_02096120 main_02096120_usa_m2c
#define SendSoundCommand12 main_02095fd4_usa_m2c
#define SendSoundCommand16 main_0209628c_usa_m2c
#define SendSoundCommand7 main_02096264_usa_m2c
#define SendSoundCommand25 main_02096214_usa_m2c
#define SendSoundCommand6 main_0209623c_usa_m2c
#define SendWirelessCommand12 main_020960a0_usa_m2c
#define ClearQuad_02093bcc target_02093bcc
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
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


 ClearQuad_02093bcc();
 OS_LockMutex();
 OS_UnlockMutex();
 target_020962ac();
 target_02096350();
 target_02096a60();
extern M2C_UNK target_021d4a04;
extern s32 target_021d4a00;
s32 target_02096ab0();

void UnlockMutex_021d4a04(void) {
    OS_UnlockMutex(&target_021d4a04);
}

void InitSoundSystemOnce(void) {
    if (target_021d4a00 != 0) {
        return;
    }
    target_021d4a00 = 1;
    ClearQuad_02093bcc(&target_021d4a04);
    target_02096350();
    target_02096a60();
}

void SendSoundCommand17(s32 arg0) {
    target_020962ac(0x17, arg0, 0, 0U, 0);
}

void LockMutex_021d4a04(void) {
    OS_LockMutex(&target_021d4a04);
}

void SendSoundCommand20_02096120(s32 arg0, s32 arg1, u32 arg2) {
    target_020962ac(0x14, arg0, arg1, arg2, 0);
}

void SendSoundCommand12(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    target_020962ac(0xC, arg0, arg1, arg2, arg3);
}

void SendSoundCommand16(s32 arg0) {
    target_020962ac(0x16, arg0, 0, 0U, 0);
}

void SendSoundCommand7(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    target_020962ac(7, arg0 | (arg4 << 0x18), arg1, arg2, arg3);
}

void SendSoundCommand25(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    target_020962ac(0x19, arg0, arg1, arg2, arg3);
}

void SendSoundCommand6(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    target_020962ac(6, arg0, arg1, arg2, arg3);
}

void SendWirelessCommand12(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    target_020962ac(0x12, arg0, arg1, arg2, target_02096ab0(arg0, arg3, arg4));
}

