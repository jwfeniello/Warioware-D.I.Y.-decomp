/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetPackedLength ov005_02203820_usa_record_access
#define DoNothing_02027bb4 target_02027bb4
#define IsValidArchiveHeader target_0202da58
#define FindRecordSlotIndex target_0202daa4
#define OS_CreateThread target_02093140
#define WakeThreadLocked target_020934dc
#define IsTransferPromptFinished target_02203400
#define DestructTransferScene target_021dfbe0
#define DeletingDestructTransferScene target_021e026c
#define GetTransferBuffer_02202904 target_02202904
#define GetVectorLastElementPtr target_0200fff4
#define RequestSceneMode target_02002298
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateWidgetAbsolutePosition target_0200dffc
#define SetControlVisibility target_0200ea20
#define SetModeIndicatorControlsVisibility target_021fa520
#define ShowTransferModePanelLayout target_021fa784
#define ProcessTransferCompressionBuffer target_022032f0
#define ReleaseTransferBufferLock target_02203438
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206794;
extern M2C_UNK target_022067d4;
extern M2C_UNK target_02206814;
extern M2C_UNK target_02206854;
extern M2C_UNK target_02206894;
extern M2C_UNK target_02206928;
extern M2C_UNK target_022069a8;
extern M2C_UNK target_02206a28;
extern M2C_UNK target_02206c38;
extern M2C_UNK target_02206cf8;
extern M2C_UNK target_02206db8;
extern M2C_UNK target_02207070;
extern M2C_UNK target_02207630;
extern M2C_UNK target_02207c30;
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a2c24;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2cac;
s32 DoNothing_02027bb4(void);
s32 IsValidArchiveHeader(void *);
s32 FindRecordSlotIndex(void *, void *);
s32 OS_CreateThread(void *, M2C_UNK *, s32, void *, s32, s32);
s32 WakeThreadLocked(void *);
s32 IsTransferPromptFinished(void *);
void * DestructTransferScene(void *);
void * DeletingDestructTransferScene(void *);
void * GetTransferBuffer_02202904(void *, void **, s32 *);
void *** GetVectorLastElementPtr(M2C_UNK *);
void RequestSceneMode(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void UpdateWidgetAbsolutePosition(void);
void SetControlVisibility(void *, s32);
void SetModeIndicatorControlsVisibility(void *, s32);
void ShowTransferModePanelLayout(void *, u32);
void ProcessTransferCompressionBuffer(void *);
void ReleaseTransferBufferLock(void *);

u32 GetPackedLength(void *arg0) {
    if (((u32) (M2C_FIELD(arg0, s32 *, 0) << 0x1F) >> 0x1F) == 0) {
        return (u32) (M2C_FIELD(arg0, u8 *, 0) << 0x18) >> 0x19;
    }
    return M2C_FIELD(arg0, u32 *, 4);
}
