/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateListHandle ov004_021e8f48_usa_Function
#define ShowNumberSprites target_021e4eb4
#define gLessonStepCounts target_021ea6c4
#define GetCompanyListTop target_021ea4b8
#define GetDisplayObjectY target_0200eeec
#define HwDivide64ThenConvert target_0208f6d8
#define DrawCachedRowLabel target_021de8ec
#define gTouchInput target_020c97d8
#define GetCurrentTouchY target_021e7c00
#define FinishListScroll target_021e8618
#define PlaySoundOnce target_02005bbc
#define StopSoundPlayer target_02005be0
#define InvokeWidgetCallback target_0200e814
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
#include "wwdiy/company.h"

extern "C" u8 gCompanyRoom;
extern "C" u8 gCompanyLesson;
extern "C" u8 gTouchInput[];
/* data_ov004_021ea6c4: the step counts of the three game lessons, twice
 * (6, 8, 8, 6, 8, 8); the second copy is read here. */
extern "C" u8 gLessonStepCounts[];
extern "C" s32 GetCurrentTouchY(void *a);
/* Fixed-point division: (a << 12) / b, probably. */
extern "C" s32 HwDivide64ThenConvert(s32 a, s32 b);
extern "C" s32 GetCompanyListTop(void *p, s32 mode);
extern "C" void FinishListScroll(void *p, void *obj);
extern "C" void PlaySoundOnce(void *a, s32 b);
extern "C" void StopSoundPlayer(void *a, s32 b);
extern "C" void InvokeWidgetCallback(void *obj);
extern "C" s32 GetDisplayObjectY(void *obj);
extern "C" void ShowNumberSprites(void *p, void *obj, s32 a, s32 b, s32 c);
extern "C" void DrawCachedRowLabel(void *a, s32 b, s32 c, const char *d, s32 e, s32 f, s32 g, s32 h);

/* The handle sprite as the code calls it: virtual slot 7 (offset 0x1C)
 * redraws it, probably. */
struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void fn1c();
};

/* The handle runs from y HANDLE_TOP to HANDLE_TOP + barTravel. */
#define HANDLE_TOP 0x32
#define ROWS_SHOWN 4
#define ROW_HEIGHT 32              /* pixels per row, as a shift of 5 */
/* widgets[0] (the list position) rests at REST_Y; dragged past
 * SCROLL_DOWN_Y or SCROLL_UP_Y the list scrolls a row. */
#define REST_Y (-4)
#define SCROLL_DOWN_Y (-0x24)
#define SCROLL_UP_Y 0x1c
#define DRAG_SOUND 0x2e            /* COMPANY_SOUND_SCROLL */
/* The rows of the steps list beyond the four shown: row -1 (y 1) and
 * row 4 (y 21) of DrawCachedRowLabel, numbered by stepSprites[0] and [5]. */
#define EDGE_LABEL_SLOT 4
#define ROW_ABOVE_Y 1
#define ROW_BELOW_Y 0x15
/* unknown2B4C: the edge row drawn last. */
#define EDGE_ABOVE 1
#define EDGE_BELOW 2

/* The reads and writes below keep the widths (unsigned halfwords) and the
 * arithmetic of the retail code; the plain field forms compile
 * differently. */
#define H(field) (*(u16 *)&(field))

/* Starts a scroll of the list in direction `state` (scrollState: 1 down,
 * 2 up) by as many rows as the list position has moved. */
#define SET_TILT(s, state)                                       \
    do {                                                         \
        s->scrollState = (state);                                \
        s32 a_ = s->widgets[0].y + 4;                            \
        if (a_ < 0) {                                            \
            a_ = -a_;                                            \
        }                                                        \
        s->scrollSteps = (u16)(a_ / ROW_HEIGHT);                 \
        FinishListScroll(s, &s->widgets[0]);                \
        PlaySoundOnce(s->base.sounds[1], DRAG_SOUND);            \
    } while (0)

#define SHOW1(s, step, y, steps) \
    DrawCachedRowLabel(&s->labels, GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, EDGE_LABEL_SLOT, \
                       s->steps[step], 8, 4, 6, y)
#define SHOW(s, step, y, lesson)                      \
    switch (lesson) {                                 \
    case 0: SHOW1(s, step, y, lesson0Steps); break;   \
    case 1: SHOW1(s, step, y, lesson1Steps); break;   \
    case 2: SHOW1(s, step, y, lesson2Steps); break;   \
    }

/* The step of the list's scroll handle (listSprites[1], `obj`). While it
 * is dragged it follows the touch within the bar and moves the list
 * position (widgets[0]) to match, scrolling a row when that passes a
 * row's height; otherwise it follows the list position. In the steps room
 * it also draws the step entering at the top or bottom edge while the
 * list moves. Then it redraws the handle. */
extern "C" void UpdateListHandle(CompanyScene *s, Obj *obj)
{
    CompanySprite *handle = (CompanySprite *)obj;
    u8 room = gCompanyRoom;
    if (s->dragging == 1) {
        H(handle->y) = (u16)(GetCurrentTouchY(gTouchInput) - H(s->dragTouchY) + H(s->dragHandleY));
        s32 y = handle->y;
        if (y < HANDLE_TOP) {
            H(handle->y) = HANDLE_TOP;
        } else {
            s32 bottom = H(s->barTravel) + HANDLE_TOP;
            if (bottom < y) {
                H(handle->y) = (u16)bottom;
            }
        }
        s32 rows = s->listCount - ROWS_SHOWN;
        s32 travel = H(s->barTravel);
        s32 scale = 0;
        if (travel != 0) {
            scale = HwDivide64ThenConvert(rows << 5, travel);
        }
        s32 offset = scale * (handle->y - HANDLE_TOP);
        s32 top = GetCompanyListTop(s, room);
        H(s->widgets[0].y) = (u16)((s16)(top << 5) + (s16)(REST_Y - (offset >> 12)));
        s32 listY = s->widgets[0].y;
        if (listY <= SCROLL_DOWN_Y) {
            SET_TILT(s, 1);
        } else if (listY >= SCROLL_UP_Y) {
            SET_TILT(s, 2);
        } else {
            StopSoundPlayer(s->base.sounds[1], 0);
        }
        InvokeWidgetCallback(&s->widgets[0]);
    } else {
        s32 top = GetCompanyListTop(s, room);
        s32 d = (top << 5) - GetDisplayObjectY(&s->widgets[0]) - 4;
        u8 lastTop = s->listLastTop;
        s32 scale = 0;
        if (lastTop != 0) {
            scale = HwDivide64ThenConvert(H(s->barTravel), lastTop << 5);
        }
        H(s->listSprites[1].y) = (u16)(((d * scale) >> 12) + HANDLE_TOP);
    }
    u8 steps[COMPANY_GAME_LESSONS];
    steps[0] = gLessonStepCounts[3];
    steps[1] = gLessonStepCounts[4];
    steps[2] = gLessonStepCounts[5];
    s32 first = GetCompanyListTop(s, room);
    u8 room2 = gCompanyRoom;
    u8 lesson = gCompanyLesson;
    if (room2 == COMPANY_ROOM_STEPS) {
        if (GetDisplayObjectY(&s->widgets[0]) > REST_Y && s->unknown2B4C != EDGE_ABOVE) {
            if (first != 0) {
                if (s->stepRowsLeft >= -1) {
                    ShowNumberSprites(s, &s->stepSprites[0], first, 0, 1);
                    SHOW(s, first - 1, ROW_ABOVE_Y, lesson);
                } else {
                    ShowNumberSprites(s, &s->stepSprites[0], first, 0, 0);
                }
            }
            s->unknown2B4C = EDGE_ABOVE;
        } else if (GetDisplayObjectY(&s->widgets[0]) <= REST_Y && s->unknown2B4C != EDGE_BELOW) {
            if (first != steps[lesson] - ROWS_SHOWN) {
                if (s->stepRowsLeft >= ROWS_SHOWN) {
                    ShowNumberSprites(s, &s->stepSprites[5], first + 5, 0, 1);
                    SHOW(s, first + ROWS_SHOWN, ROW_BELOW_Y, lesson);
                } else {
                    ShowNumberSprites(s, &s->stepSprites[5], first + 5, 0, 0);
                }
            }
            s->unknown2B4C = EDGE_BELOW;
        }
    }
    obj->fn1c();
}
