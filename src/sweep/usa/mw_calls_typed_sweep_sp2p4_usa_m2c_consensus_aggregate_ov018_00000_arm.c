/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSoundMenuControl_021de6f0 ov018_021de6f0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ConstructImageBuffer target_01ff81c4
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define InitSoundHandle target_02005b54
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define ConstructMenuControlBase target_0200fe84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02207e0c;
s32 DestroySoundHandle(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * InitSoundHandle(void *);
void * ConstructMenuControlBase(void);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void ConstructImageBuffer(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructSoundMenuControl_021de6f0(void *arg0) {
    ConstructMenuControlBase();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02207e0c;
    ConstructImageBuffer(arg0 + 0xD8);
    ConstructImageBuffer(arg0 + 0x100);
    ConstructImageBuffer(arg0 + 0x128);
    ConstructArrayElements(arg0 + 0x150, 0xE, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructMenuControlBaseB(arg0 + 0x380);
    ConstructArrayElements(arg0 + 0x458, 0x28, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x3DD8);
    ConstructArrayElements(arg0 + 0x3EB0, 0x2F, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(arg0 + 0x8240, 4, 8, InitSoundHandle, DestroySoundHandle);
    InitSoundHandle(arg0 + 0x8260);
    M2C_FIELD(arg0, s32 *, 0x8268) = 0;
    M2C_FIELD(arg0, s32 *, 0x826C) = 0;
    M2C_FIELD(arg0, s8 *, 0x8274) = 0;
    M2C_FIELD(arg0, s8 *, 0x8275) = 0;
    M2C_FIELD(arg0, s8 *, 0x8276) = 1;
    M2C_FIELD(arg0, s32 *, 0x8278) = 0x10;
    M2C_FIELD(arg0, Copy2 *, 0x827c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0x8284) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    return arg0;
}

