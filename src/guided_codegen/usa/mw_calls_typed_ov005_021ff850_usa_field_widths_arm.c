/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferSecondaryStatusIdleOrDone ov005_021ff850_usa_field_widths
#define PlaySoundEffectAlt target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ResetChannelRequest target_020186dc
#define AssertChannelStateMatches target_02018744
#define SetChannelRequestParams target_0201896c
#define SetChannelItemParams target_02018c48
#define RegisterChannelItem target_020199fc
#define RegisterPendingChannelItem target_02019c64
#define DrainChannelAndReset target_0201db08
#define HideTransferPromptControls target_020387d4
#define ReadTransferSelectionAndReply target_021e5a34
#define ReleaseTransferChannelItem target_021e6cbc
#define SetTransferPromptCallback target_021fc004
#define CloseTransferDialog target_021ff514
#define UpdateTransferChannelInfo target_021ff8f0
#define ResetTransferPromptState target_021ff934
#define ShowTransferErrorDialog target_021ffddc
#define GetTransferChannelStatus target_021ff998
#define GetTransferChannelChecked target_0201d91c
#define HasTransferField0C target_0201daf4
#define IsChannelIdle target_0201dc28
#define GetTransferStateByte target_0201dc54
#define GetTransferChannelMode target_0201dc78
#define GetActiveChannelMask_0201e1ac target_0201e1ac
#define RuntimeU32Div target_020b4174
#define HandleTransferPromptChoiceState target_021fe940
#define IsTransferIdleFlagClear target_0220286c
#define IsTransferWidgetActive target_02202b54
#define IsTransferWidgetInactive target_02202b90
#define CountActiveChannels target_0201e204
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 PlaySoundEffectAlt();
 SetSpriteAnimationIndex();
 SetControlVisibility();
 ResetChannelRequest();
 AssertChannelStateMatches();
 SetChannelRequestParams();
 SetChannelItemParams();
 RegisterChannelItem();
 RegisterPendingChannelItem();
 DrainChannelAndReset();
 HideTransferPromptControls();
 ReadTransferSelectionAndReply();
 ReleaseTransferChannelItem();
 SetTransferPromptCallback();
 CloseTransferDialog();
 UpdateTransferChannelInfo();
 ResetTransferPromptState();
 ShowTransferErrorDialog();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
extern s32 GetTransferChannelStatus();
extern void *target_021a2b34;
s32 GetTransferChannelChecked();
s32 HasTransferField0C();
s32 IsChannelIdle();
s32 GetTransferStateByte();
s32 GetTransferChannelMode();
s32 GetActiveChannelMask_0201e1ac();
s32 RuntimeU32Div();
s32 HandleTransferPromptChoiceState();
s32 IsTransferIdleFlagClear();
s32 IsTransferWidgetActive();
s32 IsTransferWidgetInactive();
u32 CountActiveChannels();

s32 IsTransferSecondaryStatusIdleOrDone(void *arg0) {
    s32 temp_r0;

    temp_r0 = VOL_FIELD(VOL_FIELD(arg0, void **, 0x28E7C), s32 *, 0x5C);
    switch(temp_r0){case 0:case 4:return 1; default:return 0;}
}
