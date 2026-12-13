/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleTransferChoiceAndPlaySound ov005_021fdb5c_usa_register_args
#define ResetTransferPromptState target_021ff934
#define gMpMgr target_021a2b34
#define PlaySoundEffectAlt target_02005bb0
#define RequestChannelClose_0201dd94 target_0201dd94
#define RequestChannelTransition target_0201def8
#define ShowTransferChoiceWidgets_021fd478 target_021fd478
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u32 ResetTransferPromptState(u32);
extern u8 gMpMgr[];
extern void PlaySoundEffectAlt();
extern void RequestChannelClose_0201dd94(u32);
extern void RequestChannelTransition(u32);
extern void ShowTransferChoiceWidgets_021fd478(u32);

void ToggleTransferChoiceAndPlaySound(void * arg0) {
    u8 value0;
    u32 value1;
    value0 = *(u8 *)((((u32)arg0) + 0x25a1));
    value1 = *(u32 *)(((u32)gMpMgr));
    if ((value0 != 0)) {
        RequestChannelClose_0201dd94(value1);
    } else {
        RequestChannelTransition(value1);
    }
    ResetTransferPromptState(((u32)arg0));
    PlaySoundEffectAlt(((u8 *)(((u8 *)(arg0) + 0x3b80)) + 0x48000), 15);
    ShowTransferChoiceWidgets_021fd478(((u32)arg0));
    return;
}
