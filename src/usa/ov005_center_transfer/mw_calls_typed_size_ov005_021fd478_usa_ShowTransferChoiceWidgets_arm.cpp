/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPartnerSearch ov005_021fd478_usa_ShowTransferChoiceWidgets
#define SetSignalShown target_02201bec
#define gMessageBank target_021a2760
#define StopWatchingLink target_021fff00
#define StartLinkStep target_021fc26c
#define ShowHint target_021fc71c
#define SelectControl target_02201b00
#define SetSpriteAnimationIndex target_0200aa2c
#define GetMessageString target_0200c3cc
#define StartPartnerSearch_data_02205588 target_02205588
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep189UpdatePartnerList StartPartnerSearch_data_02205588
#define gStep203UnselectPartners target_022055f8
class Listener;
typedef void (Listener::*Callback)();
struct Widget {
  unsigned char prefix[32];
  unsigned char low : 7, locked : 1;
  unsigned char more[167], image[168];
};
extern "C" {
extern Callback gStep189UpdatePartnerList, gStep203UnselectPartners;
extern unsigned char gMessageBank[];
void StopWatchingLink(CenterScene *), SetSignalShown(CenterScene *, int, int),
    StartLinkStep(CenterScene *, Callback), ShowHint(CenterScene *, const char *, int),
    SelectControl(CenterScene *, Widget *, Callback), SetSpriteAnimationIndex(unsigned char *, int);
const char *GetMessageString(unsigned char *, int);
}
#define PARTNER_ROWS 3
#define ANIM_ROW_EMPTY 107

/* Starts looking for partners (again): the step that lists the hosts nearby,
 * the hint, and "Be the Host" selected with the three rows still empty. */
extern "C" void StartPartnerSearch(CenterScene *scene) {
  StopWatchingLink(scene);
  SetSignalShown(scene, 1, 0);
  StartLinkStep(scene, gStep189UpdatePartnerList);
  ShowHint(scene, GetMessageString(gMessageBank, scene->searchHint),
                  0);
  if (!scene->isHost) {
    scene->isHost = 1;
    SetSignalShown(scene, 1, 0);
    SelectControl(scene, ((Widget *)scene->friendChoices) + PARTNER_ROWS, gStep203UnselectPartners);
  }
  Widget *rows = (Widget *)scene->friendChoices;
  for (int i = 0; i < 4; i++) {
    rows[i].locked = i != PARTNER_ROWS;
    if (i != PARTNER_ROWS)
      SetSpriteAnimationIndex(rows[i].image, ANIM_ROW_EMPTY);
  }
}
