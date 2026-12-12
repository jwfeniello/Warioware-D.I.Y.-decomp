/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogamePlayScene ov023_021e8080_usa_m2c_consensus_sweep_sp2p4_byte
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define DestructImageBufferC target_02008c44
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitSoundHandle target_02005b54
#define ConstructResourceHandle target_0200138c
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021f00e8;
extern M2C_UNK target_021f0148;
extern M2C_UNK target_021f0248;
extern s32 target_021eee60;
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * InitSoundHandle(void *);
void * DestructImageBufferC(void *);
void * ConstructWidgetList_02011758(void *);
void * target_021de4e0(void *, M2C_UNK *);
void ConstructImageBuffer(void *);
void ConstructResourceHandle(void *);
void ConstructSceneControlBase(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructMicrogamePlayScene(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x4606C);
    target_021de4e0(arg0, &target_021eee60);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021f00e8;
    M2C_FIELD(arg0, M2C_UNK **, 0x4606C) = &target_021f0248;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021f0148;
    ConstructArrayElements(((void *)arg0) + 0x4232C, 0x24, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(((void *)arg0) + 0x428CC);
    ConstructArrayElements(((void *)arg0) + 0x428F4, 0x35, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42D18, 0x23, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42FD4, 0x16, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x4318C, 0x12, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x432F4, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x43344, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x43794, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43D54);
    ConstructArrayElements(((void *)arg0) + 0x43EC4, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x44314, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x448D4, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44D24);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44E94);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45050);
    ConstructWidgetList_02011758(((void *)arg0) + 0x451C0);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45330);
    ConstructWidgetList_02011758(((void *)arg0) + 0x454A0);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45610);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45790);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45900);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45A70);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45BE0);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45D50);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45EC0);
    InitSoundHandle(((void *)arg0) + 0x46060);
    M2C_FIELD(arg0, s32 *, 0x422EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x422FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x42300) = 0;
    M2C_FIELD(arg0, s32 *, 0x42304) = 0;
    M2C_FIELD(arg0, s32 *, 0x42308) = 0;
    M2C_FIELD(arg0, s32 *, 0x4230C) = 0;
    M2C_FIELD(arg0, s32 *, 0x42310) = 0;
    M2C_FIELD(arg0, s32 *, 0x42314) = 0;
    M2C_FIELD(arg0, s32 *, 0x42318) = 0;
    M2C_FIELD(arg0, s32 *, 0x4231C) = 0;
    M2C_FIELD(arg0, s32 *, 0x42320) = 0;
    M2C_FIELD(arg0, s32 *, 0x42324) = 0;
    M2C_FIELD(arg0, s32 *, 0x42328) = 0;
    M2C_FIELD(arg0, s32 *, 0x45004) = -1;
    M2C_FIELD(arg0, s32 *, 0x45008) = -1;
    M2C_FIELD(arg0, s32 *, 0x4500C) = -1;
    M2C_FIELD(arg0, s32 *, 0x45010) = -1;
    return arg0;
}

