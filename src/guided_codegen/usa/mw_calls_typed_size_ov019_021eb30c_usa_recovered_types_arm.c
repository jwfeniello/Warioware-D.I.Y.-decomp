/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorListScroll ov019_021eb30c_usa_recovered_types
#define SetEntryAnimationIfChanged target_02011994
#define gKeyInput target_020c975c
#define ClampInt_021e93b8 target_021e93b8
#define _s32_div_f target_020b3f68
#define PlaySoundOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The key input state: +0 keys held, +8 keys repeating, +0x78 nonzero
 * while key input is read. */
extern u8 gKeyInput[];
#define KEYS_ENABLED (*(u8 *)(gKeyInput + 0x78))
#define KEYS_HELD (*(s32 *)(gKeyInput + 0))
#define KEYS_REPEAT (*(s32 *)(gKeyInput + 8))
/* DS key bits: B, up, down, X. */
#define KEY_B 0x2
#define KEY_UP 0x40
#define KEY_DOWN 0x80
#define KEY_X 0x400

s32 _s32_div_f(s32, s32);
void PlaySoundOnce(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void SetEntryAnimationIfChanged(EditorControl *, s32, s32);
void ClampInt_021e93b8(s32 *, s32, s32);
void LoadEditorPanelTiles_Surface25A0(MicrogameEditor *, s32, s32, s32, s32);
void LoadEditorPanelTiles_Surface25C8(MicrogameEditor *, s32, s32, s32, s32);

/* listControlsB[9] and [15] are the scroll arrows, [20] lights up while
 * the list moves; [0]-[15] are moved with the scroll position. */
#define ARROW_UP listControlsB[9]
#define ARROW_DOWN listControlsB[15]
#define SCROLL_LIGHT listControlsB[20]
#define SCROLLED_CONTROLS 16

/* Per-frame scroll of the rule list while `panel` is shown and no panel
 * transition runs: unless an arrow is held by the stylus, X or up scrolls
 * up a row and B or down scrolls down, and the arrows show their pressed
 * animation while one of those keys is held. Clamps listScrollTarget,
 * then moves listScroll one row towards it: moves the 16 scrolled
 * controls, the item panels (ruleItemPanel, confirmPanel, panel117F0,
 * panel11A38) and reloads the visible tile rows, lights the scroll light
 * for 16 frames and plays sound 0xD3 on sound29E0. When the scroll is at
 * rest it counts the light down and stops the sound. The bit tests keep
 * the shift form of the generated source. */
void UpdateEditorListScroll(MicrogameEditor *editor, EditorPanel *panel) {
    s32 step;
    s32 maxScroll;
    s32 held;
    s32 repeat;
    s32 i;
    u32 timer;
    s32 target;
    s32 scroll;
    s32 rowOffset;
    s32 visibleRows;

    if ((((u32) (editor->listPanelA.flags << 0x18) >> 0x1F) == 0) && (((u32) (editor->control.flags << 0x18) >> 0x1F) == 0) && (((u32) (panel->flags << 0x1C) >> 0x1F) != 0)) {
        maxScroll = editor->listRows - (editor->listRowOffset + editor->listVisibleRows);
        if (maxScroll > 0) {
            if ((((u32) (editor->ARROW_DOWN.touchState << 0x19) >> 0x1F) == 0) && (((u32) (editor->ARROW_UP.touchState << 0x19) >> 0x1F) == 0)) {
                if (KEYS_ENABLED != 0) {
                    held = KEYS_HELD;
                } else {
                    held = 0;
                }
                if (KEYS_ENABLED != 0) {
                    repeat = KEYS_REPEAT;
                } else {
                    repeat = 0;
                }
                if ((repeat & KEY_UP) || (repeat & KEY_X)) {
                    editor->listScrollTarget -= 1;
                }
                if ((repeat & KEY_DOWN) || (repeat & KEY_B)) {
                    editor->listScrollTarget += 1;
                }
                if (held & (KEY_X | KEY_DOWN | KEY_UP | KEY_B)) {
                    SetEntryAnimationIfChanged(&editor->ARROW_UP, 0, 1);
                    SetEntryAnimationIfChanged(&editor->ARROW_DOWN, 0, 1);
                } else {
                    SetEntryAnimationIfChanged(&editor->ARROW_UP, 0, 0);
                    SetEntryAnimationIfChanged(&editor->ARROW_DOWN, 0, 0);
                }
            }
            ClampInt_021e93b8(&editor->listScrollTarget, 0, editor->listRows - (editor->listRowOffset + editor->listVisibleRows));
            if (editor->listScroll == editor->listScrollTarget) {
                timer = editor->scrollLightTimer - 1;
                editor->scrollLightTimer = timer;
                if (timer == 0) {
                    SetEntryAnimationIfChanged(&editor->SCROLL_LIGHT, 0, 0);
                }
                StopSoundHandle_02005be0(editor->sound29E0, 0);
            }
            target = editor->listScrollTarget;
            scroll = editor->listScroll;
            if (scroll != target) {
                step = target - scroll;
                ClampInt_021e93b8(&step, -1, 1);
                i = 0;
                editor->listScroll += step;
                do {
                    s32 value = (s16) _s32_div_f(editor->listScroll * editor->scrollTrackLength, maxScroll);
                    editor->listControlsB[i].y = value;
                    i += 1;
                } while (i <= SCROLLED_CONTROLS - 1);
                ClampInt_021e93b8(&editor->listScrollTarget, 0, editor->listRows - (editor->listRowOffset + editor->listVisibleRows));
                editor->ruleItemPanel.originY = (0 - editor->listScroll) * 8;
                editor->confirmPanel.originY = (s16) ((0 - editor->listScroll) * 8);
                editor->panel117F0.originY = (0 - editor->listScroll) * 8;
                editor->panel11A38.originY = (s16) ((0 - editor->listScroll) * 8);
                rowOffset = editor->listRowOffset;
                if (rowOffset != 0) {
                    LoadEditorPanelTiles_Surface25C8(editor, 0x27, 1, editor->listScroll, rowOffset);
                }
                visibleRows = editor->listVisibleRows;
                if (visibleRows != 0) {
                    LoadEditorPanelTiles_Surface25A0(editor, 0x17, 1, editor->listScroll + editor->listRowOffset, visibleRows);
                }
                SetEntryAnimationIfChanged(&editor->SCROLL_LIGHT, 0, 1);
                editor->scrollLightTimer = 0x10;
                PlaySoundOnce(editor->sound29E0, 0xD3);
            }
        }
    }
}
