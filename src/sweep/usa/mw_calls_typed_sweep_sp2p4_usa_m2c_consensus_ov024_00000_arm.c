/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameSceneDerived ov024_021e80a8_usa_m2c_consensus_sweep_sp2p4_byte
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
#define DestructWidget_02012898 target_02012898
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitSoundHandle target_02005b54
#define ConstructSceneBase_021e8080 target_021e8080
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
extern M2C_UNK target_021f149c;
extern M2C_UNK target_021f14fc;
extern M2C_UNK target_021f15fc;
extern s32 target_021f05ac;
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * InitSoundHandle(void *);
void * DestructImageBufferC(void *);
void * ConstructWidgetList_02011758(void *);
void * target_021de4e0(void *, M2C_UNK *);
void * ConstructSceneBase_021e8080(void *);
void ConstructImageBuffer(void *);
void ConstructResourceHandle(void *);
void ConstructSceneControlBase(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructMicrogameSceneDerived(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x46308);
    target_021de4e0(arg0, &target_021f05ac);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021f149c;
    M2C_FIELD(arg0, M2C_UNK **, 0x46308) = &target_021f15fc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021f14fc;
    ConstructImageBuffer(((void *)arg0) + 0x4232C);
    ConstructArrayElements(((void *)arg0) + 0x42354, 0x33, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42750, 0x27, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42A5C, 8, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42AFC, 9, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42BB0, 2, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42BD8, 8, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42C78, 2, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42CA0, 8, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructSceneControlBase(((void *)arg0) + 0x42D40);
    ConstructSceneControlBase(((void *)arg0) + 0x42D54);
    ConstructArrayElements(((void *)arg0) + 0x42D68, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x431B8);
    ConstructArrayElements(((void *)arg0) + 0x43328, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43608);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43778);
    ConstructArrayElements(((void *)arg0) + 0x438E8, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43EA8);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44018);
    ConstructArrayElements(((void *)arg0) + 0x44188, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44468);
    ConstructWidgetList_02011758(((void *)arg0) + 0x445D8);
    ConstructArrayElements(((void *)arg0) + 0x44768, 7, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructSceneControlBase(((void *)arg0) + 0x44880);
    ConstructArrayElements(((void *)arg0) + 0x44894, 0xD, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44998);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44B08);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44C78);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44DE8);
    ConstructArrayElements(((void *)arg0) + 0x44F58, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45238);
    ConstructWidgetList_02011758(((void *)arg0) + 0x453A8);
    ConstructArrayElements(((void *)arg0) + 0x45518, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x457F8);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45968);
    ConstructSceneBase_021e8080(((void *)arg0) + 0x45AD8);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45BCC);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45D3C);
    ConstructWidgetList_02011758(((void *)arg0) + 0x45EAC);
    ConstructWidgetList_02011758(((void *)arg0) + 0x4601C);
    ConstructWidgetList_02011758(((void *)arg0) + 0x4618C);
    InitSoundHandle(((void *)arg0) + 0x462FC);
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
    M2C_FIELD(arg0, s32 *, 0x4475C) = 0;
    M2C_FIELD(arg0, s32 *, 0x44760) = -1;
    M2C_FIELD(arg0, s32 *, 0x44764) = -1;
    M2C_FIELD(arg0, s8 *, 0x45BC0) = 0;
    M2C_FIELD(arg0, s8 *, 0x45BC1) = 0;
    return arg0;
}

