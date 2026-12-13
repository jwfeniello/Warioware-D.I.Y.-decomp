/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetTouchButtonState main_0200e56c_usa_embedded_dispatch
#define gTouchInput target_020c97d8
#define UpdateButton target_0200ea68
#define IsPointPairDifferent target_0200e7ac
#define GetTouchHistoryEntry target_02005950
#define GetTouchPosition target_020059b4
#define GetInputStateByte810 target_020059d8
#define GetInputStateByte811 target_020059e0
#define IsButtonJustPressed target_020059e8
#define IsButtonJustReleased target_02005a2c
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"
#include "wwdiy/system.h"

/* Touch input helpers: whether the pen went down / up in the newest
 * sample (bytes 0x810 and 0x811 of gTouchInput) or in history entry i,
 * and whether entry i differs from the one before it (the pen moved). */
extern "C" int GetInputStateByte810(...);
extern "C" int GetInputStateByte811(...);
extern "C" int IsButtonJustPressed(...);
extern "C" int IsButtonJustReleased(...);
extern "C" int IsPointPairDifferent(...);
extern "C" int UpdateButton(...);
extern "C" TouchSample * GetTouchHistoryEntry(...);
extern "C" TouchSample * GetTouchPosition(...);

/* Byte 4 of a touch sample: nonzero while the pen is down. */
#define TOUCH_DOWN(sample) (*(unsigned short *)(sample)->rest)

/* The TOUCHED and slot 12 virtual calls, declared with the variadic
 * signatures the code was matched with. */
struct TouchedVirtual {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual int Touched(...);
    virtual int TouchedAt(...);
};

/* The touch handling of one object in the touch pass (called by its TOUCH,
 * IsChildWidgetTouchable): runs UpdateButton, which calls the touch
 * callbacks, and returns whether the touch counts as handled. Normally it
 * looks at the newest sample once, telling UpdateButton the pen moved when
 * any two of this frame's samples differ (at most TOUCH_MAX_SAMPLES). With
 * flags21.bit3 it goes through each of this frame's history entries from
 * the oldest, keeping the entry in touchIndex. A touch counts as on the
 * object when it is inside it and not `blocked`. Nothing without a
 * receiver. */
extern "C" int UpdateWidgetTouchButtonState(DisplayObject *object, int handled, int blocked) {
    if (object->receiver == 0)
        return 0;
    int result = handled;

    if (!object->flags21.bit3) {
        result = 0;
        object->touchIndex = 0;
        unsigned int count = gTouchInput.unknown4 + 1;
        if (count > TOUCH_MAX_SAMPLES)
            count = TOUCH_MAX_SAMPLES;
        for (unsigned int i = 0; i < count - 1; ++i)
            result = (result | IsPointPairDifferent(&gTouchInput, i)) != 0;
        int inside = 0;
        int touched = 0;
        int down = TOUCH_DOWN(GetTouchPosition(&gTouchInput)) != 0;
        if (down && ((TouchedVirtual *)object)->Touched() != 0)
            touched = 1;
        if (touched && blocked == 0)
            inside = 1;
        down = TOUCH_DOWN(GetTouchPosition(&gTouchInput)) != 0;
        int pressed = GetInputStateByte810(&gTouchInput);
        result = (handled | UpdateButton(object, down, inside, pressed, GetInputStateByte811(&gTouchInput), result, handled)) != 0;
    } else {
        unsigned int count = gTouchInput.unknown4 + 1;
        if (count > TOUCH_MAX_SAMPLES)
            count = TOUCH_MAX_SAMPLES;
        int inside;
        int i = count - 2;
        int unblocked = blocked == 0;
        for (; i >= 0; --i) {
            inside = 0;
            object->touchIndex = i;
            int touched = 0;
            int down = TOUCH_DOWN(GetTouchHistoryEntry(&gTouchInput, i)) != 0;
            if (down && ((TouchedVirtual *)object)->TouchedAt(i) != 0)
                touched = 1;
            if (touched && unblocked)
                inside = 1;
            down = TOUCH_DOWN(GetTouchHistoryEntry(&gTouchInput, i)) != 0;
            int pressed = IsButtonJustPressed(&gTouchInput, i);
            int released = IsButtonJustReleased(&gTouchInput, i);
            result = (result | UpdateButton(object, down, inside, pressed, released, IsPointPairDifferent(&gTouchInput, (unsigned int)i), handled)) != 0;
        }
    }
    return result;
}
