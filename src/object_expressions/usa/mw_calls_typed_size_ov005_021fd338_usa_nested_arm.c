/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferModeTilemap ov005_021fd338_usa_nested
#define ReleaseTransferLists target_021fd420
#define SetTransferWidgetAnimations target_022025a8
#define SetControlVisibility target_0200ea20
#define DrawTransferModeTilemap target_021fb9c4
#define ShowTransferChoiceWidgets_021fd478 target_021fd478
#define ResetTransferWidgets4At94AC target_021fdb18
#define RefreshTransferPanelEntrySprites target_02201b00_a2906135866
#define SetTransferPromptEnabled target_02201bec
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

typedef struct { u32 words[2]; } GameWords2;
extern s32 ReleaseTransferLists(s32);
extern s32 SetTransferWidgetAnimations(s32, s32);
extern u8 target_022055f8[];
extern void SetControlVisibility(void *, s32);
extern void DrawTransferModeTilemap(void *);
extern void ShowTransferChoiceWidgets_021fd478(void *);
extern void ResetTransferWidgets4At94AC(void *);
extern void RefreshTransferPanelEntrySprites(void *, void *, GameWords2);
extern void SetTransferPromptEnabled(void *, s32, s8);

void ShowTransferModeTilemap(void * arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13) {
    struct Node_94ac { u8 prefix[1104]; u8 value; };

    *(u32 *)((((u32)arg0) + 0x28e48)) = arg1;
    *(u32 *)((((u32)arg0) + 0x28e4c)) = arg2;
    *(u32 *)((((u32)arg0) + 0x28e50)) = arg3;
    *(u32 *)((((u32)arg0) + 0x28e54)) = arg4;
    *(u32 *)((((u32)arg0) + 0x28e58)) = arg5;
    *(u32 *)((((u32)arg0) + 0x28e5c)) = arg6;
    *(u8 *)((((u32)arg0) + 0x28e60)) = (u8)(arg7);
    *(u32 *)((((u32)arg0) + 0x28e64)) = arg8;
    *(u32 *)((((u32)arg0) + 0x28e68)) = arg9;
    *(u32 *)((((u32)arg0) + 0x28e6c)) = arg10;
    *(u32 *)((((u32)arg0) + 0x28e70)) = arg11;
    *(u32 *)((((u32)arg0) + 0x28e74)) = arg12;
    *(u32 *)((((u32)arg0) + 0x28e78)) = arg13;
    *(u32 *)((((u32)arg0) + 0x28d50)) = 1;
    DrawTransferModeTilemap((void *)(((u32)arg0)));
    SetTransferWidgetAnimations(((u32)arg0), 1);
    ResetTransferWidgets4At94AC((void *)(((u32)arg0)));
    SetControlVisibility((void *)((((u32)arg0) + 0x93d4)), 1);
    *(u8 *)((((u32)arg0) + 0x25a1)) = 1;
    SetTransferPromptEnabled((void *)(((u32)arg0)), 1, (s8)(0));
    GameWords2 value1 = *(GameWords2 *)(((u32)target_022055f8));
    RefreshTransferPanelEntrySprites((void *)(((u32)arg0)), (void *)((((u32)((u8 *)((struct Node_94ac *)((u8 *)arg0 + 38060)) + 1104)))), value1);
    u32 value2 = *(u32 *)((((u32)arg0) + 0x28e7c));
    ReleaseTransferLists(value2);
    ShowTransferChoiceWidgets_021fd478((void *)(((u32)arg0)));
}

