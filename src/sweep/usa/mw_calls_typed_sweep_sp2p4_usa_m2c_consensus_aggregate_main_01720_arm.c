/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneMenuControls main_0203a888_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define gNoCallback target_020bfc00
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitSoundHandle target_02005b54
#define ConstructMenuControlBase target_0200fe84
#define SetControlVisibility target_0200ea20
#define ClearGridFlags target_0203ca04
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
extern s32 target_020c1b7c;
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * InitSoundHandle(void *);
void * ConstructMenuControlBase(void);
void * ConstructWidgetList_02011758(void *);
void ConstructImageBuffer(void *);
void SetControlVisibility(void *, s32);
void ClearGridFlags(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructSceneMenuControls(void *arg0) {
    ConstructMenuControlBase();
    M2C_FIELD(arg0, s32 **, 0) = &target_020c1b7c;
    ConstructImageBuffer(arg0 + 0xE8);
    ConstructImageBuffer(arg0 + 0x110);
    ConstructArrayElements(arg0 + 0x138, 0x24, 0x28, ConstructImageBuffer, DestructImageBuffer);
    InitSoundHandle(arg0 + 0x6D8);
    ConstructArrayElements(arg0 + 0x6E0, 0x41, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x6450, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x68A0, 0xA, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(arg0 + 0x7700);
    ConstructArrayElements(arg0 + 0x7870, 0x24, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(arg0 + 0xAC30);
    ConstructWidgetList_02011758(arg0 + 0xADA0);
    ConstructWidgetList_02011758(arg0 + 0xAF10);
    ConstructWidgetList_02011758(arg0 + 0xB080);
    ConstructWidgetList_02011758(arg0 + 0xB1F0);
    ConstructWidgetList_02011758(arg0 + 0xB360);
    M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    M2C_FIELD(arg0, s32 *, 0xDC) = 0;
    M2C_FIELD(arg0, s32 *, 0xE0) = 0;
    M2C_FIELD(arg0, s32 *, 0xE4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4D0) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4D4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4D8) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4DC) = 0;
    M2C_FIELD(arg0, s8 *, 0xB624) = 0;
    M2C_FIELD(arg0, s8 *, 0xB625) = 0;
    M2C_FIELD(arg0, s8 *, 0xB626) = 0;
    SetControlVisibility(arg0 + 0xAF10, 0);
    M2C_FIELD(arg0, s16 *, 0xB628) = 0;
    M2C_FIELD(arg0, s16 *, 0xB62A) = 2;
    M2C_FIELD(arg0, s8 *, 0xB62C) = 0;
    ClearGridFlags(arg0);
    M2C_FIELD(arg0, Copy2 *, 0xb630) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0xb638) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0xb640) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s32 *, 0xB648) = 0;
    return arg0;
}

