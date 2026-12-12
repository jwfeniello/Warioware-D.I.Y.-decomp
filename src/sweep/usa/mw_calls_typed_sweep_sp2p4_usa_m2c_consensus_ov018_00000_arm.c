/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSoundEditorScene ov018_021e0aec_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructSoundEditorScene_021e0fa0 ov018_021e0fa0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBufferC target_02008c44
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidget_020129c0 target_020129c0
#define FreeImageBufferB target_02012b0c
#define DestructMicInput target_02018530
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestructSoundTransferPanel target_021f7da0
#define DestructWidget_02012968 target_02012968
#define DestructSceneControlBaseMembers target_0203553c
#define DestructInstrumentPickerPanel target_021e0a34
#define ReleaseSoundEditorResources_021e47a4 target_021e47a4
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
M2C_UNK ** DestructWidgetList_02011b80(M2C_UNK **);
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
M2C_UNK ** FreeImageBufferB(M2C_UNK **);
M2C_UNK ** DestructMicInput(M2C_UNK **);
M2C_UNK ** DestroySceneObject(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
M2C_UNK ** DestructSoundTransferPanel(M2C_UNK **);
extern M2C_UNK target_02207d8c;
extern M2C_UNK target_02207f6c;
extern M2C_UNK target_02207fcc;
extern M2C_UNK target_0220803c;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_02012968(void *);
s32 DestructWidget_020129c0(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void * DestructInstrumentPickerPanel(void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSoundEditorResources_021e47a4(void *);

void * DestructSoundEditorScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02207f6c;
    M2C_FIELD(arg0, M2C_UNK **, 0x30548) = &target_0220803c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_02207fcc;
    ReleaseSoundEditorResources_021e47a4(arg0);
    DestructSoundTransferPanel(((void *)arg0) + 0x2CFB4);
    DestructMicInput(((void *)arg0) + 0x2BF78);
    FreeImageBufferB(((void *)arg0) + 0x2BE78);
    DestructInstrumentPickerPanel(((void *)arg0) + 0x234B4);
    DestroySoundHandle(((void *)arg0) + 0x234AC);
    DestroyArray(((void *)arg0) + 0x2348C, 4, 8, DestroySoundHandle);
    DestroySoundHandle(((void *)arg0) + 0x23484);
    DestroySoundHandle(((void *)arg0) + 0x2347C);
    DestructTextPanel(((void *)arg0) + 0x23170);
    DestructWidget_02012898(((void *)arg0) + 0x23000);
    DestroySceneObject(((void *)arg0) + 0x22C10);
    DestroySoundHandle(((void *)arg0) + 0x22BF4);
    DestroyMemberAt20(((void *)arg0) + 0x22B58);
    DestroyArray(((void *)arg0) + 0x221EC, 6, 0x18C, DestructWidget_02012968);
    DestructWidget_02012898(((void *)arg0) + 0x2207C);
    DestructWidget_02012898(((void *)arg0) + 0x21F0C);
    DestructWidget_02012898(((void *)arg0) + 0x21D9C);
    DestroySoundHandle(((void *)arg0) + 0x21D94);
    DestroyMemberAt20(((void *)arg0) + 0x21CF8);
    DestroySoundHandle(((void *)arg0) + 0x21CCC);
    DestroyMemberAt20(((void *)arg0) + 0x21C30);
    DestroyArray(((void *)arg0) + 0x2108C, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x20FB4);
    DestroyArray(((void *)arg0) + 0x20434, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2035C);
    DestroyArray(((void *)arg0) + 0x1F4FC, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1F424);
    DestroyArray(((void *)arg0) + 0x1D034, 0x19, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1CF5C);
    DestroyArray(((void *)arg0) + 0x1BB3C, 0xE, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1BA64);
    DestroyArray(((void *)arg0) + 0x1AC04, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1AB2C);
    DestroyArray(((void *)arg0) + 0x1A84C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1A774);
    DestroyArray(((void *)arg0) + 0x1A494, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1A3BC);
    DestroyArray(((void *)arg0) + 0x175BC, 0x20, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x174E4);
    DestroyArray(((void *)arg0) + 0x16964, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1688C);
    DestroyArray(((void *)arg0) + 0xB08C, 0x80, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xAFB4);
    DestroyArray(((void *)arg0) + 0x6214, 0x36, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x613C);
    DestroyArray(((void *)arg0) + 0x5E5C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x5D84);
    DestroyArray(((void *)arg0) + 0x5374, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x529C);
    DestroyArray(((void *)arg0) + 0x4B6C, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4A94);
    DestroyArray(((void *)arg0) + 0x44D4, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x43FC);
    DestroyArray(((void *)arg0) + 0x314C, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3074);
    DestroyArray(((void *)arg0) + 0x2D8C, 2, 0x174, DestructWidget_020129c0);
    DestructWidgetList_02011b80(((void *)arg0) + 0x2CA4);
    DestroyArray(((void *)arg0) + 0x26D4, 4, 0x174, DestructWidget_020129c0);
    DestructWidgetList_02011b80(((void *)arg0) + 0x25EC);
    DestructImageBufferC(((void *)arg0) + 0x25D8);
    DestructImageBufferC(((void *)arg0) + 0x25C4);
    DestructImageBufferC(((void *)arg0) + 0x25B0);
    DestructImageBufferC(((void *)arg0) + 0x259C);
    DestructImageBufferC(((void *)arg0) + 0x2588);
    DestructImageBufferC(((void *)arg0) + 0x2574);
    DestructImageBufferC(((void *)arg0) + 0x2560);
    DestructImageBufferC(((void *)arg0) + 0x254C);
    DestructImageBufferC(((void *)arg0) + 0x2538);
    DestructImageBufferC(((void *)arg0) + 0x2524);
    DestructImageBufferC(((void *)arg0) + 0x2510);
    DestructImageBufferC(((void *)arg0) + 0x24FC);
    DestructImageBufferC(((void *)arg0) + 0x24E8);
    DestructSceneControlBaseMembers(arg0, &target_02207d8c);
    return arg0;
}

void * DeletingDestructSoundEditorScene_021e0fa0(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02207f6c;
    M2C_FIELD(arg0, M2C_UNK **, 0x30548) = &target_0220803c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_02207fcc;
    ReleaseSoundEditorResources_021e47a4(arg0);
    DestructSoundTransferPanel(((void *)arg0) + 0x2CFB4);
    DestructMicInput(((void *)arg0) + 0x2BF78);
    FreeImageBufferB(((void *)arg0) + 0x2BE78);
    DestructInstrumentPickerPanel(((void *)arg0) + 0x234B4);
    DestroySoundHandle(((void *)arg0) + 0x234AC);
    DestroyArray(((void *)arg0) + 0x2348C, 4, 8, DestroySoundHandle);
    DestroySoundHandle(((void *)arg0) + 0x23484);
    DestroySoundHandle(((void *)arg0) + 0x2347C);
    DestructTextPanel(((void *)arg0) + 0x23170);
    DestructWidget_02012898(((void *)arg0) + 0x23000);
    DestroySceneObject(((void *)arg0) + 0x22C10);
    DestroySoundHandle(((void *)arg0) + 0x22BF4);
    DestroyMemberAt20(((void *)arg0) + 0x22B58);
    DestroyArray(((void *)arg0) + 0x221EC, 6, 0x18C, DestructWidget_02012968);
    DestructWidget_02012898(((void *)arg0) + 0x2207C);
    DestructWidget_02012898(((void *)arg0) + 0x21F0C);
    DestructWidget_02012898(((void *)arg0) + 0x21D9C);
    DestroySoundHandle(((void *)arg0) + 0x21D94);
    DestroyMemberAt20(((void *)arg0) + 0x21CF8);
    DestroySoundHandle(((void *)arg0) + 0x21CCC);
    DestroyMemberAt20(((void *)arg0) + 0x21C30);
    DestroyArray(((void *)arg0) + 0x2108C, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x20FB4);
    DestroyArray(((void *)arg0) + 0x20434, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x2035C);
    DestroyArray(((void *)arg0) + 0x1F4FC, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1F424);
    DestroyArray(((void *)arg0) + 0x1D034, 0x19, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1CF5C);
    DestroyArray(((void *)arg0) + 0x1BB3C, 0xE, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1BA64);
    DestroyArray(((void *)arg0) + 0x1AC04, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1AB2C);
    DestroyArray(((void *)arg0) + 0x1A84C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1A774);
    DestroyArray(((void *)arg0) + 0x1A494, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1A3BC);
    DestroyArray(((void *)arg0) + 0x175BC, 0x20, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x174E4);
    DestroyArray(((void *)arg0) + 0x16964, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1688C);
    DestroyArray(((void *)arg0) + 0xB08C, 0x80, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0xAFB4);
    DestroyArray(((void *)arg0) + 0x6214, 0x36, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x613C);
    DestroyArray(((void *)arg0) + 0x5E5C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x5D84);
    DestroyArray(((void *)arg0) + 0x5374, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x529C);
    DestroyArray(((void *)arg0) + 0x4B6C, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x4A94);
    DestroyArray(((void *)arg0) + 0x44D4, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x43FC);
    DestroyArray(((void *)arg0) + 0x314C, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x3074);
    DestroyArray(((void *)arg0) + 0x2D8C, 2, 0x174, DestructWidget_020129c0);
    DestructWidgetList_02011b80(((void *)arg0) + 0x2CA4);
    DestroyArray(((void *)arg0) + 0x26D4, 4, 0x174, DestructWidget_020129c0);
    DestructWidgetList_02011b80(((void *)arg0) + 0x25EC);
    DestructImageBufferC(((void *)arg0) + 0x25D8);
    DestructImageBufferC(((void *)arg0) + 0x25C4);
    DestructImageBufferC(((void *)arg0) + 0x25B0);
    DestructImageBufferC(((void *)arg0) + 0x259C);
    DestructImageBufferC(((void *)arg0) + 0x2588);
    DestructImageBufferC(((void *)arg0) + 0x2574);
    DestructImageBufferC(((void *)arg0) + 0x2560);
    DestructImageBufferC(((void *)arg0) + 0x254C);
    DestructImageBufferC(((void *)arg0) + 0x2538);
    DestructImageBufferC(((void *)arg0) + 0x2524);
    DestructImageBufferC(((void *)arg0) + 0x2510);
    DestructImageBufferC(((void *)arg0) + 0x24FC);
    DestructImageBufferC(((void *)arg0) + 0x24E8);
    DestructSceneControlBaseMembers(arg0, &target_02207d8c);
    OperatorDelete_02002878(arg0);
    return arg0;
}

