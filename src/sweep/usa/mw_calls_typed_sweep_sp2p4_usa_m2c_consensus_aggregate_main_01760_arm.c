/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMenuSceneControls main_0203d560_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ConstructWidgetList_02011758 target_02011758
#define gNoCallback target_020bfc00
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
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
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
    M2C_FIELD(arg0, Copy2 *, 0x99c0) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0x99c8) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0x99d0) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0x99d8) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s32 *, 0x99E0) = 0;
    return arg0;
}

