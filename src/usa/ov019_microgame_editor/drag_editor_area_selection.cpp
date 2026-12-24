typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/key_input.h"

extern "C" {
extern KeyInput gKeyInput;
extern u8 gTouchInput[]; /* touch input state */
int GetTouchXOnDisplayObject(EditorControl *);
int GetTouchYOnDisplayObject(EditorControl *);
unsigned short *GetTouchHistoryEntry(u8 *input, int touch);
int GetTouchYInEditorControl(EditorControl *, int touch);
void SnapEditorRegionToGrid(MicrogameEditor *);
void SetMicrogameObjectPosAndUpdateOthers(MicrogameRuntime *, int object, int x, int y);
void SubmitMicrogameObjectPosition(MicrogameRuntime *, int object, int art, int frame);
void ResetEditorIdleTimer(MicrogameEditor *);
}

#define KEY_R 0x100
#define KEY_L 0x200
/* Added to the touch offset on the stage control to give area
 * coordinates; probably the stage's position on the screen. */
#define STAGE_ORIGIN_X 96
#define STAGE_ORIGIN_Y 64

/* Bit 6 of touchState, CONTROL_HELD. */
struct TouchFlags { u8 low : 6, held : 1, high : 1; };

#pragma always_inline on
static inline int HeldKeys() { return gKeyInput.enabled ? gKeyInput.held : 0; }
/* The x twin of GetTouchYInEditorControl. */
static inline int GetTouchXInEditorControl(EditorControl *control, int touch) {
    short left = control->screenX;
    return (short)(GetTouchHistoryEntry(gTouchInput, touch)[0] - left);
}
/* How far the stylus moved since the frame before. */
static inline int GetTouchDeltaX(int touch) {
    return (short)(GetTouchHistoryEntry(gTouchInput, touch)[0] - GetTouchHistoryEntry(gTouchInput, touch + 1)[0]);
}
static inline int GetTouchDeltaY(int touch) {
    return (short)(GetTouchHistoryEntry(gTouchInput, touch)[1] - GetTouchHistoryEntry(gTouchInput, touch + 1)[1]);
}
static inline short SnapToGrid(int value) { return (value + 4) & ~7; }
static inline int ObjectX(const MicrogameObject *object) { return object->x; }
static inline int ObjectY(const MicrogameObject *object) { return object->y; }

/* Drag handler of the stage where an area is drawn
 * (BeginOrMoveEditorRectSelection starts the drag). A new area stretches to
 * the stylus and snaps to the 8-pixel grid while L or R is held. An area that
 * is being moved keeps its size: it goes where the stylus is, from
 * areaMoveStart, and its top left corner snaps to the grid while L or R is
 * held. The previewed object moves along (a start or jump area) or takes it as
 * the area it roams in. Resets the idle timer. */
extern "C" void DragEditorAreaSelection(MicrogameEditor *editor, EditorControl *stage) {
    if (!((TouchFlags *)&stage->touchState)->held || !editor->motionPreview)
        return;
    if (!editor->areaMoving) {
        editor->areaRight = GetTouchXOnDisplayObject(stage) + STAGE_ORIGIN_X;
        editor->areaBottom = GetTouchYOnDisplayObject(stage) + STAGE_ORIGIN_Y;
        if (HeldKeys() & (KEY_L | KEY_R))
            SnapEditorRegionToGrid(editor);
    } else {
        int touch = stage->touchIndex;
        {
            int offset = stage->left54;
            editor->areaLeft = editor->areaMoveStart[0] + GetTouchXInEditorControl(stage, touch) - offset;
        }
        {
            int offset = stage->left54;
            editor->areaRight = editor->areaMoveStart[2] + GetTouchXInEditorControl(stage, touch) - offset;
        }
        {
            int offset = stage->top56;
            editor->areaTop = editor->areaMoveStart[1] + GetTouchYInEditorControl(stage, touch) - offset;
        }
        {
            int offset = stage->top56;
            editor->areaBottom = editor->areaMoveStart[3] + GetTouchYInEditorControl(stage, touch) - offset;
        }
        if (HeldKeys() & (KEY_L | KEY_R)) {
            short left = editor->areaLeft;
            short top = editor->areaTop;
            int dx = SnapToGrid(left) - left;
            int dy = SnapToGrid(top) - top;
            editor->areaLeft += dx;
            editor->areaRight += dx;
            editor->areaTop += dy;
            editor->areaBottom += dy;
        }
        switch (editor->state.current) {
        case EDITOR_START_AREA:
        case EDITOR_JUMP_AREA:
            /* positions are 20.12 fixed point */
            SetMicrogameObjectPosAndUpdateOthers(
                &editor->runtime, editor->object,
                ObjectX(&editor->runtime.objects[editor->object]) + (GetTouchDeltaX(touch) << 12),
                ObjectY(&editor->runtime.objects[editor->object]) + (GetTouchDeltaY(touch) << 12));
            SubmitMicrogameObjectPosition(&editor->runtime, editor->object, editor->previewArt, 0);
            break;
        case EDITOR_ROAM_AREA:
            editor->runtime.objects[editor->object].movementArgs[2] = editor->areaLeft;
            editor->runtime.objects[editor->object].movementArgs[3] = editor->areaTop;
            editor->runtime.objects[editor->object].movementArgs[4] = editor->areaRight;
            editor->runtime.objects[editor->object].movementArgs[5] = editor->areaBottom;
            break;
        }
    }
    ResetEditorIdleTimer(editor);
}
