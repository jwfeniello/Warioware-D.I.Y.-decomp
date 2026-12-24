typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/key_input.h"

extern "C" {
extern KeyInput gKeyInput;
extern u8 gMessageBank[];
void ResetEditorStageControls(MicrogameEditor *, int drawGraphic);
int GetMessageString(u8 *bank, int message);
void DrawPromptTextLayer(MicrogameEditor *, u8 *surface, int text);
void SnapEditorRegionToGrid(MicrogameEditor *);
void PlaySoundOnce(u8 *handle, int sound);
void PlaySoundEffect(u8 *player, int sound);
void StopSoundPlayer(u8 *handle, int frames);
void SetMicrogameObjectPosAndUpdateOthers(MicrogameRuntime *, int object, int x, int y);
void SubmitMicrogameObjectPosition(MicrogameRuntime *, int object, int art, int frame);
void StartEditorObjectMotionPreview(MicrogameEditor *);
void UpdateRegionPopupButtons(MicrogameEditor *);
}

#define KEY_A 0x1
#define KEY_B 0x2
#define KEY_RIGHT 0x10
#define KEY_LEFT 0x20
#define KEY_UP 0x40
#define KEY_DOWN 0x80
#define KEY_R 0x100
#define KEY_L 0x200
#define KEY_X 0x400
#define KEY_Y 0x800
#define MOVE_KEYS (KEY_A | KEY_B | KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN | KEY_X | KEY_Y)

#define SOUND_AREA_GRAB 50
#define SOUND_AREA_DROP 51
/* "Drag to create a rectangular area!" */
#define MESSAGE_DRAG_AREA 0x140097
/* pad2B828 counts frames: the stage controls come up after 2 seconds, the
 * message above after 8. */
#define FRAMES_CONTROLS 120
#define FRAMES_MESSAGE 480
/* Positions are kept within +-511 pixels. */
#define POSITION_LIMIT 0x1FF

/* Bits of flags (0x20), touchState (0x21) and inputFlags (0x2C), read as bit
 * fields: `&` compiles differently. */
struct ControlFlags { u8 low : 3, shown : 1, middle : 3, hidden : 1; };
struct TouchFlags { u8 low : 6, held : 1, high : 1; };
struct InputFlags { u8 enabled : 1, rest : 7; };

#pragma always_inline on
static inline int HeldKeys() { return gKeyInput.enabled ? gKeyInput.held : 0; }
static inline int RepeatedKeys() { return gKeyInput.enabled ? gKeyInput.repeated : 0; }
static inline int ObjectX(const MicrogameObject *object) { return object->x; }
static inline int ObjectY(const MicrogameObject *object) { return object->y; }

/* Moves the pair of edges (first, second) so that `edge`, one of them, is back
 * inside the limit. */
#define PUSH_ABOVE_LOW(edge, first, second)          \
    if (editor->edge < -POSITION_LIMIT) {            \
        int by = -POSITION_LIMIT - editor->edge;     \
        editor->first += by;                         \
        editor->second += by;                        \
    }
#define PUSH_BELOW_HIGH(edge, first, second)         \
    if (editor->edge > POSITION_LIMIT) {             \
        int by = POSITION_LIMIT - editor->edge;      \
        editor->first += by;                         \
        editor->second += by;                        \
    }

/* Per-frame key control of the area drawn on the stage (areaLeft..areaBottom)
 * while `panel` is shown and idle: the D-pad or A/B/X/Y move it by 1 pixel,
 * or by 8 and snapped to the grid while L or R is held, and keep it within
 * +-511. While it moves, the previewed object moves with it (a start or jump
 * area) or takes it as the area it roams in; when it stops, the motion
 * preview starts again. Without an area it only counts frames until the
 * message "Drag to create a rectangular area!". With no key held, and
 * sceneControlC84 not enabled, it updates the popup buttons. */
extern "C" void UpdateEditorAreaSelection(MicrogameEditor *editor, EditorPanel *panel) {
    /* pad2B854, read unsigned: the signed field compiles to ldrsb. */
    if ((u8)editor->pad2B854 != 0)
        return;
    if (((ControlFlags *)&editor->control.flags)->hidden)
        return;
    if (((ControlFlags *)&panel->flags)->hidden)
        return;
    if (!((ControlFlags *)&panel->flags)->shown)
        return;
    if (((TouchFlags *)&panel->touchState)->held)
        return;

    if (editor->pad2B828 >= 0)
        editor->pad2B828++;
    if (editor->pad2B828 == FRAMES_CONTROLS)
        ResetEditorStageControls(editor, 1);
    if (editor->motionPreview == 0) {
        if (editor->pad2B828 >= FRAMES_MESSAGE) {
            editor->pad2B828 = -1;
            DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, MESSAGE_DRAG_AREA));
        }
    } else {
        if (editor->pad2B828 == -1)
            editor->pad2B828 = FRAMES_CONTROLS;
        if (editor->pad2B828 > FRAMES_CONTROLS) {
            editor->pad2B828 = FRAMES_CONTROLS;
            ResetEditorStageControls(editor, 1);
        }
    }

    int repeated = RepeatedKeys();
    int step = (HeldKeys() & (KEY_L | KEY_R)) ? 8 : 1;
    s16 newLeft, newTop, left, top, right, bottom;
    left = editor->areaLeft;
    top = editor->areaTop;
    right = editor->areaRight;
    bottom = editor->areaBottom;
    newLeft = editor->areaLeft;
    newTop = editor->areaTop;
    if ((repeated & KEY_UP) || (repeated & KEY_X)) {
        newTop -= step;
        bottom -= step;
    }
    if ((repeated & KEY_DOWN) || (repeated & KEY_B)) {
        newTop += step;
        bottom += step;
    }
    if ((repeated & KEY_RIGHT) || (repeated & KEY_A)) {
        newLeft += step;
        right += step;
    }
    if ((repeated & KEY_LEFT) || (repeated & KEY_Y)) {
        newLeft -= step;
        right -= step;
    }
    editor->areaLeft = newLeft;
    editor->areaTop = newTop;
    editor->areaRight = right;
    editor->areaBottom = bottom;
    if (step == 8)
        SnapEditorRegionToGrid(editor);

    PUSH_ABOVE_LOW(areaLeft, areaLeft, areaRight)
    PUSH_ABOVE_LOW(areaRight, areaLeft, areaRight)
    PUSH_BELOW_HIGH(areaLeft, areaLeft, areaRight)
    PUSH_BELOW_HIGH(areaRight, areaLeft, areaRight)
    PUSH_ABOVE_LOW(areaTop, areaTop, areaBottom)
    PUSH_ABOVE_LOW(areaBottom, areaTop, areaBottom)
    PUSH_BELOW_HIGH(areaTop, areaTop, areaBottom)
    PUSH_BELOW_HIGH(areaBottom, areaTop, areaBottom)

    if (editor->motionPreview != 0) {
        if (editor->areaLeft != left || editor->areaTop != top || (HeldKeys() & MOVE_KEYS)) {
            editor->areaMoving = 1;
            PlaySoundOnce(editor->sound29E0, SOUND_AREA_GRAB);
            switch (editor->state.current) {
            case EDITOR_START_AREA:
            case EDITOR_JUMP_AREA: {
                /* positions are 20.12 fixed point */
                MicrogameObject *object = &editor->runtime.objects[editor->object];
                SetMicrogameObjectPosAndUpdateOthers(&editor->runtime, editor->object,
                                                     ObjectX(object) + ((editor->areaLeft - left) << 12),
                                                     ObjectY(object) + ((editor->areaTop - top) << 12));
                SubmitMicrogameObjectPosition(&editor->runtime, editor->object, editor->previewArt, 0);
                break;
            }
            case EDITOR_ROAM_AREA:
                editor->runtime.objects[editor->object].movementArgs[2] = editor->areaLeft;
                editor->runtime.objects[editor->object].movementArgs[3] = editor->areaTop;
                editor->runtime.objects[editor->object].movementArgs[4] = editor->areaRight;
                editor->runtime.objects[editor->object].movementArgs[5] = editor->areaBottom;
                break;
            }
        } else if (!(HeldKeys() & MOVE_KEYS)) {
            if (editor->areaMoving) {
                if (editor->state.current != EDITOR_CONTACT_AREA)
                    StartEditorObjectMotionPreview(editor);
                editor->areaMoving = 0;
            }
            if (editor->sound29E0[4])
                PlaySoundEffect(editor->soundEffects, SOUND_AREA_DROP);
            StopSoundPlayer(editor->sound29E0, 0);
        }
    } else {
        StopSoundPlayer(editor->sound29E0, 0);
    }

    if (HeldKeys())
        return;
    if (((InputFlags *)&editor->sceneControlC84.inputFlags)->enabled)
        return;
    UpdateRegionPopupButtons(editor);
}
