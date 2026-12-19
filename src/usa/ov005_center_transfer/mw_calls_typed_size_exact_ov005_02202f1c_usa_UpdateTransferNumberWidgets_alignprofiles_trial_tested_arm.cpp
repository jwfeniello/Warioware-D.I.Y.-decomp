/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferNumberWidgets ov005_02202f1c_usa_UpdateTransferNumberWidgets_v0
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SplitNumberIntoDigits target_021de7d4
#define IsAnimationFinished target_02047940
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;

struct Widget {
    u8 body[368];
};

struct B0 {
    u8 b0[56];
};

struct B1 {
    u8 b1[4];
};

struct D : B0, B1 {};

struct Flags {
    unsigned char visible : 1;
};

extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[];
int IsAnimationFinished(u8 *);
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short),
    SplitNumberIntoDigits(unsigned *, unsigned, unsigned);
}

extern "C" void UpdateTransferNumberWidgets(u8 *s, bool enabled) {
    unsigned pair[2];
    u8 *list = s + 0x3738;
    if (*(int *)list <= 0 && enabled)
        return;
    s[0x28e42] = 0;
    if (IsAnimationFinished(list) && !enabled)
        return;
    ((Flags *)(s + 0x3740))->visible = enabled;
    SetControlVisibility(s + 0x3714, 1);
    *(B1 **)(s + 0x376c) = static_cast<B1 *>((D *)s);
    {
        MemberCallbackRecord next = target_02205fa0[88];
        next.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(s + 0x37c0) = next;
    }
    {
        MemberCallbackRecord next = target_02204fa0[260];
        next.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(s + 0x37c8) = next;
    }
    if (!enabled)
        return;
    int numeric = *(int *)(s + 0x28e44) >= 0;
    for (int i = 0; i < 4; i++)
        SetControlVisibility(((Widget *)(s + 0x3acc))[i].body, !numeric);
    for (int i = 0; i < 3; i++)
        SetControlVisibility(((Widget *)(s + 0x408c))[i].body, numeric);
    SetControlVisibility(s + 0x37ec, !numeric);
    SetControlVisibility(((Widget *)(s + 0x37ec))[1].body, numeric);
    if (numeric) {
        unsigned digits[3];
        int place = 1;
        SplitNumberIntoDigits(digits, 3, *(int *)(s + 0x28e44));
        for (int i = 0; i < 3; i++) {
            u8 *w = ((Widget *)(s + 0x408c))[i].body;
            SetSpriteAnimationIndex(w + 200, digits[i] + 115);
            SetControlVisibility(w, *(int *)(s + 0x28e44) >= place || i == 0);
            place *= 10;
        }
    } else {
        int value = s[0x28e40], index = 0;
        for (int part = 0; part < 2; part++) {
            int place = 1;
            SplitNumberIntoDigits(pair, 2, value);
            for (int i = 0; i < 2; i++, index++) {
                u8 *w = ((Widget *)(s + 0x3acc))[index].body;
                SetSpriteAnimationIndex(w + 200, pair[i] + 95);
                SetControlVisibility(w, value >= place || i == 0);
                place *= 10;
            }
            value = s[0x28e41];
        }
    }
}
