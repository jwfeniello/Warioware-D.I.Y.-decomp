/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapDateParts ov005_021de774_usa_call
#define CompareDates ov005_021de788_usa_body
#define ClearCenterSpriteSet ov005_021deefc_usa
#define ConstructCenterList ov005_021def14_usa_call
#define DestructCenterList ov005_021def34_usa_call
#define ConstructCenterSender ov005_021defa8_usa_call
#define ConstructCenterReceiver ov005_021defd8_usa_call
#define DestructCenterLink ov005_021dfb78_usa_call
#define OnCenterOverlayLoaded ov005_021e0bb8_usa_call
#define MoveCenterSprite ov005_021e3ba4_usa_call
#define ReplaceCenterKeyboard ov005_021e3c24_usa_call
#define CancelWiiSearch ov005_021e5038_usa_call
#define DoNothing_021e51ec ov005_021e51ec_usa_call
#define DoNothing_021e552c ov005_021e552c_usa_call
#define DestructMpSRHandleBase target_02018698
#define gCenterListVtable target_022068dc
#define gMpSimpleSendHandleVtable target_020c0acc
#define gMpSimpleRecvHandleVtable target_020c0a94
#define ConstructDisplayContainer target_0200fe84
#define DestructDisplayContainerBase target_02011b80
#define ConstructMpSendHandle target_0201880c
#define ConstructMpRecvHandle target_02018b58
#define ResumeConnectMenu target_021e506c
#define ClearLinkError target_021ff934
#define CloseLink target_021ff514
#define StopSoundEffect target_02005bb0
/* NAMES END */
#include "wwdiy/center_calls.h"

extern int gCenterListVtable;       /* vtable of CCenter::MyDisplayObjectContainer */
extern const MpHandleVtable gMpSimpleSendHandleVtable;   /* vtable of CMpSimpleSendHandle */
extern const MpHandleVtable gMpSimpleRecvHandleVtable;   /* vtable of CMpSimpleRecvHandle */
void ConstructDisplayContainer(MenuList *list);
void DestructDisplayContainerBase(MenuList *list);
void ConstructMpSendHandle(MpSimpleSendHandle *handle);
void ConstructMpRecvHandle(MpSimpleRecvHandle *handle);
void DestructMpSRHandleBase(void *handle);
void ResumeConnectMenu(CenterScene *scene);
void ClearLinkError(CenterScene *scene);

/* Swaps two numbers (the years, months or days of two dates). */
void SwapDateParts(int *a, int *b)
{
    int old = *a;

    *a = *b;
    *b = old;
}

/* Compares two dates: 0 the same day, 1 the first is the earlier, -1 the
 * second is. */
int CompareDates(int year1, int month1, int day1, int year2, int month2, int day2)
{
    if (year1 == year2) {
        if (month1 == month2) {
            if (day1 == day2)
                return 0;
            if (day1 < day2)
                return 1;
        } else if (month1 < month2) {
            return 1;
        }
    } else if (year1 < year2) {
        return 1;
    }
    return -1;
}

/* Constructor of a set of sprite files: nothing loaded. */
void ClearCenterSpriteSet(CenterSpriteSet *set)
{
    set->cellFile = 0;
    set->animationFile = 0;
    set->cells = 0;
    set->animations = 0;
}

/* Constructor and destructor of the Center's widget list (class
 * CCenter::MyDisplayObjectContainer, a list with its own touch pass). */
MenuList *ConstructCenterList(MenuList *list)
{
    ConstructDisplayContainer(list);
    list->vtable = &gCenterListVtable;
    return list;
}

MenuList *DestructCenterList(MenuList *list)
{
    DestructDisplayContainerBase(list);
    return list;
}

/* ---- The link's handles (CenterLink) ------------------------------------- */

/* Constructor of a sending handle: nothing to send. */
MpSimpleSendHandle *ConstructCenterSender(MpSimpleSendHandle *handle)
{
    ConstructMpSendHandle(handle);
    handle->send.base.vtable = &gMpSimpleSendHandleVtable;
    handle->data = 0;
    handle->dataSize = 0;
    handle->send.base.size = 0;
    return handle;
}

/* Constructor of a receiving handle: no buffer. */
MpSimpleRecvHandle *ConstructCenterReceiver(MpSimpleRecvHandle *handle)
{
    ConstructMpRecvHandle(handle);
    handle->recv.base.vtable = &gMpSimpleRecvHandleVtable;
    handle->buffer = 0;
    handle->bufferSize = 0;
    handle->recv.base.size = 0;
    return handle;
}

/* Destructor of the link: destroys its four handles. */
CenterLink *DestructCenterLink(CenterLink *link)
{
    DestructMpSRHandleBase(&link->commandIn);
    DestructMpSRHandleBase(&link->commandOut);
    DestructMpSRHandleBase(&link->dataIn);
    DestructMpSRHandleBase(&link->dataOut);
    return link;
}

/* ---- The scene ------------------------------------------------------------ */

/* Runs when the overlay for scene mode 7, the Center, has been loaded: empty
 * in this version. */
void OnCenterOverlayLoaded(void)
{
}

/* Moves a sprite to (x, y). */
void MoveCenterSprite(MenuSprite *sprite, int x, int y)
{
    sprite->x = x;
    sprite->y = y;
}

/* The second entry of a vtable: the deleting destructor. */
typedef struct DeletableVtable {
    void (*destruct)(void *self);
    void (*destructAndFree)(void *self);
} DeletableVtable;

/* Puts `keyboard` (or 0) into the scene's keyboard pointer and deletes the
 * one that was there. */
void ReplaceCenterKeyboard(Keyboard **slot, Keyboard *keyboard)
{
    Keyboard *old = *slot;

    if (old != keyboard) {
        if (old != 0)
            (*(const DeletableVtable **)old)->destructAndFree(old);
        *slot = keyboard;
    }
}

/* The search for a Wii was cancelled: closes the link, stops the waiting
 * sound and goes back to the connection menu. */
void CancelWiiSearch(CenterScene *scene)
{
    CloseLink(scene, 0);
    ClearLinkError(scene);
    StopSoundEffect(scene->soundA, CENTER_SOUND_STOP_FRAMES);
    ResumeConnectMenu(scene);
}

/* Steps with nothing to do: the page waits for a button. */
void DoNothing_021e51ec(void)
{
}

void DoNothing_021e552c(void)
{
}
