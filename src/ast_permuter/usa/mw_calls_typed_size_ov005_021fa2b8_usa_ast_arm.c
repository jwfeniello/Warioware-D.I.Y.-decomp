/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPromptCallbackSetFlag ov005_021fa2b8_usa_ast
#define SetTransferPromptCallback target_021fc004_a2268080218
#define GetTransferContext_020263b8 target_020263b8
#define strcmp target_020ab570
#define IsTransferReceiveModeActive target_021ea9f4
#define GetMessageString target_0200c3cc
#define ConfigurePromptWindow_020386ec target_020386ec
#define WriteEditedText_0203b55c target_0203b55c
#define MemCopyAsm target_020956d8
#define SetTransferMenuAction target_021f8598
#define UpdateTransferEntryScrollAnimation target_021f8c80
#define HideTransferPromptAndRestart target_021fbd50
#define ShowTransferMenuPrompt target_021fcb2c
#define CloseTransferDialog target_021ff514
#define SetTransferSlotEnabled target_0220185c
#define UpdateTransferChoiceWidgets target_02201a5c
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK * GetTransferContext_020263b8(void);
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022053a0;
extern M2C_UNK target_022053d8;
extern M2C_UNK target_022053e0;
extern M2C_UNK target_022053e8;
extern s32 target_021a2760;
extern s32 target_021a2b84;
extern s32 target_021a2bc8;
extern s8 target_021a2b5f;
extern void *target_021a2b90;
s32 strcmp(u8 *, u8 *);
s32 IsTransferReceiveModeActive(void *);
s8 * GetMessageString(M2C_UNK *, s32);
void ConfigurePromptWindow_020386ec(void *, void *, s32, s32);
void WriteEditedText_0203b55c(void *, u8 *, s32);
void MemCopyAsm(void *, u32, u32);
void SetTransferMenuAction(void *, s32);
void UpdateTransferEntryScrollAnimation(void *, s32);
void HideTransferPromptAndRestart(void *, s32, u8, s32, s32);
void target_021fc004(void *, s32, s32, s32);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);
void CloseTransferDialog(void *, s32);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void UpdateTransferChoiceWidgets(void *, void *, s32, s32);


void SetTransferPromptCallbackSetFlag(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  *((u8 *) (((u8 *) arg0) + 0x264C)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x264C))) | 0x80);
  *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x900));
  *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x904))) - 0x70;
  SetTransferPromptCallback(arg0, 1, local_0_2);
}



