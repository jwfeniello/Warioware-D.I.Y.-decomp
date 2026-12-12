/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollOffsetsFromControl ov004_021e9858_usa_context
#define SetBgScrollFromControlPos ov004_021e97e8_usa_context
#define StartNewRecordScene ov004_021e9d7c_usa_context
#define SetBgScrollFromControlPosAlt ov004_021e9820_usa_context
#define ForwardSecondArg ov004_021e87f8_usa_context
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define RequestSceneMode target_02002298
#define SaveWidgetPositionAndReset target_0200ee98
#define LoadSaveRecordToBuffer target_0202be60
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
 SaveWidgetPositionAndReset();
 LoadSaveRecordToBuffer();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
extern s16 target_021a2b76;
extern s32 GetAbsoluteX();
extern s32 GetAbsoluteY();
extern s32 target_021a2c24;
extern s32 target_021b5d24;
extern u8 target_021a2b5d;

void SetScrollOffsetsFromControl(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - GetAbsoluteX((void *) arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - GetAbsoluteY((void *) arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xC4) = (s32) (0 - GetAbsoluteX((void *) arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = (s32) (0 - GetAbsoluteY((void *) arg1));
}

void SetBgScrollFromControlPos(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = (s32) (0 - GetAbsoluteX((void *) arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - GetAbsoluteY((void *) arg1));
}

void StartNewRecordScene(void *arg0) {
    target_021a2b5d = 8;
    M2C_FIELD(&target_021cad24, s32 **, 0xB2C) = &target_021b5d24;
    LoadSaveRecordToBuffer((s32) &target_021a2d24, &target_021b5d24, 0, 8U, (s32) target_021a2b76);
    target_021a2c24 = 4;
    RequestSceneMode(M2C_FIELD(arg0, void **, 0x10), 0xD);
}

void SetBgScrollFromControlPosAlt(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xC4) = (s32) (0 - GetAbsoluteX((void *) arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = (s32) (0 - GetAbsoluteY((void *) arg1));
}

void ForwardSecondArg(s32 arg0, s32 arg1) {
    SaveWidgetPositionAndReset((void *) arg1);
}

