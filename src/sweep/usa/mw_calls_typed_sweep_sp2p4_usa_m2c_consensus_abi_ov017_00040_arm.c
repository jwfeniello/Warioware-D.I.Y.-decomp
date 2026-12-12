/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CycleGraphicsSubModeButton ov017_021ea8ec_usa_m2c_consensus_abi_sweep_sp2p4_byte
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define WrapValueToRange target_021e98b0
#define BuildTextToolImage target_021f0d50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/graphics_editor.h"
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
#define REMAINDER(a, b) SECOND_REG(target_020b3f68_pair((a), (b)))

extern u64 target_020b3f68_pair();
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void WrapValueToRange(s32 *, s32, s32);
void BuildTextToolImage(void *, s32);

/* Text tool button: steps textCharSet through 0-2, rebuilds the text tool
 * panel (021f0d50) and plays the button and prompt for the new value. The
 * button animation, (textCharSet + 2) % 3 * 2 + 1, starts from the previous
 * value; the remainder comes from an explicit call of the division routine
 * (target_020b3f68_pair returns its r1), since "%" compiles differently. */
void CycleGraphicsSubModeButton(GraphicsEditor *editor, s32 button) {
    s32 charSet;

    editor->textCharSet++;
    WrapValueToRange(&editor->textCharSet, 0, 2);
    BuildTextToolImage(editor, 0x38);
    charSet = editor->textCharSet;
    ActivateButtonAndPlaySound(editor, (void *) button, 0U, (REMAINDER(charSet + 2, 3) * 2) + 1, charSet);
    AnimatePromptTextFromTable(editor, (void *) button, editor->textCharSet, 0);
}
