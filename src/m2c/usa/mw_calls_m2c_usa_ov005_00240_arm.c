/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallCheckTransferRecordRequestTimeout ov005_021eaebc_usa_m2c
#define IsTransferReceiveModeActive ov005_021ea9f4_usa_m2c
#define SetGlobalStateAndChangeScene ov005_021ea7f0_usa_m2c
#define RequestSceneMode target_02002298
#define CheckTransferRecordRequestTimeout target_021eaec8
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


 RequestSceneMode();
 CheckTransferRecordRequestTimeout();
extern s32 target_020c0b78;

void CallCheckTransferRecordRequestTimeout(void) {
    CheckTransferRecordRequestTimeout();
}

s32 IsTransferReceiveModeActive(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x25F5) != 0) && (M2C_FIELD(arg0, s32 *, 0x25E4) == 2) && (M2C_FIELD(arg0, s32 *, 0x25EC) == 1)) {
        return 1;
    }
    return 0;
}

void SetGlobalStateAndChangeScene(void *arg0) {
    target_020c0b78 = 2;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 8);
}

