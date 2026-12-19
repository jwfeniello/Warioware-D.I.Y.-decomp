/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePartnerList ov005_021fd574_usa_Function
#define DrawBoardText target_02201974
#define gMessageBank target_021a2760
#define GetTransferChannelMode target_0201dc78
#define ClearLinkError target_021ff934
#define GetMessageString target_0200c3cc
#define SetSpriteAnimationIndex target_0200aa2c
#define gMpMgr target_021a2b34
#define OpenLink target_021ff3b8
#define WatchLink target_021fff34
#define GetLinkKey target_021ff568
#define StartMpChildSearch target_0201de8c
#define GetChannelPeerInfo target_0201dfa8
#define GetTransferStateByte target_0201dc54
#define MemClear target_020b68d0
#define QueueCanvasToVram target_01ff87cc
#define SetSignalShown target_02201bec
#define SelectControl target_02201b00
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep203UnselectPartners target_022055f8
typedef unsigned char u8;
typedef int s32;
struct Sprite {
  u8 pad[0x14];
  short x, y;
  u8 pad2[8];
  u8 low : 7, locked : 1;
  u8 rest[0xc8 - 0x21];
  u8 image[0x170 - 0xc8];
};
extern "C" {
extern MpMgr *gMpMgr;
extern SceneCallback gCenterSteps[];
extern u8 gMessageBank[];
extern SceneCallback gStep203UnselectPartners;
void OpenLink(CenterScene *);
int GetTransferChannelMode(MpMgr *);       /* MpMgr.error */
void WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost);
void ClearLinkError(CenterScene *);
int GetLinkKey(CenterScene *);
void StartMpChildSearch(MpMgr *, int key);
u8 *GetChannelPeerInfo(MpMgr *, int);      /* the beacon data of a host found, 0 none */
int GetTransferStateByte(MpMgr *);
void MemClear(void *, int);
u8 *GetMessageString(void *, int);
void SetSpriteAnimationIndex(void *, int);
void DrawBoardText(CenterScene *, void *, int x, int y, int flags, int color);
void QueueCanvasToVram(void *, int, int);
void SetSignalShown(CenterScene *, int, int);
void SelectControl(CenterScene *, u8 *, SceneCallback);
}
#define NAME_BYTES 0x13
#define MP_ERROR_FATAL 1
#define ANIM_ROW_EMPTY 0x6b
#define ANIM_ROW_HOST 0x6d
#define ROW_TEXT_FLAGS 0x12            /* DrawBoardText: centred both ways */

/* Step of the partner search: opens the link, searches for hosts as a child
 * and draws the three rows with the names the hosts send in their beacons
 * ("---------" for none) and the last row with "Be the Host". When the host
 * that was selected disappears, "Be the Host" is selected again. A fatal error
 * of the wireless hardware ends the search. */
extern "C" void UpdatePartnerList(CenterScene *scene) {
  int open, broken, usable, lost, found;
  unsigned i;
  unsigned k;
  Sprite *row;
  MpMgr *session;
  u8 *beacon;
  u8 *text;
  char name[NAME_BYTES];
  OpenLink(scene);
  open = scene->link->connected;
  session = gMpMgr;
  broken = 0;
  if (open != 0) {
    if (GetTransferChannelMode(session) == MP_ERROR_FATAL) {
      WatchLink(scene, 1, 0, gCenterSteps[192] /* CancelPartnerSearch */);
      broken = 1;
    } else {
      ClearLinkError(scene);
    }
  }
  lost = 0;
  ((const MenuCharCanvasMethods *)scene->text28BD8.charCanvas.methods)->clear(&scene->text28BD8.charCanvas, 0);
  if (open != 0 && broken == 0) {
    if (GetTransferChannelMode(session) != 0)
      ClearLinkError(scene);
    else if (session->childMode == 0)
      StartMpChildSearch(session, GetLinkKey(scene));
  }
  i = 0;
  usable = broken == 0;
  for (; i < 3; i++) {
    if (open != 0 && usable != 0)
      beacon = GetChannelPeerInfo(session, i);
    else
      beacon = 0;
    found = 0;
    MemClear(name, NAME_BYTES);
    text = GetMessageString(gMessageBank, CENTER_MESSAGE(0x9e));
    if (text != 0) {
      for (k = 0; k < NAME_BYTES - 1; k++)
        name[k] = text[k];
      name[NAME_BYTES - 1] = 0;
    }
    row = &((Sprite *)scene->friendChoices)[i];
    if (beacon != 0 && open != 0 && broken == 0 && GetTransferStateByte(session) == 0) {
      for (k = 0; k < NAME_BYTES; k++)
        name[k] = beacon[k];
      name[NAME_BYTES - 1] = 0;
      found = 1;
      SetSpriteAnimationIndex(row->image, ANIM_ROW_HOST);
    } else {
      SetSpriteAnimationIndex(row->image, ANIM_ROW_EMPTY);
      if (scene->isHost == 0 && i == scene->partnerRow)
        lost = 1;
    }
    DrawBoardText(scene, name, row->x, row->y, ROW_TEXT_FLAGS, 1);
    row->locked = found == 0;
  }
  row = &((Sprite *)scene->friendChoices)[3];
  DrawBoardText(scene, GetMessageString(gMessageBank, scene->hostLabel), row->x, row->y, ROW_TEXT_FLAGS, 1);
  QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
  if (lost != 0) {
    scene->isHost = 1;
    SetSignalShown(scene, 1, 0);
    SelectControl(scene, (u8 *)&((Sprite *)scene->friendChoices)[3], gStep203UnselectPartners);
  }
}
