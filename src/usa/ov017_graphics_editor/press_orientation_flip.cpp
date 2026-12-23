#include "wwdiy/graphics_editor.h"
#include "wwdiy/scene.h"
#include "wwdiy/widget.h"

extern "C" {
void ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, unsigned char, int, int),
    ShowTimedButtonHint(GraphicsEditor *, GraphicsWidget *, int hint, int),
    ApplyGraphicsSelection(GraphicsEditor *), FinishGraphicsToolStep_021f4ea4(GraphicsEditor *),
    ClearMotion(unsigned char *motion),
    PushMotionKeyframe(unsigned char *motion, unsigned short time, short animation, short x, short y,
                       unsigned char curve, unsigned char flags),
    OpenEditorSubPanelForMode(GraphicsEditor *, GraphicsWidget *);
int NNS_G2dGetAnimSequenceByIdx(int bank, unsigned short index), GetAnimationFrameCount(int sequence);
extern SceneCallback gPaintScreenCallbacks[];
}
/* The scene's animation bank, for the tool icon. */
#define SPRITE_ANIMATIONS(editor) (*(int *)((unsigned char *)(editor) + 0x24D4))
/* Entries of gPaintScreenCallbacks that are OpenEditorSubPanelForMode. */
#define PAINT_OPEN_SUB_PANEL_FLIPPED 68
#define PAINT_OPEN_SUB_PANEL_FLIPPED_BACK 109

/* The flip button of the orientation prompt: mirrors the stamp (tool 6),
 * the character (7) or the palette's pattern. The dancing man on the prompt
 * and on the tool panel turns round: `turn` is the animation of the turn,
 * `stand` the one he keeps. */
extern "C" void PressOrientationFlip(GraphicsEditor *editor, GraphicsWidget *button) {
    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        ShowTimedButtonHint(editor, button, 1, 0);
        break;
    case GRAPHICS_TOOL_TEXT:
        ShowTimedButtonHint(editor, button, 2, 0);
        break;
    default:
        ShowTimedButtonHint(editor, button, 0, 0);
        break;
    }
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    unsigned char mirrored = editor->optionToggle;
    int rotation = editor->optionValue;
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        mirrored = editor->stampFlip;
        rotation = editor->stampRotation;
        break;
    case GRAPHICS_TOOL_TEXT:
        mirrored = editor->textToggle;
        rotation = editor->textValue;
        break;
    }
    if (mirrored == 0) {
        short turn = rotation * 4 + 0x4a;
        short stand = rotation * 4 + 0x48;
        int frames = GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(SPRITE_ANIMATIONS(editor), turn));
        for (int i = 0; i < 2; i++) {
            GraphicsWidget *icon = i == 0 ? &editor->subPanelWidgets[2] : &editor->toolPanel[3];
            ClearMotion(icon->motion);
            PushMotionKeyframe(icon->motion, 0, turn, 0, 0, 0, 1);
            PushMotionKeyframe(icon->motion, 8, -1, 0, 0, 0, 9);
            PushMotionKeyframe(icon->motion, frames, stand, 0, 0, 0, 1);
            if (i == 1) {
                OpenEditorSubPanelForMode(editor, icon);
                SceneCallback opened = gPaintScreenCallbacks[PAINT_OPEN_SUB_PANEL_FLIPPED];
                opened.adjust -= SCENE_CALLBACK_ADJUST;
                *(SceneCallback *)&icon->callbackA4 = opened;
            }
        }
    } else {
        short turn = rotation * 4 + 0x49;
        short stand = rotation * 4 + 0x47;
        int frames = GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(SPRITE_ANIMATIONS(editor), turn));
        for (int i = 0; i < 2; i++) {
            GraphicsWidget *icon = i == 0 ? &editor->subPanelWidgets[2] : &editor->toolPanel[3];
            ClearMotion(icon->motion);
            PushMotionKeyframe(icon->motion, 0, turn, 0, 0, 0, 1);
            PushMotionKeyframe(icon->motion, 8, -1, 0, 0, 0, 9);
            PushMotionKeyframe(icon->motion, frames, stand, 0, 0, 0, 1);
            if (i == 1) {
                OpenEditorSubPanelForMode(editor, icon);
                SceneCallback opened = gPaintScreenCallbacks[PAINT_OPEN_SUB_PANEL_FLIPPED_BACK];
                opened.adjust -= SCENE_CALLBACK_ADJUST;
                *(SceneCallback *)&icon->callbackA4 = opened;
            }
        }
    }
    switch (editor->toolGroup.selected) {
    case GRAPHICS_TOOL_STAMP:
        editor->stampFlip = editor->stampFlip == 0;
        break;
    case GRAPHICS_TOOL_TEXT:
        editor->textToggle = editor->textToggle == 0;
        break;
    default:
        editor->optionToggle = editor->optionToggle == 0;
        break;
    }
}
