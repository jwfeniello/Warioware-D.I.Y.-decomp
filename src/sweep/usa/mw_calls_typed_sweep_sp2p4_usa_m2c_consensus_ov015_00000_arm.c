/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructRuleEditorScene ov015_021de788_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructRuleEditorSceneDeleting ov015_021de9a8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestructImageBufferC target_02008c44
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructMenuWidget target_0203aa6c
#define DestructTextPanel target_02046c20
#define HandleEditorPromptButtonWithSelection target_021e33f8
#define UpdateRecordPlaybackClock target_021e3468
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_020129c0 target_020129c0
#define DestructWidgetBase_02012a18 target_02012a18
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneControlBaseMembers target_0203553c
#define ReleasePreviewSceneResources target_021dfa90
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
M2C_UNK ** DestructMenuWidget(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
extern M2C_UNK target_021e316c;
extern M2C_UNK target_021e3398;
extern M2C_UNK HandleEditorPromptButtonWithSelection;
extern M2C_UNK UpdateRecordPlaybackClock;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_020129c0(void *);
s32 DestructWidgetBase_02012a18(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleasePreviewSceneResources(void *);

void * DestructRuleEditorScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3398;
    M2C_FIELD(arg0, M2C_UNK **, 0x21AA8) = &UpdateRecordPlaybackClock;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &HandleEditorPromptButtonWithSelection;
    ReleasePreviewSceneResources(arg0);
    DestructMenuWidget(((void *)arg0) + 0x16454);
    DestructTextPanel(((void *)arg0) + 0x16148);
    DestroySoundHandle(((void *)arg0) + 0x1612C);
    DestroyMemberAt20(((void *)arg0) + 0x16090);
    DestructWidget_0203a420(((void *)arg0) + 0x15EDC);
    DestroyArray(((void *)arg0) + 0x15BFC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x15B24);
    DestroyArray(((void *)arg0) + 0x15844, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1576C);
    DestroyArray(((void *)arg0) + 0x13EFC, 0x11, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x13E24);
    DestroyArray(((void *)arg0) + 0x13B44, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x13A6C);
    DestroyArray(((void *)arg0) + 0x1378C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x136B4);
    DestroyArray(((void *)arg0) + 0x130F4, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1301C);
    DestroyArray(((void *)arg0) + 0x12A5C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x12984);
    DestroyArray(((void *)arg0) + 0x1269C, 2, 0x174, DestructWidget_020129c0);
    DestructWidgetBase_02012a18(((void *)arg0) + 0x125B4);
    DestroySoundHandle(((void *)arg0) + 0x125AC);
    DestructImageBufferC(((void *)arg0) + 0x12598);
    DestroyArray(((void *)arg0) + 0x12570, 2, 0x14, DestructImageBufferC);
    DestructImageBufferC(((void *)arg0) + 0x1255C);
    DestructImageBufferC(((void *)arg0) + 0x12548);
    DestructImageBufferC(((void *)arg0) + 0x12534);
    DestructImageBuffer(((void *)arg0) + 0x12500);
    DestructImageBuffer(((void *)arg0) + 0x124D8);
    DestructSceneControlBaseMembers(arg0, &target_021e316c);
    return arg0;
}

void * DestructRuleEditorSceneDeleting(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3398;
    M2C_FIELD(arg0, M2C_UNK **, 0x21AA8) = &UpdateRecordPlaybackClock;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &HandleEditorPromptButtonWithSelection;
    ReleasePreviewSceneResources(arg0);
    DestructMenuWidget(((void *)arg0) + 0x16454);
    DestructTextPanel(((void *)arg0) + 0x16148);
    DestroySoundHandle(((void *)arg0) + 0x1612C);
    DestroyMemberAt20(((void *)arg0) + 0x16090);
    DestructWidget_0203a420(((void *)arg0) + 0x15EDC);
    DestroyArray(((void *)arg0) + 0x15BFC, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x15B24);
    DestroyArray(((void *)arg0) + 0x15844, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1576C);
    DestroyArray(((void *)arg0) + 0x13EFC, 0x11, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x13E24);
    DestroyArray(((void *)arg0) + 0x13B44, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x13A6C);
    DestroyArray(((void *)arg0) + 0x1378C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x136B4);
    DestroyArray(((void *)arg0) + 0x130F4, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x1301C);
    DestroyArray(((void *)arg0) + 0x12A5C, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x12984);
    DestroyArray(((void *)arg0) + 0x1269C, 2, 0x174, DestructWidget_020129c0);
    DestructWidgetBase_02012a18(((void *)arg0) + 0x125B4);
    DestroySoundHandle(((void *)arg0) + 0x125AC);
    DestructImageBufferC(((void *)arg0) + 0x12598);
    DestroyArray(((void *)arg0) + 0x12570, 2, 0x14, DestructImageBufferC);
    DestructImageBufferC(((void *)arg0) + 0x1255C);
    DestructImageBufferC(((void *)arg0) + 0x12548);
    DestructImageBufferC(((void *)arg0) + 0x12534);
    DestructImageBuffer(((void *)arg0) + 0x12500);
    DestructImageBuffer(((void *)arg0) + 0x124D8);
    DestructSceneControlBaseMembers(arg0, &target_021e316c);
    OperatorDelete_02002878(arg0);
    return arg0;
}

