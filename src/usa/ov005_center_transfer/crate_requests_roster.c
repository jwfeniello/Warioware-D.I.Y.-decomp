#include "wwdiy/center_calls.h"

/* Where the Big Names' picture texts go in OBJ VRAM, and the bytes of one
 * (20 tiles). */
#define BIG_NAME_VRAM 0xE500
#define BIG_NAME_TILE_BYTES 0x280

extern CenterWork *gCenterWork;
extern MpMgr *gMpMgr;
void CopyToVram(int target, void *pixels, int offset, int size);
void ResetMpHandle(void *handle);
void ReleaseChannelSlotByPointer(MpSRMgr *channel, void *handle);
void CloseChannelSlotsForOwner(MpSRMgr *channel, void *handle);
MpSRMgr *GetMpSRMgr(MpMgr *manager);
void StopListeningForCommand(CenterLink *link);
void *GetBigNameTiles(CenterScene *scene, int index);
int GetStoreThemeNumber(CenterScene *scene, int index);
int GetStoreCellGame(CenterScene *scene, int cell);
CreationHeader *GetStoreGameHeader(CenterScene *scene, int game);
void ShowFriendButtons(CenterScene *scene);
void UpdateShelfButtons(CenterScene *scene, int slide, int enabled);
int SelectFriendPage(CenterScene *scene, MenuSprite *tab, int sound);
int IsTouchScreenDark(CenterScene *scene);

/* The crate's network requests are done: ends the step of the request. */
void FinishCrateDeleteRequests(CenterScene *scene)
{
    scene->requestStep = gNoCallback;
}

/* The same after shipping to a crate. */
void FinishCrateShipRequests(CenterScene *scene)
{
    scene->requestStep = gNoCallback;
}

/* The number of the newest theme in the store, 0 without one. */
int GetNewestThemeNumber(CenterScene *scene)
{
    int count = gCenterWork->store.themeCount;

    if (count > 0)
        return GetStoreThemeNumber(scene, count - 1);
    return 0;
}

/* The text of the open design challenge, 0 when none is open. */
char *GetChallengeText(void)
{
    if (gCenterWork->store.contestCount != 0)
        return gCenterWork->store.contestText;
    return 0;
}

/* Copies the pictures with the makers' names of the Big Name Games to the
 * touch screen's sprite characters. */
void UploadBigNameTiles(CenterScene *scene)
{
    void *pictures;

    if (gCenterWork->store.bigNameCount != 0) {
        pictures = GetBigNameTiles(scene, 0);
        CopyToVram(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, pictures, BIG_NAME_VRAM,
                   gCenterWork->store.bigNameCount * BIG_NAME_TILE_BYTES);
    }
}

/* The title of the game selected on the store's shelf, 0 without one. */
unsigned char *GetSelectedStoreGameTitle(CenterScene *scene)
{
    int cell = gCenterWork->store.cell;
    CreationHeader *header;

    if (cell < 0)
        return 0;
    header = GetStoreGameHeader(scene, GetStoreCellGame(scene, cell));
    header->title[SAVE_GAME_NAME_BYTES - 1] = 0;
    return header->title;
}

/* The Big Name Bio's requests are done. */
void FinishBioRequests(CenterScene *scene)
{
    scene->requestStep = gNoCallback;
}

/* A page tab of the friend roster was pressed. */
void PressRosterTab(CenterScene *scene, MenuSprite *tab)
{
    if (SelectFriendPage(scene, tab, 1))
        ShowFriendButtons(scene);
}

/* Clamps *value to [min, max]. */
void ClampShort(short *value, int min, int max)
{
    if (*value < min)
        *value = min;
    if (*value > max)
        *value = max;
}

/* Shows or hides the board with what can lie on it: the paper and the
 * Storage Crate. */
void ShowBoardLists(CenterScene *scene, int shown)
{
    SetControlVisibility(&scene->boardList, shown);
    SetControlVisibility(&scene->paperList, shown);
    SetControlVisibility(&scene->crateList, shown);
}

/* An empty step. */
void DoNothing_021fc8e8(void)
{
}

/* Puts a figure into the prompt window: in the middle, half the window's
 * height below the line at y 74. */
void PlaceWindowFigure(CenterScene *scene, MenuSprite *figure)
{
    figure->x = 128;
    figure->y = scene->base.promptHeight * 8 / 2 + 74;
}

/* Keeps the shelf and the cell chosen, for the way back after a prompt. */
void RememberShelfSelection(CenterScene *scene)
{
    scene->shelfKind = scene->previewKind;
    scene->shelfSlot = scene->shelf.selected;
}

/* The shelf has loaded its items: lets the case be shown and turns the
 * buttons on. */
void OnShelfLoaded(CenterScene *scene)
{
    scene->saveIdle = 1;
    UpdateShelfButtons(scene, IsTouchScreenDark(scene), 1);
    scene->footerList.flags &= ~SCENE_CONTROL_LOCKED;
}

/* An empty step. */
void DoNothing_021fd1dc(void)
{
}

/* Takes all four handles of the link off the channel. */
void ResetLinkHandles(CenterLink *link)
{
    MpSRMgr *channel = GetMpSRMgr(gMpMgr);

    WithdrawSentCommand(link);
    StopListeningForCommand(link);
    ReleaseChannelSlotByPointer(channel, &link->dataOut);
    ResetMpHandle(&link->dataOut);
    CloseChannelSlotsForOwner(channel, &link->dataIn);
    ResetMpHandle(&link->dataIn);
}
