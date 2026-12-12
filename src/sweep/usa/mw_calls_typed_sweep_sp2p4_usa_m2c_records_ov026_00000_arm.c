/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructOverlay26Scene ov026_021e8080_usa_m2c_records_sweep_sp2p4_byte
#define ConstructWidgetList_02011758 target_02011758
#define ConstructSceneControlBase target_02008c18
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define DestructImageBufferC target_02008c44
#define UpdateTransferSlotActions target_021ed7dc
#define InitSoundHandle target_02005b54
#define ConstructImageBuffer target_01ff81c4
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

struct Data_ConstructImageBuffer_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_ConstructResourceHandle_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u8 field_14;
    u8 field_15;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
};
struct Data_InitSoundHandle_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_ConstructSceneControlBase_arg0 {
    u32 field_0;
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
    u8 field_10;
};
struct Data_DestructImageBufferC_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_ConstructWidgetList_02011758_arg0 {
    u32 field_0;
    u8 padding_4[184];
    u8 field_bc;
    u8 padding_bd[175];
    u16 field_16c;
    u16 field_16e;
};
struct Data_func_ov000_021de4e0_arg0 {
    u32 field_0;
    u8 padding_4[212];
    u32 field_d8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021ed77c;
extern M2C_UNK UpdateTransferSlotActions;
extern M2C_UNK target_021ed8dc;
extern s32 target_021ed360;
s32 DestructWidget_02012898(void *);
void * InitSoundHandle(struct Data_InitSoundHandle_arg0 *);
void * DestructImageBufferC(struct Data_DestructImageBufferC_arg0 *);
void * ConstructWidgetList_02011758(struct Data_ConstructWidgetList_02011758_arg0 *);
void * target_021de4e0(struct Data_func_ov000_021de4e0_arg0 *, M2C_UNK *);
void ConstructImageBuffer(struct Data_ConstructImageBuffer_arg0 *);
void ConstructResourceHandle(struct Data_ConstructResourceHandle_arg0 *);
void ConstructSceneControlBase(struct Data_ConstructSceneControlBase_arg0 *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

struct Data_func_ov000_021de4e0_arg0 * ConstructOverlay26Scene(struct Data_func_ov000_021de4e0_arg0 *arg0) {
    void *outgoing_0;

    ConstructResourceHandle(((void *)arg0) + 0x43E68);
    target_021de4e0(arg0, &target_021ed360);
    arg0->field_0 = (u32) &target_021ed77c;
    M2C_FIELD(arg0, M2C_UNK **, 0x43E68) = &target_021ed8dc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &UpdateTransferSlotActions;
    ConstructImageBuffer(((void *)arg0) + 0x4230C);
    outgoing_0 = DestructImageBufferC;
    ConstructArrayElements(((void *)arg0) + 0x42334, 7, 0x14, ConstructSceneControlBase, outgoing_0);
    outgoing_0 = DestructImageBufferC;
    ConstructArrayElements(((void *)arg0) + 0x423C0, 9, 0x14, ConstructSceneControlBase, outgoing_0);
    outgoing_0 = DestructImageBufferC;
    ConstructArrayElements(((void *)arg0) + 0x42474, 0xE, 0x14, ConstructSceneControlBase, outgoing_0);
    ConstructSceneControlBase(((void *)arg0) + 0x4258C);
    ConstructSceneControlBase(((void *)arg0) + 0x425A0);
    ConstructSceneControlBase(((void *)arg0) + 0x425B4);
    ConstructSceneControlBase(((void *)arg0) + 0x425C8);
    InitSoundHandle(((void *)arg0) + 0x425DC);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(((void *)arg0) + 0x425E4, 3, 0x170, ConstructWidgetList_02011758, outgoing_0);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(((void *)arg0) + 0x42A34, 4, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructWidgetList_02011758(((void *)arg0) + 0x42FF4);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43164);
    ConstructWidgetList_02011758(((void *)arg0) + 0x432D4);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(((void *)arg0) + 0x43444, 2, 0x170, ConstructWidgetList_02011758, outgoing_0);
    outgoing_0 = DestructWidget_02012898;
    ConstructArrayElements(((void *)arg0) + 0x43724, 2, 0x170, ConstructWidgetList_02011758, outgoing_0);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43A04);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43B74);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43CE4);
    M2C_FIELD(arg0, s32 *, 0x422EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x422FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x42300) = 0;
    M2C_FIELD(arg0, s32 *, 0x42304) = 0;
    M2C_FIELD(arg0, s32 *, 0x42308) = 0;
    M2C_FIELD(arg0, s32 *, 0x43E54) = 0;
    M2C_FIELD(arg0, s32 *, 0x43E58) = -1;
    return arg0;
}

