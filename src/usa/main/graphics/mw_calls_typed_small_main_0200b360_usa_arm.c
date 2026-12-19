/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadAnimationBankFile main_0200b360_usa_call
#define LoadAnimationBankFromMemory main_0200b3cc_usa_call
#define DrawCenteredTaggedText main_0200bea0_usa_call
#define FreeTextStringBuffer main_0200c05c_usa_call
#define SetMessageArg main_0200c250_usa
#define DestructMessageBanks main_0200c288_usa_call
#define ReloadCommonMessageBank main_0200c29c_usa_call
#define FreeAllMessageBanks main_0200c2b8_usa_call
#define InterpolateQuadraticOut main_0200c558_usa_call
#define ConstructMotion main_0200ccd0_usa_call
#define ConstructKeyframeVector main_0200ccf0_usa
#define DestructMotion main_0200cd04_usa_call
#define CopyMotionKeyframe main_0200d6f4_usa_body
#define DrawDisplayObject main_0200e060_usa_call
#define ReleaseDisplayObject main_0200e064_usa_call
#define GetTouchXOnDisplayObject main_0200e268_usa_call
#define GetTouchYOnDisplayObject main_0200e290_usa_call
#define AnimateDisplayObject main_0200e344_usa_call
#define JumpObjectMotionToMiddle main_0200e460_usa_call
#define JumpObjectMotionToForwardEnd main_0200e4a4_usa_call
#define SetMotionOffset main_0200e560_usa
#define GetDisplayObjectX main_0200eed4_usa_body
#define GetDisplayObjectY main_0200eeec_usa_body
#define PlaceDisplayObject main_0200ef44_usa_call
#define AllocWithFlags target_02002730
#define gTouchInput target_020c97d8
#define FreeHeapLocked target_0200274c
#define MI_UncompressLZ8 target_02095860
#define NNS_G2dGetUnpackedAnimBank target_02088218
#define GetTouchPosition target_020059b4
#define LoadFile target_02001304
#define MIi_CpuCopyFast target_020955c4
#define GetTextMaxLineWidth target_0200b738
#define DrawOrientedTaggedText target_0200bf04
#define LoadMessageBank target_0200c2e0
#define FreeMessageBank target_0200c390
#define InterpolateQuadratic target_0200c4e8
#define InitAnimationTrack target_0200cd1c
#define AdvanceKeyframes target_0200cdc4
#define AdvanceTrackToMidpoint target_0200d420
#define ClearMotion target_0200d814
#define DestructKeyframeVector target_0200db3c
#define JumpObjectMotionToEnd target_0200e360
/* NAMES END */
#include "wwdiy/widget.h"
#include "wwdiy/display.h"
typedef unsigned int u32;

/* Tag callback of the text drawing: gets the tag's first byte and its info. */
typedef void (*TagCallback)(unsigned short tag, TextTagInfo *info);

extern unsigned char gTouchInput[];

u32 *LoadFile(const char *path, int flags);
u32 *AllocWithFlags(unsigned int size, int flags);
void FreeHeapLocked(void *block);
void MIi_CpuCopyFast(const void *source, void *destination, unsigned int size);
void MI_UncompressLZ8(const void *source, void *destination);
void NNS_G2dGetUnpackedAnimBank(void *file, const void **animations);
unsigned short *GetTouchPosition(void *input); /* x, y */
int GetTextMaxLineWidth(const void *font, int horizontalSpacing, const char *text);
void DrawOrientedTaggedText(SceneTextCanvas *canvas, int x, int y, int color, const char *text,
                            TagCallback callback, void *param);
void LoadMessageBank(MessageBank *banks, int bank);
void FreeMessageBank(MessageBank *banks, int bank);
int InterpolateQuadratic(int x, int start, int end, int first, int last);
void InitAnimationTrack(WidgetMotion *motion);
void AdvanceKeyframes(WidgetMotion *motion, int delta);
void AdvanceTrackToMidpoint(WidgetMotion *motion);
void ClearMotion(WidgetMotion *motion);
void DestructKeyframeVector(void *vector);
void JumpObjectMotionToEnd(DisplayObject *object);
/* FreeAllMessageBanks, ConstructKeyframeVector and SetMotionOffset below:
 * the build resolves calls by address, so they keep their link names. */
void target_0200c2b8(MessageBank *banks);
void target_0200ccf0(void *keyframes);
void target_0200e560(DisplayObject *object, short x, short y);

/* An LZ file starts with a word whose upper 24 bits are the unpacked size;
 * the third word of an unpacked Nitro file is its own size. */
#define UNPACKED_SIZE(file) (*(u32 *)(file) >> 8)
#define NITRO_FILE_SIZE(file) (((u32 *)(file))[2])

/* Loads an NANR file (LZ-compressed when `compressed` is set), stores its
 * animation bank in *animations and returns the file's heap block, which
 * the caller frees when the sprites are gone. */
void *LoadAnimationBankFile(const void **animations, const char *path, int compressed) {
    u32 *file = LoadFile(path, 0);

    if (compressed != 0) {
        u32 *unpacked = AllocWithFlags(UNPACKED_SIZE(file), 0);
        MI_UncompressLZ8(file, unpacked);
        if (file != 0) {
            FreeHeapLocked(file);
        }
        file = unpacked;
    }
    NNS_G2dGetUnpackedAnimBank(file, animations);
    return file;
}

/* The same for an NANR file that is already in memory: works on a copy of
 * it, which it returns. */
void *LoadAnimationBankFromMemory(const void **animations, void *file, int compressed) {
    u32 *loaded;

    if (compressed != 0) {
        loaded = AllocWithFlags(UNPACKED_SIZE(file), 0);
        MI_UncompressLZ8(file, loaded);
    } else {
        u32 size = NITRO_FILE_SIZE(file);
        loaded = AllocWithFlags(size, 0);
        MIi_CpuCopyFast(file, loaded, size);
    }
    NNS_G2dGetUnpackedAnimBank(loaded, animations);
    return loaded;
}

/* Draws tagged text centred on x, by the width of its longest line. Returns
 * the x the text starts at. */
int DrawCenteredTaggedText(SceneTextCanvas *canvas, int x, int y, int color, const char *text,
                           TagCallback callback, void *param) {
    int left = x - GetTextMaxLineWidth(canvas->font, canvas->horizontalSpacing, text) / 2;

    DrawOrientedTaggedText(canvas, left, y, color, text, callback, param);
    return left;
}

/* Frees the expanded copy of a message text (the text's destructor). */
MessageText *FreeTextStringBuffer(MessageText *message) {
    if (message->text != 0) {
        FreeHeapLocked(message->text);
        message->text = 0;
    }
    return message;
}

/* Sets the string that ExpandTextMarkers puts in place of marker `index`. */
void SetMessageArg(MessageText *message, int index, const unsigned char *text) {
    message->args[index] = text;
}

/* Frees the message banks at exit (registered with gMessageBank). */
MessageBank *DestructMessageBanks(MessageBank *banks) {
    target_0200c2b8(banks);
    return banks;
}

/* Frees every message bank and loads bank 0 (MesgCommonW.bmg) again. */
void ReloadCommonMessageBank(MessageBank *banks) {
    target_0200c2b8(banks);
    LoadMessageBank(banks, 0);
}

/* Frees every message file that is loaded. */
void FreeAllMessageBanks(MessageBank *banks) {
    int i;

    for (i = 0; i < MESSAGE_BANKS; ++i) {
        FreeMessageBank(banks, i);
    }
}

/* Eases out: maps `x` in [start, end] onto [first, last], fast at first and
 * slow at the end (MOTION_CURVE_EASE_OUT). It is the ease-in curve with time
 * and value turned around. */
int InterpolateQuadraticOut(int x, int start, int end, int first, int last) {
    return InterpolateQuadratic(end - (x - start), start, end, last, first);
}

/* A motion's constructor: an empty keyframe vector and the defaults. */
WidgetMotion *ConstructMotion(WidgetMotion *motion) {
    target_0200ccf0(&motion->keyframes);
    InitAnimationTrack(motion);
    return motion;
}

/* The keyframe vector, a std::vector<MotionKeyframe>. */
typedef struct KeyframeVector {
    MotionKeyframe *data;
    unsigned int size;
    unsigned int capacity;
} KeyframeVector;

/* The keyframe vector's constructor: empty. */
void ConstructKeyframeVector(KeyframeVector *keyframes) {
    keyframes->data = 0;
    keyframes->size = 0;
    keyframes->capacity = 0;
}

/* A motion's destructor: frees its keyframes. */
WidgetMotion *DestructMotion(WidgetMotion *motion) {
    DestructKeyframeVector(&motion->keyframes);
    return motion;
}

/* Copies a keyframe, for the keyframe vector. */
void CopyMotionKeyframe(MotionKeyframe *to, const MotionKeyframe *from) {
    to->time = from->time;
    to->animation = from->animation;
    to->x = from->x;
    to->y = from->y;
    to->sound = from->sound;
    to->curve = from->curve;
    to->flags = from->flags;
}

/* CDisplayObject's DRAW: a plain object has nothing to draw. */
void DrawDisplayObject(void) {
}

/* CDisplayObject's RELEASE: resets the object. */
void ReleaseDisplayObject(DisplayObject *object) {
    object->methods->reset(object);
}

/* The touch position relative to the object on the screen: x, then y. */
short GetTouchXOnDisplayObject(DisplayObject *object) {
    short screenX = object->screenX;
    return GetTouchPosition(gTouchInput)[0] - screenX;
}

short GetTouchYOnDisplayObject(DisplayObject *object) {
    short screenY = object->screenY;
    return GetTouchPosition(gTouchInput)[1] - screenY;
}

/* CDisplayObject's ANIMATE: advances the motion by `delta` ticks (20.12
 * frames); nothing without keyframes. */
void AnimateDisplayObject(DisplayObject *object, int delta) {
    if (object->keyframeCount != 0) {
        AdvanceKeyframes(WIDGET_MOTION(object), delta);
    }
}

/* Skips the first half of the motion, if it has not got that far yet. The
 * D.I.Y. Center uses it to swap its footer buttons sooner. */
void JumpObjectMotionToMiddle(DisplayObject *object) {
    if (object->keyframeCount != 0) {
        AdvanceTrackToMidpoint(WIDGET_MOTION(object));
    }
}

/* Puts the object at the end of its motion at once and runs the callbacks
 * it passes on the way. For the menus' buttons, whose motions are slides off
 * the screen, this means gone without the slide (JumpObjectMotionToStart
 * brings them back). */
void JumpObjectMotionToForwardEnd(DisplayObject *object) {
    if (object->keyframeCount != 0) {
        WIDGET_MOTION(object)->control.reverse = 0;
        JumpObjectMotionToEnd(object);
    }
}

/* Sets the motion's offset, which is added to the object's own position. */
void SetMotionOffset(DisplayObject *object, short x, short y) {
    object->motionX = x;
    object->motionY = y;
}

/* The object's x and y in its parent, with the motion's offset. */
short GetDisplayObjectX(DisplayObject *object) {
    return object->x + object->motionX;
}

short GetDisplayObjectY(DisplayObject *object) {
    return object->y + object->motionY;
}

/* Puts the object at (x, y) and removes its motion. */
void PlaceDisplayObject(DisplayObject *object, short x, short y) {
    ClearMotion(WIDGET_MOTION(object));
    object->x = x;
    object->y = y;
    target_0200e560(object, 0, 0);
}
