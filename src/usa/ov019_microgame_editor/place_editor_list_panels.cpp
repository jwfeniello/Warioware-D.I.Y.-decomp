typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/canvas.h"
#include "wwdiy/microgame_editor.h"

/* The scene as the receiver of its callbacks: its control base, at 0x38. */
struct SceneHead {
    u8 pad[0x38];
};
struct SceneControlBase {
    u8 entry;
};
struct EditorScene : SceneHead, SceneControlBase {};
typedef void (EditorScene::*EditorStep)();
typedef void (SceneControlBase::*ControlStep)();
/* Entry `index` of gMicrogameEditorCallbacks as a callback of the control base. */
#define EDITOR_CALLBACK(index) static_cast<ControlStep>(((EditorStep *)gMicrogameEditorCallbacks)[index])
#define SET_CALLBACK(slot, index) (*(ControlStep *)&(slot) = EDITOR_CALLBACK(index))
#define CLEAR_CALLBACK(slot) ((slot) = gNoCallback)
/* Entries of the table; the two lists have their own copies. */
#define EDITOR_CB_GRAB_SCROLL_BAR 22      /* GrabEditorScrollBar */
#define EDITOR_CB_DRAG_SCROLL_BAR 26      /* SetEditorListScrollFromTouchB */
#define EDITOR_CB_UPDATE_LIST_SCROLL 65   /* UpdateEditorListScroll */
#define EDITOR_CB_DRAG_SCROLL_BAR_2 66    /* SetEditorListScrollFromTouchB */
#define EDITOR_CB_PRESS_SCROLL_ARROWS 154 /* PressEditorScrollArrows */
#define EDITOR_CB_CLOSED_DRAG 28          /* SetEditorListScrollFromTouchA */
#define EDITOR_CB_CLOSED_PRESS_ARROWS 72  /* PressEditorScrollArrows */
#define EDITOR_CB_CLOSED_GRAB 73          /* GrabEditorScrollBar */
#define EDITOR_CB_CLOSED_DRAG_2 77        /* SetEditorListScrollFromTouchA */

extern "C" {
void PlaceDisplayObject(EditorControl *, short x, short y);
void SetEntryAnimation(EditorControl *, int state, int offset);
void SetControlVisibility(EditorPanel *, u8 visible);
void ClearMotion(u8 *motion);
void PushMotionKeyframe(u8 *motion, u16 time, short animation, short x, short y, u8 curve, u8 flags);
void PushShownMotionKeyframe(u8 *motion, u16 time, short animation, short x, short y, u8 curve);
void MovePositionIntoMotion(EditorControl *);
void MoveMotionIntoPosition(EditorControl *);
int GetEditorMaxScroll(MicrogameEditor *);

extern u8 gMicrogameEditorCallbacks[2048]; /* EditorStep[] */
extern EditorCallback gNoCallback;
extern const EditorButtonLayout gListControlALayout[7], gListControlBLayout[22];
}

/* listControlsB: [0]-[8] and [10]-[14] show the same picture 28 pixels apart
 * (probably the scroll bar's track), [9] and [15] are the parts that take the
 * touches, one for each place of the list. From [16] on the controls stand
 * still while the list scrolls. */
#define OPEN_SCROLL_BAR 9
#define CLOSED_SCROLL_BAR 15
#define FIRST_FIXED 16
#define SCROLL_LIGHT 20
#define LAST_CONTROL 21     /* placed by itself, not by key frames */
#define LAST_CONTROL_Y 50
#define LAST_CONTROL_Y_OPEN 34
#define ANIM_KEEP (-1)
/* How much lower the list ends when no set-up panel closes with it. */
#define LIST_DROP 56
#define MAX_TRACK_LENGTH 80

#pragma always_inline on
static inline bool CanScroll(MicrogameEditor *editor) { return GetEditorMaxScroll(editor) >= 1; }

/* Key frames of a control that slides 32 pixels to the left into its place. */
static inline void SlideFixedControl(EditorControl *control, const EditorButtonLayout *layout, short normal, short lit,
                                     short y)
{
    PushShownMotionKeyframe(control->animation, 0, normal, layout->x + 32, y, 4);
    PushShownMotionKeyframe(control->animation, 4, lit, layout->x, y, 4);
    PushShownMotionKeyframe(control->animation, 12, normal, layout->x, y, 4);
}

/* The same for a control that follows the list scroll. */
static inline void SlideScrolledControl(MicrogameEditor *editor, EditorControl *control,
                                        const EditorButtonLayout *layout, short normal, short lit, short y,
                                        int hiddenRows)
{
    PushShownMotionKeyframe(control->animation, 0, normal, layout->x + 32,
                            y - editor->listScroll * editor->scrollTrackLength / hiddenRows, 4);
    PushShownMotionKeyframe(control->animation, 4, lit, layout->x,
                            y - editor->listScroll * editor->scrollTrackLength / hiddenRows, 4);
    PushShownMotionKeyframe(control->animation, 12, normal, layout->x, layout->y + 148, 4);
}

static inline void HoldControl(EditorControl *control, const EditorButtonLayout *layout, short y)
{
    PushShownMotionKeyframe(control->animation, 0, ANIM_KEEP, layout->x, y, 4);
    PushShownMotionKeyframe(control->animation, 4, ANIM_KEEP, layout->x, y, 4);
}

static inline EditorControl *ListControlA(MicrogameEditor *editor, int i) { return &editor->listControlsA[i]; }

/* Places the list's two panels with its scroll bar and arrows. With `closing`
 * set (BeginEditorPanelCloseTransition) every control goes to the screen its
 * layout row names and slides in from the right, and scroll bar [15] takes the
 * touches; else all of them stand at their places on the main engine's screen
 * and [9] does. `closingSetup`: a set-up step's panel closes,
 * so the list stays 56 pixels higher. The scroll bar gets its travel from the
 * number of hidden rows, 4 pixels each up to 80, and is dark when nothing can
 * scroll. */
extern "C" void PlaceEditorListPanels(MicrogameEditor *editor, int closing, int closingSetup)
{
    int i;

    for (i = 0; i < 7; i++) {
        EditorControl *control = &editor->listControlsA[i];
        control->inputFlags &= ~CONTROL_ENABLED;
        PlaceDisplayObject(control, gListControlALayout[i].x, gListControlALayout[i].y);
    }
    for (i = 0; i < 22; i++) {
        EditorControl *control = &editor->listControlsB[i];
        control->inputFlags &= ~CONTROL_ENABLED;
        PlaceDisplayObject(control, gListControlBLayout[i].x, gListControlBLayout[i].y);
    }

    if (closing) {
        for (i = 0; i < 22; i++)
            editor->listControlsB[i].vramTarget = gListControlBLayout[i].engine | GRAPHICS_OBJ;
        editor->listControlsB[LAST_CONTROL].y = LAST_CONTROL_Y;
        SetEntryAnimation(&editor->listControlsB[LAST_CONTROL], 0, 0);
        SetEntryAnimation(&editor->listControlsA[0], 0, 0);
        editor->listControlsA[6].flags &= ~CONTROL_BUSY;
        SetEntryAnimation(&editor->listControlsA[6], 0, 2);
        SET_CALLBACK(editor->listControlsB[CLOSED_SCROLL_BAR].onPress, EDITOR_CB_CLOSED_GRAB);
        SET_CALLBACK(editor->listControlsB[CLOSED_SCROLL_BAR].callback74, EDITOR_CB_CLOSED_PRESS_ARROWS);
        SET_CALLBACK(editor->listControlsB[CLOSED_SCROLL_BAR].hold8C, EDITOR_CB_CLOSED_DRAG);
        SET_CALLBACK(editor->listControlsB[CLOSED_SCROLL_BAR].hold94, EDITOR_CB_CLOSED_DRAG_2);
        CLEAR_CALLBACK(editor->listControlsB[OPEN_SCROLL_BAR].onPress);
        CLEAR_CALLBACK(editor->listControlsB[OPEN_SCROLL_BAR].callback74);
        CLEAR_CALLBACK(editor->listControlsB[OPEN_SCROLL_BAR].hold8C);
        CLEAR_CALLBACK(editor->listControlsB[OPEN_SCROLL_BAR].hold94);
        CLEAR_CALLBACK(editor->listPanelA.onUpdate);
    } else {
        for (i = 0; i < 22; i++)
            editor->listControlsB[i].vramTarget = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
        editor->listControlsB[LAST_CONTROL].y = LAST_CONTROL_Y_OPEN;
        SetEntryAnimation(&editor->listControlsB[LAST_CONTROL], 0, 1);
        SetEntryAnimation(&editor->listControlsA[0], 0, 1);
        editor->listControlsA[6].flags |= CONTROL_BUSY;
        SetEntryAnimation(&editor->listControlsA[6], 0, 3);
        SET_CALLBACK(editor->listControlsB[OPEN_SCROLL_BAR].onPress, EDITOR_CB_GRAB_SCROLL_BAR);
        SET_CALLBACK(editor->listControlsB[OPEN_SCROLL_BAR].callback74, EDITOR_CB_PRESS_SCROLL_ARROWS);
        SET_CALLBACK(editor->listControlsB[OPEN_SCROLL_BAR].hold8C, EDITOR_CB_DRAG_SCROLL_BAR);
        SET_CALLBACK(editor->listControlsB[OPEN_SCROLL_BAR].hold94, EDITOR_CB_DRAG_SCROLL_BAR_2);
        CLEAR_CALLBACK(editor->listControlsB[CLOSED_SCROLL_BAR].onPress);
        CLEAR_CALLBACK(editor->listControlsB[CLOSED_SCROLL_BAR].callback74);
        CLEAR_CALLBACK(editor->listControlsB[CLOSED_SCROLL_BAR].hold8C);
        CLEAR_CALLBACK(editor->listControlsB[CLOSED_SCROLL_BAR].hold94);
        SET_CALLBACK(editor->listPanelA.onUpdate, EDITOR_CB_UPDATE_LIST_SCROLL);
    }

    SetControlVisibility(&editor->listPanelA, 1);
    SetControlVisibility(&editor->listPanelB, 1);
    editor->listPanelA.inputFlags &= ~CONTROL_ENABLED;
    editor->listPanelB.inputFlags &= ~CONTROL_ENABLED;
    ClearMotion(editor->listPanelA.animation);
    ClearMotion(editor->listPanelB.animation);
    if (closing) {
        PushMotionKeyframe(editor->listPanelA.animation, 0, ANIM_KEEP, 0, 0, 0, 0);
        PushMotionKeyframe(editor->listPanelA.animation, 16, ANIM_KEEP, 0, 0, 0, 1);
        PushMotionKeyframe(editor->listPanelA.animation, 28, ANIM_KEEP, 0, 0, 0, 1);
        PushMotionKeyframe(editor->listPanelB.animation, 0, ANIM_KEEP, 0, 0, 0, 0);
        PushMotionKeyframe(editor->listPanelB.animation, 16, ANIM_KEEP, 0, 0, 0, 1);
        PushMotionKeyframe(editor->listPanelB.animation, 28, ANIM_KEEP, 0, 0, 0, 1);
    } else {
        PushMotionKeyframe(editor->listPanelA.animation, 0, ANIM_KEEP, 0, 0, 0, 0);
        PushMotionKeyframe(editor->listPanelA.animation, 1, ANIM_KEEP, 0, 0, 0, 1);
        PushMotionKeyframe(editor->listPanelA.animation, 8, ANIM_KEEP, 0, 0, 0, 1);
        PushMotionKeyframe(editor->listPanelB.animation, 0, ANIM_KEEP, 0, 0, 0, 0);
        PushMotionKeyframe(editor->listPanelB.animation, 1, ANIM_KEEP, 0, 0, 0, 1);
        PushMotionKeyframe(editor->listPanelB.animation, 8, ANIM_KEEP, 0, 0, 0, 1);
    }

    int hiddenRows = editor->listRows - (editor->listRowOffset + editor->listVisibleRows);
    editor->scrollTrackLength = hiddenRows * 4;
    if (editor->scrollTrackLength > MAX_TRACK_LENGTH)
        editor->scrollTrackLength = MAX_TRACK_LENGTH;

    for (i = 0; i <= SCROLL_LIGHT; i++) {
        const EditorButtonLayout *layout = &gListControlBLayout[i];
        MovePositionIntoMotion(&editor->listControlsB[i]);
        if (closing) {
            /* The scroll bars and the light flash while they slide in. */
            short normal = ANIM_KEEP;
            short lit = ANIM_KEEP;
            switch (i) {
            case OPEN_SCROLL_BAR:
            case CLOSED_SCROLL_BAR:
                normal = 103;
                lit = 102;
                break;
            case SCROLL_LIGHT:
                normal = 99;
                lit = 100;
                break;
            }
            short y = layout->y + (closingSetup ? 0 : LIST_DROP);
            if (i >= FIRST_FIXED) {
                SlideFixedControl(&editor->listControlsB[i], layout, normal, lit, y);
            } else {
                SlideScrolledControl(editor, &editor->listControlsB[i], layout, normal, lit, y, hiddenRows);
                editor->listControlsB[i].y = editor->listScroll * editor->scrollTrackLength / hiddenRows;
            }
        } else {
            short y = i >= FIRST_FIXED ? layout->y - 16 : layout->y - 2;
            HoldControl(&editor->listControlsB[i], layout, y);
            if (i < FIRST_FIXED)
                editor->listControlsB[i].y = editor->listScroll * editor->scrollTrackLength / hiddenRows;
        }
    }

    SetEntryAnimation(&editor->listControlsB[OPEN_SCROLL_BAR], 0, CanScroll(editor) ? 0 : 2);
    SetEntryAnimation(&editor->listControlsB[CLOSED_SCROLL_BAR], 0, CanScroll(editor) ? 0 : 2);
    if (closing)
        editor->listControlsB[LAST_CONTROL].y = (closingSetup ? 0 : LIST_DROP) + LAST_CONTROL_Y;

    for (int i = 1; i <= 6; i++) {
        MovePositionIntoMotion(&editor->listControlsA[i]);
        if (closing) {
            short y = gListControlALayout[i].y;
            short endY = editor->scrollTrackLength + (y + 28);
            PushShownMotionKeyframe(ListControlA(editor, i)->animation, 0, ANIM_KEEP, gListControlALayout[i].x, y, 0);
            PushShownMotionKeyframe(ListControlA(editor, i)->animation, 4, ANIM_KEEP, gListControlALayout[i].x, y, 4);
            PushShownMotionKeyframe(ListControlA(editor, i)->animation, 12, ANIM_KEEP, gListControlALayout[i].x, endY,
                                    4);
        } else {
            short y = editor->scrollTrackLength + (gListControlALayout[i].y + 70);
            PushShownMotionKeyframe(ListControlA(editor, i)->animation, 0, ANIM_KEEP, gListControlALayout[i].x, y, 4);
            PushShownMotionKeyframe(ListControlA(editor, i)->animation, 1, ANIM_KEEP, gListControlALayout[i].x, y, 4);
            PushShownMotionKeyframe(ListControlA(editor, i)->animation, 4, ANIM_KEEP, gListControlALayout[i].x, y, 4);
        }
    }

    if (closing) {
        MoveMotionIntoPosition(&editor->controls2AC8[TOOLBAR_VIEW_BACK]);
        editor->controls2AC8[TOOLBAR_VIEW_BACK].inputFlags &= ~CONTROL_ENABLED;
        ClearMotion(editor->controls2AC8[TOOLBAR_VIEW_BACK].animation);
        PushMotionKeyframe(editor->controls2AC8[TOOLBAR_VIEW_BACK].animation, 0, ANIM_KEEP, 0, 0, 0, 1);
        PushMotionKeyframe(editor->controls2AC8[TOOLBAR_VIEW_BACK].animation, 20, ANIM_KEEP, 0, 0, 0, 0);
        PushMotionKeyframe(editor->controls2AC8[TOOLBAR_VIEW_BACK].animation, 28, ANIM_KEEP, 0, 0, 0, 0);
    }
}
