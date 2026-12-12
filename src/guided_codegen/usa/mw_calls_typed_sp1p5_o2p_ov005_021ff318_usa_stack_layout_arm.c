/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferWidgetsAndRefresh ov005_021ff318_usa_stack_layout
#define ResetTransferWidgets10AtE3FC target_021fecd8
#define UpdateTransferChoiceWidgets target_02201a5c
#define RegisterChannelItem target_020199fc
#define RegisterPendingChannelItem target_02019c64
#define GetTransferChannelChecked target_0201d91c
#define HasTransferField0C target_0201daf4
#define GetTransferChannelMode target_0201dc78
#define RuntimeU32Div target_020b4174
#define HandleTransferPromptChoiceState target_021fe940
#define GetActiveChannelMask_0201e1ac target_0201e1ac
#define CountActiveChannels target_0201e204
#define GetTransferStateByte target_0201dc54
#define ReadTransferSelectionAndReply target_021e5a34
#define PlaySoundEffectAlt target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ResetChannelRequest target_020186dc
#define AssertChannelStateMatches target_02018744
#define SetChannelRequestParams target_0201896c
#define SetChannelItemParams target_02018c48
#define ReleaseTransferChannelItem target_021e6cbc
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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2b84;
extern s32 target_021a2bc8;
extern u64 target_020b4174_pair();
extern void *target_021a2b34;
s32 RegisterChannelItem(void *, void *);
s32 RegisterPendingChannelItem(void *, void *);
s32 GetTransferChannelChecked(void *);
s32 HasTransferField0C(void *);
s32 GetTransferChannelMode(void *);
s32 RuntimeU32Div(s32, s32);
s32 HandleTransferPromptChoiceState(void *, s32, s32, s32);
u32 GetActiveChannelMask_0201e1ac(void *, s32);
u32 CountActiveChannels(void *);
u8 GetTransferStateByte(void *);
u8 ReadTransferSelectionAndReply(void *, s32);
void PlaySoundEffectAlt(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);
void ResetChannelRequest(void *);
void AssertChannelStateMatches(void *, s32);
void SetChannelRequestParams(void *, void *, s32);
void SetChannelItemParams(void *, void *, s32);
void ReleaseTransferChannelItem(void *);
void ResetTransferWidgets10AtE3FC(void *);
void target_021fee74(void *, s32);
void UpdateTransferChoiceWidgets(void *, void *, s32, s32);

s32 ResetTransferWidgetsAndRefresh(void *arg0, s32 arg1, s32 arg2) {
  s32 var_ip;
  s32 var_r3;

  var_r3 = 0;
  for (var_ip = 0; var_ip < 10; var_ip++) {
    if (arg1 == ((var_ip * 0x170) + (s32)(arg0 + 0xe3fc))) {
      var_r3 = var_ip;
      break;
    }
  }
  if (var_r3 == target_021a2bc8) {
    return 0;
  }
  target_021a2bc8 = var_r3;
  target_021a2b84 = -1;
  ResetTransferWidgets10AtE3FC(arg0);
  UpdateTransferChoiceWidgets(arg0, (void *)arg1, 1, 1);
  target_021fee74(arg0, arg2);
  return 1;
}
