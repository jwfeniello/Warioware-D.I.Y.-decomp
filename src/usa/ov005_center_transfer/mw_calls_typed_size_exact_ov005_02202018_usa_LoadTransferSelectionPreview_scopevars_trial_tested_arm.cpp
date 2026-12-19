/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTransferSelectionPreview ov005_02202018_usa_LoadTransferSelectionPreview_v0
#define gSaveWorkBuffer target_021a5d24
#define GetTransferRecordData target_021f5bb4
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define DrawCreationCase target_02041238
#define SlideCaseIn target_02042694
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2bb8;
extern u8 gSaveWorkBuffer[];
extern MemberCallbackRecord gNoCallback;
u8 *GetTransferRecordData(u8 *, int);
void SetControlVisibility(u8 *, int), DrawCreationCase(u8 *, int, u8 *, int, int),
    SlideCaseIn(u8 *);
}

extern "C" void LoadTransferSelectionPreview(u8 *s) {
    u8 *alternate;
    int kind;
    int flag;
    int mode;
    u8 *third;
    int empty;
    u8 *selected;
    int index;
    u8 *first, *second;
    first = 0;
    second = 0;
    third = 0;
    selected = 0;
    alternate = 0;
    empty = 0;
    mode = -1;
    kind = *(int *)(s + 0x28e30);
    flag = s[0x28e38];
    SetControlVisibility(s + 0x22bdc, 1);
    *(MemberCallbackRecord *)(s + 0x22e90) = gNoCallback;
    int type = *(int *)(s + 0x28e3c);
    if (type == 3) {
        first = GetTransferRecordData(s, *(int *)(s + 0x28e34));
    } else if (type == 4) {
        first = GetTransferRecordData(s, *(int *)(s + 0x28e34));
        alternate = gSaveWorkBuffer;
    } else if (type == 1 || type == 2) {
        index = *(int *)(s + 0x28e34);
        first = target_021a2bb8 + index * 256;
        second = (target_021a2bb8 + 512) + index * 256;
        third = (target_021a2bb8 + 1024) + index * 256;
        if (!kind && s[0x28e38])
            alternate = gSaveWorkBuffer;
    } else if (*(int *)(s + 0x28e34) < 0) {
        third = second = first = gSaveWorkBuffer;
        empty = 1;
    } else {
        index = *(int *)(s + 0x28e34);
        first = target_021a2bb8 + index * 256;
        second = (target_021a2bb8 + 512) + index * 256;
        third = (target_021a2bb8 + 1024) + index * 256;
    }
    if (!*(int *)(s + 0x28e3c))
        mode = flag && empty ? 0 : 2;
    switch (kind) {
    case 0:
        selected = first;
        break;
    case 1:
        selected = second;
        break;
    case 2:
        selected = third;
        break;
    }
    DrawCreationCase(s + 0x22bdc, kind, selected, mode, flag);
    *(u8 **)(s + 0x2554) = kind ? 0 : selected;
    if (alternate)
        *(u8 **)(s + 0x2554) = alternate;
    SlideCaseIn(s + 0x22bdc);
}
