/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCrateFriend ov005_021eccdc_usa_SelectTransferSlotButton
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define HighlightControl target_02201a5c
#define SelectControl target_02201b00
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback;
extern int gCenterFriendRow, gCenterFriendPage;
extern CenterWork *gCenterWork;
extern u8 gMessageBank[];
int GetMessageString(void *, int);
void SetMessageArg(void *, int, void *), ExpandTextMarkers(void *, int),
    HighlightControl(CenterScene *, void *, int pressed, int),
    SelectControl(CenterScene *, void *, SceneCallback),
    ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptSingleA(CenterScene *, SceneCallback, SceneCallback);
}

/* A friend on the page was pressed: selects the row, or explains why that
 * friend's crates cannot be seen: "You can't yet view this Crate. Have {0}
 * connect via Nintendo WFC." (0x070042), or "... Make sure you are still
 * registered to {0}'s friend roster." (0x070044). */
extern "C" void PressCrateFriend(CenterScene *scene, MenuSprite *row) {
    int index = -1;
    for (int i = 0; i < CENTER_FRIEND_PAGE; i++) {
        if (row == &scene->friendRows[i]) {
            index = i;
            break;
        }
    }
    if (index < 0 || index == gCenterFriendRow)
        return;
    int who = index + gCenterFriendPage * CENTER_FRIEND_PAGE;
    if (!gCenterWork->friendMutual[who]) {
        SetMessageArg(&scene->textBuffer, 0, gCenterWork->friendNames[who]);
        ExpandTextMarkers(&scene->textBuffer,
                          GetMessageString(gMessageBank, gCenterWork->friendValid[who]
                                                             ? CENTER_MESSAGE(0x44)
                                                             : CENTER_MESSAGE(0x42)));
        ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610,
                               &scene->baseWindow1);
        ShowPromptSingleA(scene, gNoCallback, gNoCallback);
    } else {
        if (gCenterFriendRow >= 0)
            HighlightControl(scene, &scene->friendRows[gCenterFriendRow], 0, 1);
        gCenterFriendRow = index;
        SelectControl(scene, row, gNoCallback);
    }
}
