/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSceneObjects main_0204d598_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructSceneObjects main_0204d67c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_0203a420 target_0203a420
#define DestructImageBufferC target_02008c44
#define DestructSceneControlBaseMembers target_0203553c
#define DoNothing_0204d470 target_0204d470
#define ShutdownSceneResources_0204e794 target_0204e794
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
extern M2C_UNK target_020c295c;
extern M2C_UNK target_020c2afc;
extern M2C_UNK target_020c2b5c;
extern M2C_UNK target_020c2bcc;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DoNothing_0204d470(void);
void ShutdownSceneResources_0204e794(void *);
void DestroyArray(void *, s32, s32, void *);

void * DestructSceneObjects(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c2afc;
    M2C_FIELD(arg0, M2C_UNK **, 0xCA54) = &target_020c2bcc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c2b5c;
    ShutdownSceneResources_0204e794(arg0);
    DestroyArray(((void *)arg0) + 0xC060, 0x5B, 0x1C, DoNothing_0204d470);
    DestructTextPanel(((void *)arg0) + 0xBD50);
    DestroySoundHandle(((void *)arg0) + 0xBD34);
    DestroyMemberAt20(((void *)arg0) + 0xBC98);
    DestroySceneObject(((void *)arg0) + 0xB884);
    DestructWidget_02012898(((void *)arg0) + 0xB714);
    DestructWidget_0203a420(((void *)arg0) + 0xB584);
    DestroyArray(((void *)arg0) + 0x25C4, 0x64, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24EC);
    DestructImageBufferC(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_020c295c);
    return arg0;
}

void * DeletingDestructSceneObjects(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c2afc;
    M2C_FIELD(arg0, M2C_UNK **, 0xCA54) = &target_020c2bcc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c2b5c;
    ShutdownSceneResources_0204e794(arg0);
    DestroyArray(((void *)arg0) + 0xC060, 0x5B, 0x1C, DoNothing_0204d470);
    DestructTextPanel(((void *)arg0) + 0xBD50);
    DestroySoundHandle(((void *)arg0) + 0xBD34);
    DestroyMemberAt20(((void *)arg0) + 0xBC98);
    DestroySceneObject(((void *)arg0) + 0xB884);
    DestructWidget_02012898(((void *)arg0) + 0xB714);
    DestructWidget_0203a420(((void *)arg0) + 0xB584);
    DestroyArray(((void *)arg0) + 0x25C4, 0x64, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x24EC);
    DestructImageBufferC(((void *)arg0) + 0x24D8);
    DestructSceneControlBaseMembers(arg0, &target_020c295c);
    OperatorDelete_02002878(arg0);
    return arg0;
}

