/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorObjectPositionClamped ov019_021fb9cc_usa_Function
#define gKeyInput target_020c975c
#define ClampS16_021eb858 target_021eb858
#define SetMicrogameObjectPosAndUpdateOthers target_01ffd8f4
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define gSaveManagerHigh target_021cad24
#define GetObjectSize target_02030fec
#define PlaySoundOnce target_02005bbc
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define PlaceDisplayObjectAt target_0200ef78
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* Keys held (data_020c975c + 0; +0x78 is nonzero while keys are read). */
#define KEYS_HELD() (gKeyInput[0x78] ? *(u32 *)gKeyInput : 0u)
/* A, B, Right, Left, Up, Down, X and Y. */
#define MOVE_KEYS 0xcf3
#define DRAG_LOOP_SOUND 0x2f
#define DRAG_STOP_SOUND 0x30
/* positionSprite is placed at the area position + AREA_ORIGIN; the bounds
 * below are computed in those coordinates. */
#define AREA_ORIGIN 0x20
/* An object position of (96, 64) in the area is the reference object's
 * own position (the screen centre less AREA_ORIGIN). */
#define AREA_CENTRE_X 0x60
#define AREA_CENTRE_Y 0x40

extern "C" {
extern u8 gKeyInput[];
/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[];
/* The object's size n: its art is (n + 1) * 16 pixels square. */
s32 GetObjectSize(u8 *game, s32 object);
void ClampS16_021eb858(s16 *value, s32 low, s32 high);
void PlaySoundOnce(u8 *sound, s32 id);
void PlaySoundEffect(u8 *player, s32 id);
void StopSoundHandle_02005be0(u8 *sound, s32);
void PlaceDisplayObjectAt(void *control, void *target);
void SetMicrogameObjectPosAndUpdateOthers(MicrogameRuntime *, s32 object, s32 x, s32 y);
void SubmitMicrogameObjectPosition(MicrogameRuntime *, s32 object, s32 art, s32);

}

/* Moves the selected object of the preview to (x, y) in area coordinates
 * (areaLeft, areaTop), clamped so that the object stays near the screen:
 * with half = half the object's size, x from min(32 - half, half) - 32 to
 * max(224 + half, 256 - half) - 32, y likewise to max(160 + half, 192 -
 * half) - 32. With `sound` set, plays the drag sound 0x2F on sound29E0
 * while the position changes or a move key is held, and otherwise stops
 * it, playing effect 0x30 first when it was playing (sound29E0 byte 4).
 * Puts positionSprite at area + 32 and positionControls[2] on it. In states 11,
 * 36, 47 and 54 the position is relative to the object of referenceSprite
 * ((96, 64) is that object's position); in the others it is the object's
 * own (SetMicrogameObjectPosAndUpdateOthers). Then redraws the object
 * with previewArt. */
extern "C" void SetEditorObjectPositionClamped(MicrogameEditor *editor, s32 x, s32 y, s32 sound)
{
    s32 half = ((GetObjectSize(*(u8 **)(gSaveManagerHigh + 0xb2c), editor->object) + 1) << 4) / 2;
    s32 lowX = 0x20 - half;
    s32 lowY, highX, highY, spriteX, spriteY;
    if (lowX > half)
        lowX = half;
    lowY = 0x20 - half;
    if (lowY > half)
        lowY = half;
    highX = half + 0xe0;
    if (highX < 0x100 - half)
        highX = 0x100 - half;
    highY = half + 0xa0;
    if (highY < 0xc0 - half)
        highY = 0xc0 - half;
    editor->areaLeft = x;
    editor->areaTop = y;
    ClampS16_021eb858(&editor->areaLeft, (s16)(lowX - AREA_ORIGIN), (s16)(highX - AREA_ORIGIN));
    ClampS16_021eb858(&editor->areaTop, (s16)(lowY - AREA_ORIGIN), (s16)(highY - AREA_ORIGIN));
    spriteX = (s16)(editor->areaLeft + AREA_ORIGIN);
    spriteY = (s16)(editor->areaTop + AREA_ORIGIN);
    if (sound) {
        if (spriteX != editor->positionSprite.x || spriteY != editor->positionSprite.y || (KEYS_HELD() & MOVE_KEYS)) {
            PlaySoundOnce(editor->sound29E0, DRAG_LOOP_SOUND);
        } else if (!(KEYS_HELD() & MOVE_KEYS)) {
            if (editor->sound29E0[4])
                PlaySoundEffect(editor->soundEffects, DRAG_STOP_SOUND);
            StopSoundHandle_02005be0(editor->sound29E0, 0);
        }
    }
    editor->positionSprite.x = spriteX;
    editor->positionSprite.y = spriteY;
    PlaceDisplayObjectAt(&editor->positionControls[2], &editor->positionSprite);
    switch (editor->state.current) {
    case EDITOR_START_ATTACH_POINT:
    case EDITOR_GO_START_OBJECT_POINT:
    case EDITOR_JUMP_OBJECT_POINT:
    case EDITOR_TARGET_OBJECT_POINT: {
        MicrogameObject *reference = &editor->runtime.objects[editor->referenceSprite.object];
        editor->runtime.objects[editor->object].x = ((editor->areaLeft - AREA_CENTRE_X) << 12) + reference->x;
        editor->runtime.objects[editor->object].y = ((editor->areaTop - AREA_CENTRE_Y) << 12) + reference->y;
        SubmitMicrogameObjectPosition(&editor->runtime, editor->object, editor->previewArt, 0);
        break;
    }
    default:
        SetMicrogameObjectPosAndUpdateOthers(&editor->runtime, editor->object, editor->areaLeft << 12,
                                             editor->areaTop << 12);
        SubmitMicrogameObjectPosition(&editor->runtime, editor->object, editor->previewArt, 0);
        break;
    }
}
