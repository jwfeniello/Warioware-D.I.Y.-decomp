/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMenuSceneControls main_0203d560_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define DestructWidget_0203d6e4 target_0203d6e4
#define InitSoundHandle target_02005b54
#define ConstructMenuControlBase target_0200fe84
#define RecoveredRoutine_0203d4f4 target_0203d4f4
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c1d70;
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203d6e4(void *);
void * InitSoundHandle(void *);
void * ConstructMenuControlBase(void);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * RecoveredRoutine_0203d4f4(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructMenuSceneControls(void *arg0) {
    ConstructMenuControlBase();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c1d70;
    ConstructArrayElements(arg0 + 0xE8, 0x5B, 0x174, RecoveredRoutine_0203d4f4, DestructWidget_0203d6e4);
    ConstructWidgetList_02011758(arg0 + 0x8524);
    ConstructWidgetList_02011758(arg0 + 0x8694);
    ConstructMenuControlBaseB(arg0 + 0x8804);
    ConstructMenuControlBaseB(arg0 + 0x88DC);
    ConstructArrayElements(arg0 + 0x89B4, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(arg0 + 0x9534);
    ConstructWidgetList_02011758(arg0 + 0x96A4);
    ConstructWidgetList_02011758(arg0 + 0x9814);
    InitSoundHandle(arg0 + 0x99B8);
    M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    M2C_FIELD(arg0, s32 *, 0xDC) = 0;
    M2C_FIELD(arg0, s16 *, 0xE0) = 0;
    M2C_FIELD(arg0, s32 *, 0xE4) = 0;
    M2C_FIELD(arg0, s32 *, 0x9984) = 0;
    M2C_FIELD(arg0, s32 *, 0x9988) = 0;
    M2C_FIELD(arg0, s32 *, 0x998C) = 0;
    M2C_FIELD(arg0, s32 *, 0x9990) = -1;
    M2C_FIELD(arg0, s32 *, 0x9994) = -1;
    M2C_FIELD(arg0, s32 *, 0x9998) = 0;
    M2C_FIELD(arg0, s16 *, 0x999C) = 0;
    M2C_FIELD(arg0, s8 *, 0x999E) = 0;
    M2C_FIELD(arg0, s8 *, 0x999F) = 1;
    M2C_FIELD(arg0, s8 *, 0x99A0) = 0;
    M2C_FIELD(arg0, s8 *, 0x99A1) = 0;
    M2C_FIELD(arg0, s32 *, 0x99A8) = 0;
    M2C_FIELD(arg0, s32 *, 0x99AC) = 0;
    M2C_FIELD(arg0, s32 *, 0x99A4) = 0;
    M2C_FIELD(arg0, s32 *, 0x99B0) = 0;
    M2C_FIELD(arg0, s8 *, 0x99B4) = 0;
    M2C_FIELD(arg0, Copy2 *, 0x99c0) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0x99c8) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0x99d0) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0x99d8) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s32 *, 0x99E0) = 0;
    return arg0;
}

