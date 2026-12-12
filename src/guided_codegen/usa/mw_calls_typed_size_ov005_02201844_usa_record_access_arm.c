/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteFlags ov005_02201844_usa_record_access
#define PlaySoundEffect target_02005ba4
#define SeekControlAnimationToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define UpdatePreviewWorker target_0202c054
#define GetLatestDate target_0202d3c4
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define IsSaveRecordMatch target_02040094
#define StartWidgetFadeInAnimation target_02042710
#define CopyRecordPreviewTiles target_02042790
#define IsTransferReceiveModeActive target_021ea9f4
#define GetTransferRecordSlotAtOffset target_021f5b68
#define SetTransferSelectionControlVisibility target_02201cac
#define LoadTransferSelectionPreview target_02202018
#define OpenTransferRecordEntryPreview target_022021d4
#define RequestTransferPreviewRefresh target_022022b0
#define GetTransferBuffer_02202904 target_02202904
#define IsTransferWidgetActive target_02202b54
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_02203aac;
extern M2C_UNK target_02205fa0;
extern s32 PlaySoundEffect();
extern s32 SeekControlAnimationToEnd();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 AttachChildToVector_02010eb0();
extern s32 SetSpriteAnimParams();
extern s32 SetEntryAnimation();
extern s32 UpdatePreviewWorker();
extern s32 GetLatestDate();
extern s32 ComputeRecordChecksum();
extern s32 ComputeSaveRecordChecksum();
extern s32 IsSaveRecordMatch();
extern s32 StartWidgetFadeInAnimation();
extern s32 CopyRecordPreviewTiles();
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 target_021a2d24;
extern s32 IsTransferReceiveModeActive();
extern s32 GetTransferRecordSlotAtOffset();
extern s32 SetTransferSelectionControlVisibility();
extern s32 LoadTransferSelectionPreview();
extern s32 OpenTransferRecordEntryPreview();
extern s32 RequestTransferPreviewRefresh();
extern s32 GetTransferBuffer_02202904();
extern s32 IsTransferWidgetActive();
extern void *target_021a2b90;

void SetSpriteFlags(void *arg0, s32 arg1) {
M2C_FIELD(arg1, u8 *, 0x20) &= ~0x20;
    M2C_FIELD(arg1, u8 *, 0x20) |= 0x80;
}
