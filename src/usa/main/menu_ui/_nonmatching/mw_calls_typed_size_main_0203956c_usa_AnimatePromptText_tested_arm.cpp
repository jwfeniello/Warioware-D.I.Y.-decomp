/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimatePromptText main_0203956c_usa_AnimatePromptText
#define PushMotionKeyframe target_0200d78c
#define gSceneSteps target_020c1478
#define gNoCallback target_020bfc00
#define CountTextCharacters target_0200b4f0
#define MoveMotionIntoPosition target_0200ee98
#define ClearMotion target_0200d814
#define CopyTilemapRectangle target_0200906c
#define FillTilemapSequence target_02009770
#define SetTilemapRectPalette target_02009578
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_021a0b48[];
extern MemberCallbackRecord gNoCallback, gSceneSteps[];
int CountTextCharacters(u8 *);
void MoveMotionIntoPosition(u8 *), ClearMotion(u8 *),
    PushMotionKeyframe(u8 *, int, int, int, int, int, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    FillTilemapSequence(u8 *, int, int, int, int, int),
    SetTilemapRectPalette(u8 *, int, int, int, int, int);
}

extern "C" void AnimatePromptText(u8 *s, u8 *text, int hold) {
    if (!text || !s[0x23e6])
        return;
    MoveMotionIntoPosition(s + 0xe14);
    *(u8 **)(s + 0x23d8) = text;
    int y = *(short *)(s + 0xe2a);
    u16 enter = ((32 - y) / 4) / 2;
    if (enter < 1)
        enter = 1;
    int length = CountTextCharacters(text);
    u16 begin = enter + 16;
    u16 time = begin + length * 6 + (hold >= 0 ? hold : 0);
    u16 end = time;
    time = time + 16;
    u16 leave = time;
    time = time + 1;
    int finish = (u16)(time);
    *(short *)(s + 0xe28) = 2;
    *(short *)(s + 0xe2a) = 0;
    ClearMotion(s + 0xe38);
    PushMotionKeyframe(s + 0xe38, 0, -1, 0, y, 1, 1);
    PushMotionKeyframe(s + 0xe38, enter, -1, 0, 31, 1, 9);
    PushMotionKeyframe(s + 0xe38, begin, -1, 0, 0, 1, 9);
    if (hold < 0) {
        *(MemberCallbackRecord *)(s + 0xec8) = gNoCallback;
    } else {
        PushMotionKeyframe(s + 0xe38, end, -1, 0, 0, 1, 1);
        PushMotionKeyframe(s + 0xe38, leave, -1, 0, 31, 0, 1);
        PushMotionKeyframe(s + 0xe38, finish, -1, 0, 32, 0, 1);
        MemberCallbackRecord cb = gSceneSteps[51];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(s + 0xec8) = cb;
    }
    MemberCallbackRecord cb = gSceneSteps[23];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xeb8) = cb;
    CopyTilemapRectangle(target_021a0b48, 0, 20, 32, 4, s + 0x238c, 0, 0);
    FillTilemapSequence(target_021a0b48, 4, 21, 0xe010, 27, 3);
    SetTilemapRectPalette(target_021a0b48, 3, 20, 29, 4, 14);
}