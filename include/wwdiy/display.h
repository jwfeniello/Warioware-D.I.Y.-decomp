/* The display object classes of the main binary and their tree: every
 * button, sprite, list and window of the game is a CDisplayObject, and a
 * CDisplayObjectContainer keeps a vector of children that it updates,
 * lays out, draws and hit-tests (0x02010000-0x02013000). Field notes:
 * docs/engine.md.
 *
 * Classes, from the RTTI names next to the vtables (typeinfo / vtable):
 *
 *   14CDisplayObject          020c0544 / 020c06dc  DisplayObject, 0xC8
 *   23CDisplayObjectContainer 020c0558 / 020c085c  DisplayContainer, 0xD8
 *   7CSprite                  020c0588 / 020c0694  DisplaySpriteControl, 0x170
 *   14CDisplayButton          020c0594 / 020c0724  DisplayButton, 0x174
 *   10CSpriteEx2              020c05a0 / 020c076c  (no type yet), >= 0x18C
 *   18CDisplayObjectFade      020c0570 / 020c064c  DisplayFade
 *   21CRadioButtonContainer   020c057c / 020c0808  DisplayRadioGroup, 0xE8
 *   14CActiveMessage          020c0564 / 020c07b4  DisplayMessage
 *
 * (The typeinfo at 020c054c is the name string "7CSprite"; menu_ui.h calls
 * it CSprite's RTTI.) CDisplayButton, CSpriteEx2 derive from CSprite;
 * CActiveMessage and CRadioButtonContainer from CDisplayObjectContainer;
 * CSprite, CDisplayObjectFade and the container from CDisplayObject.
 * CSpriteEx2 (ConstructSpriteEx2 0x020119c8) adds seven words at
 * 0x170-0x188 and sets bit 0 of byte 0xDF; its TICK is AdvanceWidgetMotion.
 *
 * These are the same classes as SceneWidget/SceneList/SceneSprite
 * (wwdiy/scene.h) and MenuWidget/MenuList/MenuSprite (wwdiy/menu_ui.h);
 * this header is the full view used by the class code itself. The sprite
 * is DisplaySpriteControl because microgame_engine.h already has a
 * DisplaySprite (the microgame's object sprite). Its image at 0xC8 is
 * SpriteImage in wwdiy/widget.h.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. DISPLAY_FIELD checks each named field's offset
 * when a source includes this header. To add a field: split the pad that
 * covers its offset and add a check. C and C++ compatible, plain C types
 * only; it includes wwdiy/scene.h (SceneCallback, gScreens). */
#ifndef WWDIY_DISPLAY_H
#define WWDIY_DISPLAY_H
#include "wwdiy/scene.h"

#define DISPLAY_CAT2(a, b) a##b
#define DISPLAY_CAT(a, b) DISPLAY_CAT2(a, b)
#define DISPLAY_FIELD(type, field, offset) \
    typedef char DISPLAY_CAT(display_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define DISPLAY_CHECK(condition) \
    typedef char DISPLAY_CAT(display_check_, __LINE__)[(condition) ? 1 : -1]

typedef struct DisplayObject DisplayObject;
typedef struct DisplayContainer DisplayContainer;
struct DisplayLayout;

/* ---- Virtual functions -----------------------------------------------------
 * The vtable of every display class, as the vtables at 020c064c-020c08a4
 * show it. Slots 0-15 are CDisplayObject's; 16-18 are added by
 * CDisplayObjectContainer. The CDisplayObject / container implementations
 * are given; names of slots whose use is not clear are marked probably. */
enum DisplaySlot {
    DISPLAY_SLOT_DESTRUCT = 0,      /* destructor */
    DISPLAY_SLOT_DELETE = 1,        /* destructor + operator delete */
    /* 2 ResetDisplayObject: the constructor calls it; RELEASE calls
     * it again. Probably resets the object to its initial state. */
    DISPLAY_SLOT_RESET = 2,
    /* 3 (object, delta): RunDisplayObjectFrame, one whole frame of a tree:
     * TICK, TOUCH, UPDATE and LAYOUT. The editors' frame updates call it on
     * the scene's own control with the frame time. */
    DISPLAY_SLOT_RUN_FRAME = 3,
    /* 4 (object, delta): TickDisplayObject adds delta to `timer`
     * while DISPLAY_RUNNING and calls ANIMATE; the container also ticks its
     * children (TickDisplayContainer). */
    DISPLAY_SLOT_TICK = 4,
    /* 5 (object, handled, blocked) -> handled: the touch pass
     * (IsChildWidgetTouchable; the container's ProcessContainerTouch). */
    DISPLAY_SLOT_TOUCH = 5,
    /* 6 the frame update (UpdateWidgetIfVisible; UpdateWidgetChildren). */
    DISPLAY_SLOT_UPDATE = 6,
    /* 7 computes screenX/screenY from the parent's (UpdateWidgetAbsolute-
     * Position; UpdateContainerPositions). */
    DISPLAY_SLOT_LAYOUT = 7,
    /* 8 draws (nothing for a plain object; SyncSpriteAffinePosition for a
     * sprite; DrawWidgetChildren for a container). */
    DISPLAY_SLOT_DRAW = 8,
    /* 9 RESET on the object (ReleaseDisplayObject); the container resets its
     * children with RELEASE and then removes them all
     * (ReleaseContainer). */
    DISPLAY_SLOT_RELEASE = 9,
    /* 10 (object, x, y) with x, y relative to screenX/screenY: probably
     * whether the point is inside it (TOUCHED passes the touch). */
    DISPLAY_SLOT_CONTAINS = 10,
    DISPLAY_SLOT_TOUCHED = 11,      /* InvokeTouchCallbackIfTouching: touch down and CONTAINS */
    DISPLAY_SLOT_12 = 12,           /* HitTestTouchPoint */
    DISPLAY_SLOT_ANIMATE = 13,      /* AnimateDisplayObject; UpdateSpriteAnimationNode */
    /* 14 (object, layout record, receiver): sets up the object from its
     * record of a layout table (DisplayLayout): position, touch area and
     * callbacks, with `receiver` as the object they run on
     * (ApplyDisplayLayout); sprites also take the VRAM target and the
     * first animation (ApplySpriteLayoutRecord). */
    DISPLAY_SLOT_APPLY_LAYOUT = 14,
    DISPLAY_SLOT_FIND_HIT = 15,     /* (object, x, y) -> the object hit (FindHitWidget; FindHitChildWidget) */
    /* Containers only. */
    DISPLAY_SLOT_REMOVE_CHILD = 16,     /* (container, child) RemoveEntryByPointer */
    DISPLAY_SLOT_REMOVE_CHILD_AT = 17,  /* (container, index) RemoveWidgetAt; CActiveMessage frees it */
    DISPLAY_SLOT_REMOVE_ALL = 18        /* RebuildWidgetList; CActiveMessage deletes them */
};

typedef struct DisplayMethods {
    void *(*destruct)(DisplayObject *object);
    void *(*destructAndDelete)(DisplayObject *object);
    void (*reset)(DisplayObject *object);
    void (*runFrame)(DisplayObject *object, int delta);
    void (*tick)(DisplayObject *object, int delta);
    int (*touch)(DisplayObject *object, int handled, int blocked);
    void (*update)(DisplayObject *object);
    void (*layout)(DisplayObject *object);
    void (*draw)(DisplayObject *object);
    void (*release)(DisplayObject *object);
    int (*contains)(DisplayObject *object, int x, int y);
    int (*touched)(DisplayObject *object);
    int (*slot12)(DisplayObject *object);
    void (*animate)(DisplayObject *object);
    void (*applyLayout)(DisplayObject *object, const struct DisplayLayout *record, void *receiver);
    DisplayObject *(*findHit)(DisplayObject *object, short x, short y);
    /* Containers only. */
    DisplayObject *(*removeChild)(DisplayContainer *container, DisplayObject *child);
    DisplayObject *(*removeChildAt)(DisplayContainer *container, unsigned int index);
    void (*removeAll)(DisplayContainer *container);
} DisplayMethods;
DISPLAY_FIELD(DisplayMethods, tick, DISPLAY_SLOT_TICK * 4);
DISPLAY_FIELD(DisplayMethods, draw, DISPLAY_SLOT_DRAW * 4);
DISPLAY_FIELD(DisplayMethods, findHit, DISPLAY_SLOT_FIND_HIT * 4);
DISPLAY_FIELD(DisplayMethods, removeAll, DISPLAY_SLOT_REMOVE_ALL * 4);

#ifdef __cplusplus
/* The same vtable as C++ virtual functions, for C++ sources: MWCC sets up
 * a virtual call (mov r0 before the vtable load) differently from a call
 * through DisplayMethods, so code matched from virtual calls keeps them.
 * Use as DISPLAY_VIRTUAL(object)->Draw(). Arguments are untyped where the
 * callers disagree. */
struct DisplayVirtual {
    virtual void *Destruct();
    virtual void *DestructAndDelete();
    virtual void Reset();
    virtual void RunFrame(int delta);
    virtual void Tick(int delta);
    virtual int Touch(int handled, int blocked);
    virtual void Update();
    virtual void Layout();
    virtual void Draw();
    virtual void Release();
    virtual int Contains(int x, int y);
    virtual int Touched();
    virtual int Slot12();
    virtual void Animate();
    virtual int ApplyLayout(...);
    virtual DisplayObject *FindHit(short x, short y);
    virtual DisplayObject *RemoveChild(DisplayObject *child);
    virtual DisplayObject *RemoveChildAt(unsigned int index);
    virtual int RemoveAll(...);
};
#define DISPLAY_VIRTUAL(object) ((DisplayVirtual *)(object))
#endif

/* ---- Flags -----------------------------------------------------------------
 * Byte 0x20 of every display object, as bit fields: the code reads single
 * bits with bit-field loads (lsl/lsrs), so tests written with masks compile
 * differently. Masks for code that writes the whole byte: */
#define DISPLAY_VISIBLE 0x08        /* bit 3 SetControlVisibility */
#define DISPLAY_RUNNING 0x10        /* bit 4 */
#define DISPLAY_ENABLED 0x20        /* bit 5 */
#define DISPLAY_PASS_TOUCH 0x40     /* bit 6 */
#define DISPLAY_LOCKED 0x80         /* bit 7 = SCENE_CONTROL_LOCKED */
typedef struct DisplayFlags {
    unsigned char bit0 : 1;
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char visible : 1;      /* bit 3: drawn, updated, its children too */
    unsigned char running : 1;      /* bit 4: TICK advances `timer` and animates */
    /* bit 5: takes part in UPDATE and the touch pass; a container that is
     * not enabled skips its children too. */
    unsigned char enabled : 1;
    /* bit 6: a touch on this object, when it has a press callback, does
     * not block its children (ProcessContainerTouch). CRadioButtonContainer sets
     * it, so its own press handler and its buttons' both run. */
    unsigned char passTouch : 1;
    /* bit 7: SCENE_CONTROL_LOCKED. Takes no touch; a container stops its
     * touch pass and hit test when it is set. */
    unsigned char locked : 1;
} DisplayFlags;
/* Byte 0x21. */
typedef struct DisplayFlags21 {
    /* bit 0: when this child takes part in the touch pass, the pass counts
     * the touch as handled whether or not the child used it, so the
     * objects below it get none. Set by the fade (a full-screen fade blocks
     * input) and the prompt list (SceneList.flag21). */
    unsigned char blocksTouch : 1;
    unsigned char bit1 : 1;
    /* bit 2: ProcessContainerTouch sets it on every child at the start of each
     * pass, before anything else; probably cleared by the child's touch
     * code. Meaning unknown. */
    unsigned char touchPending : 1;
    unsigned char bit3 : 1;
    /* bit 4: the touch is on the object now; bit 5: the touch was down at
     * the last update (UpdateButton sets both, clears them on release). */
    unsigned char inside : 1;
    unsigned char touching : 1;
    unsigned char held : 1;         /* bit 6 MENU_CONTROL_HELD */
    unsigned char bit7 : 1;
} DisplayFlags21;
/* Byte 0x40, the animation's flag byte (motion + 0x1C; InitAnimationTrack
 * sets bit 0 and clears the rest). */
typedef struct DisplayMotionFlags {
    /* bit 0: tested together with DisplayFlags.visible everywhere an
     * object is drawn, updated or touched; probably the animation's own
     * visibility. */
    unsigned char shown : 1;
    /* bit 1: like DisplayFlags.locked: no touch, and a container stops its
     * touch pass. */
    unsigned char locked : 1;
    /* bit 2: on a sprite, a keyframe that changes the animation makes the
     * image play it once over its length (AnimateSprite, image
     * mode DISPLAY_SPRITE_IMAGE_PLAY_ONCE); probably set from the keyframe
     * data. */
    unsigned char playOnce : 1;
    unsigned char bits3 : 5;
} DisplayMotionFlags;

/* ---- CDisplayObject --------------------------------------------------------
 * Built by ConstructDisplayObject / ConstructDisplayObjectB (vtable
 * 020c06dc), which construct the animation and the sound handle and call
 * RESET. */
struct DisplayObject {
    const DisplayMethods *methods;
    /* 0x04 its record of a layout table (APPLY_LAYOUT); 0 when built
     * without one. */
    const struct DisplayLayout *layout;
    DisplayContainer *parent;      /* 0x08 the container it is attached to, or 0 */
    int timer;                     /* 0x0C 20.12 ticks, advanced by TICK */
    /* 0x10 the position on the screen: the parent's plus x, y and the
     * animation's offset (LAYOUT, UpdateWidgetAbsolutePosition). */
    short screenX;
    short screenY;                 /* 0x12 */
    short x;                       /* 0x14 relative to the parent */
    short y;                       /* 0x16 */
    /* 0x18 sort key of a sorted container (ComparePriorityGreater):
     * children are kept from the highest order to the lowest. */
    unsigned char order;
    unsigned char pad19;
    short touchWidth;              /* 0x1A the touch area, probably (MenuSprite) */
    short touchHeight;             /* 0x1C */
    unsigned char touchIndex;      /* 0x1E gTouchInput history entry of the press */
    /* 0x1F bits 0-5: frames left until the next `callback9C` while the
     * object is held (UpdateButton): repeatDelay after the press, then
     * repeatInterval. */
    unsigned char repeatTimer : 6;
    unsigned char bits1F : 2;
    DisplayFlags flags;            /* 0x20 */
    DisplayFlags21 flags21;        /* 0x21 */
    /* 0x22, 0x23 bits 0-4: the hold repeat delays in frames; RESET
     * (ResetDisplayObject) sets 30 and 15. */
    unsigned char repeatDelay : 5;
    unsigned char bits22 : 3;
    unsigned char repeatInterval : 5;
    unsigned char bits23 : 3;
    union {
        /* 0x24 the keyframe animation (ConstructMotion, freed by
         * DestructMotion); its keyframes are a vector at motion + 0x20. */
        unsigned char motion[0x2C];
        struct {
            unsigned char motionPad24[0x34 - 0x24];
            /* 0x34 the animation number of the current keyframe and of
             * the next one (AnimateSprite); -1 for none. */
            short motionAnimation;
            short motionNextAnimation;  /* 0x36 */
            short motionX;             /* 0x38 the animation's offset, added by LAYOUT */
            short motionY;             /* 0x3A */
            unsigned char motionPad3C[0x40 - 0x3C];
            DisplayMotionFlags motionFlags; /* 0x40 */
            unsigned char motionPad41[0x48 - 0x41];
            int keyframeCount;         /* 0x48 size of the keyframe vector */
            unsigned char motionPad4C[0x50 - 0x4C];
        };
    };
    /* 0x50 when a touch starts: screenX/screenY, and the touch position
     * relative to them (UpdateButton). */
    short pressScreenX;
    short pressScreenY;            /* 0x52 */
    short pressTouchX;             /* 0x54 */
    short pressTouchY;             /* 0x56 */
    void *receiver;                /* 0x58 the object the callbacks run on */
    SceneCallback step;            /* 0x5C called every frame while set */
    /* 0x64 set to the radio button press handler by AddRadioButton's third
     * flag; meaning unknown. */
    SceneCallback callback64;
    SceneCallback press;           /* 0x6C called with the object when it is touched */
    SceneCallback release;         /* 0x74 probably when the touch is let go */
    SceneCallback leave;           /* 0x7C probably when the touch slides off */
    /* 0x84 set to the radio button press handler by AddRadioButton's
     * second flag; meaning unknown. */
    SceneCallback callback84;
    SceneCallback hold8C;          /* 0x8C see MenuSprite */
    SceneCallback hold94;          /* 0x94 */
    SceneCallback callback9C;      /* 0x9C */
    SceneCallback callbackA4;      /* 0xA4 */
    SceneCallback callbackAC;      /* 0xAC */
    SceneCallback done;            /* 0xB4 when its animation (or fade) ends */
    unsigned char id;              /* 0xBC free for the owner (the keyboard keeps key numbers) */
    unsigned char padBD[0xC0 - 0xBD];
    unsigned char sound[8];        /* 0xC0 a sound handle (DestructSoundPlayer) */
};
DISPLAY_FIELD(DisplayObject, layout, 0x04);
DISPLAY_FIELD(DisplayObject, parent, 0x08);
DISPLAY_FIELD(DisplayObject, timer, 0x0C);
DISPLAY_FIELD(DisplayObject, screenX, 0x10);
DISPLAY_FIELD(DisplayObject, x, 0x14);
DISPLAY_FIELD(DisplayObject, order, 0x18);
DISPLAY_FIELD(DisplayObject, touchWidth, 0x1A);
DISPLAY_FIELD(DisplayObject, touchIndex, 0x1E);
DISPLAY_FIELD(DisplayObject, flags, 0x20);
DISPLAY_FIELD(DisplayObject, flags21, 0x21);
DISPLAY_FIELD(DisplayObject, motion, 0x24);
DISPLAY_FIELD(DisplayObject, motionAnimation, 0x34);
DISPLAY_FIELD(DisplayObject, motionNextAnimation, 0x36);
DISPLAY_FIELD(DisplayObject, motionX, 0x38);
DISPLAY_FIELD(DisplayObject, motionFlags, 0x40);
DISPLAY_FIELD(DisplayObject, keyframeCount, 0x48);
DISPLAY_FIELD(DisplayObject, pressScreenX, 0x50);
DISPLAY_FIELD(DisplayObject, pressTouchY, 0x56);
DISPLAY_FIELD(DisplayObject, receiver, 0x58);
DISPLAY_FIELD(DisplayObject, step, 0x5C);
DISPLAY_FIELD(DisplayObject, callback64, 0x64);
DISPLAY_FIELD(DisplayObject, press, 0x6C);
DISPLAY_FIELD(DisplayObject, release, 0x74);
DISPLAY_FIELD(DisplayObject, leave, 0x7C);
DISPLAY_FIELD(DisplayObject, callback84, 0x84);
DISPLAY_FIELD(DisplayObject, done, 0xB4);
DISPLAY_FIELD(DisplayObject, id, 0xBC);
DISPLAY_FIELD(DisplayObject, sound, 0xC0);
DISPLAY_CHECK(sizeof(DisplayObject) == 0xC8);

/* ---- CDisplayObjectContainer -----------------------------------------------
 * The children are an MSL-style std::vector<CDisplayObject *>: data, size
 * and capacity, grown by AddChild (AddDisplayChild, inlined
 * push_back) and freed by DestroyVectorStorage_02001dd4. */
typedef struct DisplayChildVector {
    DisplayObject **data;
    unsigned int size;
    unsigned int capacity;
} DisplayChildVector;
DISPLAY_CHECK(sizeof(DisplayChildVector) == 0xC);

/* The vector's iterator is a plain pointer wrapped in a struct; the
 * reverse iterator (rbegin 0200ffb8, rend 02010028, * 0200fff4,
 * ++ 02010008, != 0200ffa0) keeps the base position in `current` and
 * stores current - 1 in `deref` when it is dereferenced. The touch pass,
 * update and layout walk the children backwards (lowest order first);
 * DrawWidgetChildren walks forwards. */
typedef struct DisplayIterator {
    DisplayObject **position;
} DisplayIterator;
typedef struct DisplayReverseIterator {
    DisplayObject **deref;
    DisplayObject **current;
} DisplayReverseIterator;

/* Built by ConstructDisplayContainer (0x0200fe84) or ConstructDisplayContainerB
 * (0x0200feb4, the same code), vtable 020c085c. */
struct DisplayContainer {
    DisplayObject object;
    DisplayChildVector children;   /* 0xC8 */
    /* 0xD4 nonzero: the touch pass and the hit test first sort the children
     * by `order` (QuickSort with ComparePriorityGreater). */
    unsigned char sortChildren;
    unsigned char padD5[0xD8 - 0xD5];
};
DISPLAY_FIELD(DisplayContainer, children, 0xC8);
DISPLAY_FIELD(DisplayContainer, sortChildren, 0xD4);
DISPLAY_CHECK(sizeof(DisplayContainer) == 0xD8);

/* ---- CRadioButtonContainer -------------------------------------------------
 * A container of CDisplayButtons of which one is selected. Built by
 * ConstructRadioButtonContainer (vtable 020c0808): its receiver is itself, its press
 * callback sets `pressed`, its release and leave callbacks clear it, and
 * it sets DISPLAY_PASS_TOUCH. Buttons added with AddRadioButton
 * call OnRadioButtonPressed on it when pressed; that selects the button
 * (SelectRadioButton) and calls onChange. GraphicsButtonGroup in
 * wwdiy/graphics_editor.h is the same class. */
typedef struct DisplayRadioGroup {
    DisplayObject object;
    DisplayChildVector children;   /* 0xC8 */
    unsigned char sortChildren;    /* 0xD4 */
    unsigned char padD5;
    short selected;                /* 0xD6 index of the selected button; negative for none (the constructor sets 0) */
    short previous;                /* 0xD8 the one selected before it */
    /* 0xDA nonzero: a button press selects only while the group itself is
     * pressed (`pressed`). */
    unsigned char needsPress;
    unsigned char pressed;         /* 0xDB set by the group's press callback (SetFlagDbTrue) */
    void *handlerReceiver;         /* 0xDC the object onChange runs on (SetWidgetHandler) */
    SceneCallback onChange;        /* 0xE0 called with the group after a new selection */
} DisplayRadioGroup;
DISPLAY_FIELD(DisplayRadioGroup, children, 0xC8);
DISPLAY_FIELD(DisplayRadioGroup, selected, 0xD6);
DISPLAY_FIELD(DisplayRadioGroup, previous, 0xD8);
DISPLAY_FIELD(DisplayRadioGroup, needsPress, 0xDA);
DISPLAY_FIELD(DisplayRadioGroup, pressed, 0xDB);
DISPLAY_FIELD(DisplayRadioGroup, handlerReceiver, 0xDC);
DISPLAY_FIELD(DisplayRadioGroup, onChange, 0xE0);
DISPLAY_CHECK(sizeof(DisplayRadioGroup) == 0xE8);

/* The radio callback table at 020c050c (8-byte member pointers with no
 * `this` adjustment): the entries the group and its buttons store. */
enum DisplayRadioHandler {
    DISPLAY_RADIO_CAST_DISPATCH = 0,   /* 0200fc9c CastAndDispatchObject */
    DISPLAY_RADIO_SELECT_PRESS = 1,    /* SelectNodeEntryByCast, button press (0x6C) */
    DISPLAY_RADIO_SELECT_84 = 2,       /* SelectNodeEntryByCast, button callback84 */
    DISPLAY_RADIO_RELEASE_LEAVE = 3,   /* SetFlagDbFalse, group leave (0x7C) */
    DISPLAY_RADIO_PRESS = 4,           /* SetFlagDbTrue, group press (0x6C) */
    DISPLAY_RADIO_SELECT_64 = 5,       /* SelectNodeEntryByCast, button callback64 */
    DISPLAY_RADIO_RELEASE = 6          /* SetFlagDbFalse, group release (0x74) */
};

/* ---- CActiveMessage --------------------------------------------------------
 * A container whose children are one sprite per character of a text,
 * built by BuildTextGlyphs (vtable 020c07b4). Its TICK is
 * ApplyWidgetWaveOffsets, and its REMOVE_CHILD_AT and REMOVE_ALL delete the
 * children it allocated. */
#define DISPLAY_MESSAGE_WAVE 1          /* DisplayMessage.effect */
#define DISPLAY_WAVE_STEPS 16           /* entries of the wave table 020b755c */
typedef struct DisplayMessage {
    DisplayContainer container;
    /* 0xD8 DISPLAY_MESSAGE_WAVE: each character is moved to the next entry
     * of the wave table, two steps apart, as the timer runs. */
    int effect;
} DisplayMessage;
DISPLAY_FIELD(DisplayMessage, effect, 0xD8);

/* ---- CDisplayObjectFade ----------------------------------------------------
 * Fades one or both screens by setting their master brightness
 * (ScreenSettings at gScreens + 0x0C, named `busy` in wwdiy/scene.h).
 * Built by ConstructDisplayFade (0x02011f90, vtable 020c064c): both
 * screens, mode none, 16 frames, hidden, DisplayFlags21.blocksTouch set.
 * StartDisplayFade (StartDisplayFade) shows it and restarts the timer;
 * its TICK, UpdateDisplayFade, writes the brightness. */
enum DisplayFadeMode {
    DISPLAY_FADE_NONE = 0,
    DISPLAY_FADE_IN = 1,            /* from full brightness change to 0, then hide */
    DISPLAY_FADE_OUT = 2            /* from 0 to full brightness change */
};
#define DISPLAY_FADE_MAIN 0x10      /* `screens` bits (GRAPHICS_MAIN_ENGINE) */
#define DISPLAY_FADE_SUB 0x20       /* (GRAPHICS_SUB_ENGINE) */
#define DISPLAY_FADE_BOTH 0x30
#define DISPLAY_BRIGHTNESS_MAX 16   /* master brightness: -16 black, 16 white */
typedef struct DisplayFade {
    DisplayObject object;
    int screens;                   /* 0xC8 DISPLAY_FADE_MAIN | DISPLAY_FADE_SUB */
    int mode;                      /* 0xCC enum DisplayFadeMode */
    int duration;                  /* 0xD0 frames */
    int hold;                      /* 0xD4 frames after the fade before it ends */
    unsigned char toBlack;         /* 0xD8 nonzero: brightness -16 (black), else 16 (white) */
    unsigned char padD9[0xDC - 0xD9];
} DisplayFade;
DISPLAY_FIELD(DisplayFade, screens, 0xC8);
DISPLAY_FIELD(DisplayFade, mode, 0xCC);
DISPLAY_FIELD(DisplayFade, duration, 0xD0);
DISPLAY_FIELD(DisplayFade, hold, 0xD4);
DISPLAY_FIELD(DisplayFade, toBlack, 0xD8);

/* ---- CSprite ---------------------------------------------------------------
 * Built by ConstructSprite / _02011758 (the same code, vtable
 * 020c0694): target DISPLAY_SPRITE_DEFAULT_TARGET, id 0, animationBase 0.
 * `image` is the sprite's cell animation object (constructed by 02009e34,
 * freed by 02009ec8). */
#define DISPLAY_SPRITE_DEFAULT_TARGET 0x18  /* GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ */
#define DISPLAY_SPRITE_IMAGE_PLAY_ONCE 3    /* imageMode with DisplayMotionFlags.playOnce */
/* OAM attribute 2 in `attributes`: bits 0-9 the character (tile) number,
 * 10-11 the priority, 12-15 the palette. */
#define DISPLAY_OAM_CHAR_MASK 0x3FF
typedef struct DisplaySpriteControl {
    DisplayObject object;
    union {
        unsigned char image[0x164 - 0xC8]; /* 0xC8 SetSpriteAnimationIndex, GetSpriteTileNumber */
        struct {
            /* 0xC8 the OBJ index of the sprite, probably (BuildTextGlyphs
             * numbers its characters from the index it is given;
             * GetSpriteTileNumber takes its address). */
            short objIndex;
            unsigned char imagePadCA[0xE0 - 0xCA];
            const void *cells;        /* 0xE0 SetSpriteAnimParams */
            const void *animations;   /* 0xE4 the animation bank (SetSpriteAnimParams) */
            /* 0xE8 the frame timer of the image (NNS_G2dTickCellAnimation,
             * NNS_G2dRestartCellAnimation, RestartSpriteImageAnimation). */
            unsigned char frameTimer[8];
            int imageF0;              /* 0xF0 cleared when the keyframe animation changes */
            unsigned char imagePadF4[0x100 - 0xF4];
            int imageMode;            /* 0x100 0, or DISPLAY_SPRITE_IMAGE_PLAY_ONCE */
            unsigned char imagePad104[0x164 - 0x104];
        };
    };
    unsigned short attributes;     /* 0x164 OAM attribute 2 */
    unsigned char pad166[0x16C - 0x166];
    short target;                  /* 0x16C VRAM target flags (GRAPHICS_* of wwdiy/canvas.h) */
    /* 0x16E added to every animation number taken from the layout record
     * (ApplySpriteLayoutRecord, SetEntryAnimation). */
    short animationBase;
} DisplaySpriteControl;
DISPLAY_FIELD(DisplaySpriteControl, image, 0xC8);
DISPLAY_FIELD(DisplaySpriteControl, cells, 0xE0);
DISPLAY_FIELD(DisplaySpriteControl, animations, 0xE4);
DISPLAY_FIELD(DisplaySpriteControl, frameTimer, 0xE8);
DISPLAY_FIELD(DisplaySpriteControl, imageF0, 0xF0);
DISPLAY_FIELD(DisplaySpriteControl, imageMode, 0x100);
DISPLAY_FIELD(DisplaySpriteControl, attributes, 0x164);
DISPLAY_FIELD(DisplaySpriteControl, target, 0x16C);
DISPLAY_FIELD(DisplaySpriteControl, animationBase, 0x16E);
DISPLAY_CHECK(sizeof(DisplaySpriteControl) == 0x170);

/* CDisplayButton: a sprite with one more word (ConstructDisplayButton,
 * vtable 020c0724). Radio groups hold these; OnRadioButtonPressed and
 * ResetRadioButtons cast their children to it with __dynamic_cast. */
typedef struct DisplayButton {
    DisplaySpriteControl sprite;
    int unknown170;                /* 0x170 set to 0 by the constructor */
} DisplayButton;
DISPLAY_CHECK(sizeof(DisplayButton) == 0x174);

/* Button states: index into the layout record's `animations`
 * (MenuLayout.animations) for SetEntryAnimation. ResetRadioButtons puts
 * every button of a radio group in state 1 and SelectRadioButton the
 * selected one in state 0. */
#define DISPLAY_BUTTON_SELECTED 0
#define DISPLAY_BUTTON_UNSELECTED 1

/* ---- Layout records ---------------------------------------------------------
 * A 0x40-byte record of a layout table, as APPLY_LAYOUT reads it
 * (ApplyDisplayLayout 0x0200e4c8, ApplySpriteLayoutRecord); MenuLayout
 * in wwdiy/menu_ui.h is the same record. Sprite arrays built from a table
 * are DisplaySpriteControl[] (AttachSpriteWidgetToVector) or DisplayButton[]
 * (AddRadioButtonArray), one record each. */
typedef struct DisplayLayout {
    /* 0x00 the low byte is the sprite's VRAM target, GRAPHICS_OBJ added
     * (ApplySpriteLayoutRecord). */
    short target;
    short x;                       /* 0x02 */
    short y;                       /* 0x04 */
    unsigned char touchWidth;      /* 0x06 */
    unsigned char touchHeight;     /* 0x07 */
    short animations[4];           /* 0x08 by button state; [0] is the first animation */
    int hint;                      /* 0x10 MenuLayout.hint */
    short pressSound;              /* 0x14 MenuLayout.pressSound */
    unsigned char pad16[0x18 - 0x16];
    SceneCallback press;           /* 0x18 copied to DisplayObject.press */
    SceneCallback release;         /* 0x20 */
    SceneCallback leave;           /* 0x28 */
    SceneCallback callback84;      /* 0x30 */
    SceneCallback callback64;      /* 0x38 */
} DisplayLayout;
DISPLAY_FIELD(DisplayLayout, touchWidth, 0x06);
DISPLAY_FIELD(DisplayLayout, animations, 0x08);
DISPLAY_FIELD(DisplayLayout, pressSound, 0x14);
DISPLAY_FIELD(DisplayLayout, press, 0x18);
DISPLAY_FIELD(DisplayLayout, callback64, 0x38);
DISPLAY_CHECK(sizeof(DisplayLayout) == 0x40);
#define DISPLAY_LAYOUT_RECORD_SIZE 0x40

#endif
