/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameScene_021e8080 ov021_021e8080_usa_m2c_consensus_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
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
extern M2C_UNK target_021ede50;
extern M2C_UNK target_021edeb0;
extern M2C_UNK target_021edfb0;
extern s32 target_021ed894;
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

void * ConstructMicrogameScene_021e8080(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x461B0);
    target_021de4e0(arg0, &target_021ed894);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021ede50;
    M2C_FIELD(arg0, M2C_UNK **, 0x461B0) = &target_021edfb0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021edeb0;
    ConstructArrayElements(((void *)arg0) + 0x4232C, 3, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(((void *)arg0) + 0x423A4);
    ConstructImageBuffer(((void *)arg0) + 0x423CC);
    ConstructArrayElements(((void *)arg0) + 0x423F4, 3, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructSceneControlBase(((void *)arg0) + 0x42430);
    ConstructArrayElements(((void *)arg0) + 0x42444, 6, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x424BC, 6, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42534, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42584, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x425D4, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42624, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructSceneControlBase(((void *)arg0) + 0x42674);
    ConstructSceneControlBase(((void *)arg0) + 0x42688);
    ConstructArrayElements(((void *)arg0) + 0x4269C, 6, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42714, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42764, 6, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x427DC, 6, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42854, 3, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    InitSoundHandle(((void *)arg0) + 0x42890);
    ConstructArrayElements(((void *)arg0) + 0x42898, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x43138, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x43588, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x43B48, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x44108, 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44B18);
    ConstructArrayElements(((void *)arg0) + 0x44C88, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44F68);
    ConstructArrayElements(((void *)arg0) + 0x450D8, 0xA, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x4602C);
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
    return arg0;
}

