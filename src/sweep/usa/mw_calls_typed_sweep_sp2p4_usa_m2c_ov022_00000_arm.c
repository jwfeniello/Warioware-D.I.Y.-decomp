/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneConstructor_021e8080 ov022_021e8080_usa_m2c_sweep_sp2p4_byte
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructImageBuffer target_01ff81c4
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
#define DestructImageBuffer target_01ff81fc
#define ConstructResourceHandle target_0200138c
#define InitSoundHandle target_02005b54
#define GetTransferRecordInPair target_021ed528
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 ConstructImageBuffer();
 DestructImageBuffer();
 ConstructResourceHandle();
 InitSoundHandle();
 ConstructWidgetList_02011758();
 DestructWidget_02012898();
 ConstructArrayElements();
 target_021de4e0();
M2C_UNK ConstructSceneControlBase();
M2C_UNK DestructImageBufferC();
extern M2C_UNK target_021ecf44;
extern M2C_UNK target_021ed4c8;
extern M2C_UNK GetTransferRecordInPair;
extern M2C_UNK target_021ed628;

void * SceneConstructor_021e8080(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x44450);
    target_021de4e0(arg0, &target_021ecf44);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021ed4c8;
    M2C_FIELD(arg0, M2C_UNK **, 0x44450) = &target_021ed628;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &GetTransferRecordInPair;
    ConstructArrayElements(((void *)arg0) + 0x4230C, 0xB, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(((void *)arg0) + 0x424C4);
    ConstructArrayElements(((void *)arg0) + 0x424EC, 0xB, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x425C8, 0x5F, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42D34, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x43184, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x43744, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43D04);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43E74);
    InitSoundHandle(((void *)arg0) + 0x43FE8);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43FF0);
    ConstructWidgetList_02011758(((void *)arg0) + 0x44160);
    ConstructWidgetList_02011758(((void *)arg0) + 0x442D8);
    M2C_FIELD(arg0, s32 *, 0x422EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x422FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x42300) = 0;
    M2C_FIELD(arg0, s32 *, 0x42304) = 0;
    M2C_FIELD(arg0, s32 *, 0x42308) = 0;
    return arg0;
}

