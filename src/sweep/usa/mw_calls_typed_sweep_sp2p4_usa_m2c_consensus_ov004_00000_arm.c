/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMenuListScene_021dee3c ov004_021dee3c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructMenuListScene ov004_021df458_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructMenuListScene ov004_021df8c4_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructImageBufferC target_02008c44
#define DestructWidgetList_02012908 target_02012908
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ConstructSceneControlBase target_02008c18
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define ConstructResource target_0200794c
#define ConstructWidget_0200dcd0 target_0200dcd0
#define GetSceneRecordProgress target_0202a4b4
#define DestructImageBuffer target_01ff81fc
#define UpdateScenePhase target_021eba04
#define DestructWidget_021df430 target_021df430
#define ConstructPaletteResource target_02007930
#define DestructWidgetList_02011b80 target_02011b80
#define DestructMenuWidget target_0203aa6c
#define DestroySceneObject target_02045da8
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneControlBaseMembers target_0203553c
#define ConstructSceneArrays target_021de560
#define ConstructImageBuffer target_01ff81c4
#define ReleaseMenuSceneResources target_021e3f28
#define ConstructWithVtable_021df3fc target_021df3fc
#define ConstructListControl target_02011f90
#define ConstructSceneBaseControls target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructSceneMenuControls target_0203a888
#define ConstructSceneTextWidget target_02045d24
#define ConstructMenuWidgetArrays target_021de4e0
#define SpriteWidgetConstructor target_021dec84
#define ConstructResourceHandle target_0200138c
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
M2C_UNK ** ConstructResource(M2C_UNK **);
M2C_UNK ** ConstructWidget_0200dcd0(M2C_UNK **);
M2C_UNK ** DestructWidgetList_02011b80(M2C_UNK **);
M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
M2C_UNK ** DestructMenuWidget(M2C_UNK **);
M2C_UNK ** DestroySceneObject(M2C_UNK **);
M2C_UNK ** ConstructWithVtable_021df3fc(M2C_UNK **);
extern M2C_UNK UpdateScenePhase;
extern M2C_UNK target_021ed46c;
extern M2C_UNK target_021ed4cc;
extern M2C_UNK target_021ed53c;
extern s32 target_021a2d24;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
u8 GetSceneRecordProgress(M2C_UNK *, s32, s32);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * ConstructListControl(void *);
void * ConstructSceneBaseControls(void *, void *);
void * DestructSceneControlBaseMembers(void *, void *);
void * ConstructPromptSprite(void *);
void * ConstructSceneMenuControls(void *);
void * ConstructSceneTextWidget(void *);
void * ConstructMenuWidgetArrays(void *);
void * ConstructSceneArrays(void *);
void * SpriteWidgetConstructor(void *);
void * DestructWidget_021df430(void *);
void ConstructImageBuffer(void *);
void ConstructResourceHandle(void *);
void OperatorDelete_02002878(void *);
void ConstructPaletteResource(void *);
void ConstructSceneControlBase(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseMenuSceneResources(void *);

void * ConstructMenuListScene_021dee3c(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x23EA4);
    ConstructSceneBaseControls(arg0, &UpdateScenePhase);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021ed46c;
    M2C_FIELD(arg0, M2C_UNK **, 0x23EA4) = &target_021ed53c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021ed4cc;
    ConstructArrayElements(((void *)arg0) + 0x2C50, 5, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2CB4, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2D04, 2, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2D2C, 5, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2D90, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2DE0, 2, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2E08, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2E58, 0xB, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2F34, 2, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x2F5C, 0xE, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x3074, 4, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructSceneControlBase(((void *)arg0) + 0x30C4);
    ConstructSceneControlBase(((void *)arg0) + 0x30D8);
    ConstructImageBuffer(((void *)arg0) + 0x30EC);
    ConstructImageBuffer(((void *)arg0) + 0x3114);
    ConstructPaletteResource(((void *)arg0) + 0x313C);
    ConstructPaletteResource(((void *)arg0) + 0x3148);
    ConstructPaletteResource(((void *)arg0) + 0x3154);
    ConstructMenuWidgetArrays(((void *)arg0) + 0x3160);
    ConstructPromptSprite(((void *)arg0) + 0x3A28);
    ConstructSceneTextWidget(((void *)arg0) + 0x3BB8);
    ConstructSceneMenuControls(((void *)arg0) + 0x3FA8);
    ConstructMenuControlBaseB(((void *)arg0) + 0xF608);
    ConstructWithVtable_021df3fc(((void *)arg0) + 0xF6E0);
    ConstructMenuControlBaseB(((void *)arg0) + 0xF7B8);
    ConstructMenuControlBaseB(((void *)arg0) + 0xF890);
    ConstructMenuControlBaseB(((void *)arg0) + 0xF968);
    ConstructMenuControlBaseB(((void *)arg0) + 0xFA40);
    ConstructMenuControlBaseB(((void *)arg0) + 0xFB18);
    ConstructMenuControlBaseB(((void *)arg0) + 0xFBF0);
    ConstructMenuControlBaseB(((void *)arg0) + 0xFCC8);
    ConstructMenuControlBaseB(((void *)arg0) + 0xFDA0);
    ConstructMenuControlBaseB(((void *)arg0) + 0xFE78);
    ConstructMenuControlBaseB(((void *)arg0) + 0xFF50);
    ConstructMenuControlBaseB(((void *)arg0) + 0x10028);
    ConstructMenuControlBaseB(((void *)arg0) + 0x10100);
    ConstructArrayElements(((void *)arg0) + 0x101D8, 0xA, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x11038, 2, 0x17C, SpriteWidgetConstructor, DestructWidget_021df430);
    ConstructArrayElements(((void *)arg0) + 0x11330, 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x11D40, 0x22, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x14E20, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x153E0, 0x13, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x16F30, 0x10, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x18630, 0xF, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x19BC0, 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x1A5D0, 0xA, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x1B430, 0x4A, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x21E90, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x22A10, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x22FD0, 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(((void *)arg0) + 0x239E0);
    ConstructWidget_0200dcd0(((void *)arg0) + 0x23ABC);
    ConstructWidget_0200dcd0(((void *)arg0) + 0x23B84);
    ConstructWidget_0200dcd0(((void *)arg0) + 0x23C4C);
    ConstructWidget_0200dcd0(((void *)arg0) + 0x23D14);
    ConstructWidget_0200dcd0(((void *)arg0) + 0x23DDC);
    M2C_FIELD(arg0, s32 *, 0x2C40) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C44) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C48) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C4C) = 0;
    M2C_FIELD(arg0, u8 *, 0x2B38) = GetSceneRecordProgress(&target_021a2d24, 0, 0);
    M2C_FIELD(arg0, u8 *, 0x2B39) = GetSceneRecordProgress(&target_021a2d24, 0, 1);
    M2C_FIELD(arg0, u8 *, 0x2B3A) = GetSceneRecordProgress(&target_021a2d24, 0, 2);
    M2C_FIELD(arg0, u8 *, 0x2B3C) = GetSceneRecordProgress(&target_021a2d24, 1, 0);
    M2C_FIELD(arg0, u8 *, 0x2B3D) = GetSceneRecordProgress(&target_021a2d24, 2, 0);
    M2C_FIELD(arg0, s8 *, 0x2B3B) = (s8) (M2C_FIELD(arg0, u8 *, 0x2B3A) + (M2C_FIELD(arg0, u8 *, 0x2B38) + M2C_FIELD(arg0, u8 *, 0x2B39)));
    M2C_FIELD(arg0, s8 *, 0x2B4A) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B50) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C38) = 0;
    return arg0;
}

void * DestructMenuListScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021ed46c;
    M2C_FIELD(arg0, M2C_UNK **, 0x23EA4) = &target_021ed53c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021ed4cc;
    ReleaseMenuSceneResources(arg0);
    DestroySoundHandle(((void *)arg0) + 0x23E9C);
    DestroyMemberAt20(((void *)arg0) + 0x23E00);
    DestroySoundHandle(((void *)arg0) + 0x23DD4);
    DestroyMemberAt20(((void *)arg0) + 0x23D38);
    DestroySoundHandle(((void *)arg0) + 0x23D0C);
    DestroyMemberAt20(((void *)arg0) + 0x23C70);
    DestroySoundHandle(((void *)arg0) + 0x23C44);
    DestroyMemberAt20(((void *)arg0) + 0x23BA8);
    DestroySoundHandle(((void *)arg0) + 0x23B7C);
    DestroyMemberAt20(((void *)arg0) + 0x23AE0);
    DestroySoundHandle(((void *)arg0) + 0x23AA0);
    DestroyMemberAt20(((void *)arg0) + 0x23A04);
    DestroyArray(((void *)arg0) + 0x22FD0, 7, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x22A10, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x21E90, 8, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x1B430, 0x4A, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x1A5D0, 0xA, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x19BC0, 7, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x18630, 0xF, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x16F30, 0x10, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x153E0, 0x13, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x14E20, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x11D40, 0x22, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x11330, 7, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x11038, 2, 0x17C, DestructWidget_021df430);
    DestroyArray(((void *)arg0) + 0x101D8, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x10100);
    DestructWidgetList_02012908(((void *)arg0) + 0x10028);
    DestructWidgetList_02012908(((void *)arg0) + 0xFF50);
    DestructWidgetList_02012908(((void *)arg0) + 0xFE78);
    DestructWidgetList_02012908(((void *)arg0) + 0xFDA0);
    DestructWidgetList_02012908(((void *)arg0) + 0xFCC8);
    DestructWidgetList_02012908(((void *)arg0) + 0xFBF0);
    DestructWidgetList_02012908(((void *)arg0) + 0xFB18);
    DestructWidgetList_02012908(((void *)arg0) + 0xFA40);
    DestructWidgetList_02012908(((void *)arg0) + 0xF968);
    DestructWidgetList_02012908(((void *)arg0) + 0xF890);
    DestructWidgetList_02012908(((void *)arg0) + 0xF7B8);
    DestructWidgetList_02011b80(((void *)arg0) + 0xF6E0);
    DestructWidgetList_02012908(((void *)arg0) + 0xF608);
    DestructMenuWidget(((void *)arg0) + 0x3FA8);
    DestroySceneObject(((void *)arg0) + 0x3BB8);
    DestructWidget_0203a420(((void *)arg0) + 0x3A28);
    ConstructSceneArrays(((void *)arg0) + 0x3160);
    ConstructResource(((void *)arg0) + 0x3154);
    ConstructResource(((void *)arg0) + 0x3148);
    ConstructResource(((void *)arg0) + 0x313C);
    DestructImageBuffer(((void *)arg0) + 0x3114);
    DestructImageBuffer(((void *)arg0) + 0x30EC);
    DestructImageBufferC(((void *)arg0) + 0x30D8);
    DestructImageBufferC(((void *)arg0) + 0x30C4);
    DestroyArray(((void *)arg0) + 0x3074, 4, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2F5C, 0xE, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2F34, 2, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2E58, 0xB, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2E08, 4, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2DE0, 2, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2D90, 4, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2D2C, 5, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2D04, 2, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2CB4, 4, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2C50, 5, 0x14, DestructImageBufferC);
    DestructSceneControlBaseMembers(arg0, &UpdateScenePhase);
    return arg0;
}

void * DeletingDestructMenuListScene(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021ed46c;
    M2C_FIELD(arg0, M2C_UNK **, 0x23EA4) = &target_021ed53c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021ed4cc;
    ReleaseMenuSceneResources(arg0);
    DestroySoundHandle(((void *)arg0) + 0x23E9C);
    DestroyMemberAt20(((void *)arg0) + 0x23E00);
    DestroySoundHandle(((void *)arg0) + 0x23DD4);
    DestroyMemberAt20(((void *)arg0) + 0x23D38);
    DestroySoundHandle(((void *)arg0) + 0x23D0C);
    DestroyMemberAt20(((void *)arg0) + 0x23C70);
    DestroySoundHandle(((void *)arg0) + 0x23C44);
    DestroyMemberAt20(((void *)arg0) + 0x23BA8);
    DestroySoundHandle(((void *)arg0) + 0x23B7C);
    DestroyMemberAt20(((void *)arg0) + 0x23AE0);
    DestroySoundHandle(((void *)arg0) + 0x23AA0);
    DestroyMemberAt20(((void *)arg0) + 0x23A04);
    DestroyArray(((void *)arg0) + 0x22FD0, 7, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x22A10, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x21E90, 8, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x1B430, 0x4A, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x1A5D0, 0xA, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x19BC0, 7, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x18630, 0xF, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x16F30, 0x10, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x153E0, 0x13, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x14E20, 4, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x11D40, 0x22, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x11330, 7, 0x170, DestructWidget_02012898);
    DestroyArray(((void *)arg0) + 0x11038, 2, 0x17C, DestructWidget_021df430);
    DestroyArray(((void *)arg0) + 0x101D8, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)arg0) + 0x10100);
    DestructWidgetList_02012908(((void *)arg0) + 0x10028);
    DestructWidgetList_02012908(((void *)arg0) + 0xFF50);
    DestructWidgetList_02012908(((void *)arg0) + 0xFE78);
    DestructWidgetList_02012908(((void *)arg0) + 0xFDA0);
    DestructWidgetList_02012908(((void *)arg0) + 0xFCC8);
    DestructWidgetList_02012908(((void *)arg0) + 0xFBF0);
    DestructWidgetList_02012908(((void *)arg0) + 0xFB18);
    DestructWidgetList_02012908(((void *)arg0) + 0xFA40);
    DestructWidgetList_02012908(((void *)arg0) + 0xF968);
    DestructWidgetList_02012908(((void *)arg0) + 0xF890);
    DestructWidgetList_02012908(((void *)arg0) + 0xF7B8);
    DestructWidgetList_02011b80(((void *)arg0) + 0xF6E0);
    DestructWidgetList_02012908(((void *)arg0) + 0xF608);
    DestructMenuWidget(((void *)arg0) + 0x3FA8);
    DestroySceneObject(((void *)arg0) + 0x3BB8);
    DestructWidget_0203a420(((void *)arg0) + 0x3A28);
    ConstructSceneArrays(((void *)arg0) + 0x3160);
    ConstructResource(((void *)arg0) + 0x3154);
    ConstructResource(((void *)arg0) + 0x3148);
    ConstructResource(((void *)arg0) + 0x313C);
    DestructImageBuffer(((void *)arg0) + 0x3114);
    DestructImageBuffer(((void *)arg0) + 0x30EC);
    DestructImageBufferC(((void *)arg0) + 0x30D8);
    DestructImageBufferC(((void *)arg0) + 0x30C4);
    DestroyArray(((void *)arg0) + 0x3074, 4, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2F5C, 0xE, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2F34, 2, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2E58, 0xB, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2E08, 4, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2DE0, 2, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2D90, 4, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2D2C, 5, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2D04, 2, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2CB4, 4, 0x14, DestructImageBufferC);
    DestroyArray(((void *)arg0) + 0x2C50, 5, 0x14, DestructImageBufferC);
    DestructSceneControlBaseMembers(arg0, &UpdateScenePhase);
    OperatorDelete_02002878(arg0);
    return arg0;
}

