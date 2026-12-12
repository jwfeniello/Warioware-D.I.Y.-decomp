/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSongArrangementScene ov018_021ec908_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteSongArrangementScene ov018_021ecc1c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBufferC target_02008c44
#define DestroySoundHandle target_02005b70
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructSceneControlBaseMembers target_0203553c
#define DestructInstrumentPickerPanel target_021e0a34
#define ReleaseSongArrangementResources target_021eeb3c
#define OperatorDelete_02002878 target_02002878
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
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
M2C_UNK ** DestroySceneObject(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
extern M2C_UNK target_0220a600;
extern M2C_UNK target_0220aa30;
extern M2C_UNK target_0220aa90;
extern M2C_UNK target_0220ab00;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void * DestructInstrumentPickerPanel(void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSongArrangementResources(void *);

void * DestructSongArrangementScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_0220aa30;
    M2C_FIELD(arg0, M2C_UNK **, 0x2245C) = &target_0220ab00;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_0220aa90;
    ReleaseSongArrangementResources(arg0);
    DestructTextPanel(((void *)arg0) + 0x1C2C0);
    DestroySceneObject(((void *)arg0) + 0x1BED0);
    DestructWidget_02012898(((void *)arg0) + 0x1BD60);
    DestroySoundHandle(((void *)arg0) + 0x1BD44);
    DestroyMemberAt20(((void *)arg0) + 0x1BCA8);
    DestroyArray(((void *)arg0) + 0x1B104, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1B02C);
    DestroyArray(((void *)arg0) + 0x1A4AC, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1A3D4);
    DestroyArray(((void *)arg0) + 0x19124, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1904C);
    DestroyArray(((void *)arg0) + 0x187AC, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x186D4);
    DestroyArray(((void *)arg0) + 0x13204, 0x3B, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1312C);
    DestroyArray(((void *)arg0) + 0xE66C, 0x34, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xE594);
    DestroyArray(((void *)arg0) + 0xCE94, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xCDBC);
    DestroyArray(((void *)arg0) + 0xCADC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xCA04);
    DestroyArray(((void *)arg0) + 0xC724, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xC64C);
    DestroyArray(((void *)arg0) + 0xC1FC, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xC124);
    DestroyArray(((void *)arg0) + 0xBE44, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xBD6C);
    DestroyArray(((void *)arg0) + 0xB91C, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xB844);
    DestroyArray(((void *)arg0) + 0xAFA4, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xAECC);
    DestroyArray(((void *)arg0) + 0xA90C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xA834);
    DestructInstrumentPickerPanel(((void *)arg0) + 0x25A8);
    DestroySoundHandle(((void *)arg0) + 0x25A0);
    DestroySoundHandle(((void *)arg0) + 0x2598);
    DestroyArray(((void *)arg0) + 0x2578, 4, 8, DestroySoundHandle);
    DestructImageBufferC(((void *)arg0) + 0x2564);
    DestructImageBufferC(((void *)arg0) + 0x2550);
    DestructImageBufferC(((void *)arg0) + 0x253C);
    DestructImageBufferC(((void *)arg0) + 0x2528);
    DestructImageBufferC(((void *)arg0) + 0x2514);
    DestructImageBufferC(((void *)arg0) + 0x2500);
    DestructImageBuffer(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_0220a600);
    return arg0;
}

void * DeleteSongArrangementScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_0220aa30;
    M2C_FIELD(arg0, M2C_UNK **, 0x2245C) = &target_0220ab00;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_0220aa90;
    ReleaseSongArrangementResources(arg0);
    DestructTextPanel(((void *)arg0) + 0x1C2C0);
    DestroySceneObject(((void *)arg0) + 0x1BED0);
    DestructWidget_02012898(((void *)arg0) + 0x1BD60);
    DestroySoundHandle(((void *)arg0) + 0x1BD44);
    DestroyMemberAt20(((void *)arg0) + 0x1BCA8);
    DestroyArray(((void *)arg0) + 0x1B104, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1B02C);
    DestroyArray(((void *)arg0) + 0x1A4AC, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1A3D4);
    DestroyArray(((void *)arg0) + 0x19124, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1904C);
    DestroyArray(((void *)arg0) + 0x187AC, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x186D4);
    DestroyArray(((void *)arg0) + 0x13204, 0x3B, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1312C);
    DestroyArray(((void *)arg0) + 0xE66C, 0x34, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xE594);
    DestroyArray(((void *)arg0) + 0xCE94, 0x10, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xCDBC);
    DestroyArray(((void *)arg0) + 0xCADC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xCA04);
    DestroyArray(((void *)arg0) + 0xC724, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xC64C);
    DestroyArray(((void *)arg0) + 0xC1FC, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xC124);
    DestroyArray(((void *)arg0) + 0xBE44, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xBD6C);
    DestroyArray(((void *)arg0) + 0xB91C, 3, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xB844);
    DestroyArray(((void *)arg0) + 0xAFA4, 6, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xAECC);
    DestroyArray(((void *)arg0) + 0xA90C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xA834);
    DestructInstrumentPickerPanel(((void *)arg0) + 0x25A8);
    DestroySoundHandle(((void *)arg0) + 0x25A0);
    DestroySoundHandle(((void *)arg0) + 0x2598);
    DestroyArray(((void *)arg0) + 0x2578, 4, 8, DestroySoundHandle);
    DestructImageBufferC(((void *)arg0) + 0x2564);
    DestructImageBufferC(((void *)arg0) + 0x2550);
    DestructImageBufferC(((void *)arg0) + 0x253C);
    DestructImageBufferC(((void *)arg0) + 0x2528);
    DestructImageBufferC(((void *)arg0) + 0x2514);
    DestructImageBufferC(((void *)arg0) + 0x2500);
    DestructImageBuffer(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_0220a600);
    OperatorDelete_02002878(arg0);
    return arg0;
}

