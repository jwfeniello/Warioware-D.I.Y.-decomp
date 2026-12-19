/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenPartnerSearch ov005_021fd338_usa_nested
#define ResetLinkHandles target_021fd420
#define SetSelectionMarkShape target_022025a8
#define SetControlVisibility target_0200ea20
#define DrawBoardHeading target_021fb9c4
#define StartPartnerSearch target_021fd478
#define UnselectPartners target_021fdb18
#define SelectControl target_02201b00_a2906135866
#define SetSignalShown target_02201bec
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep203UnselectPartners target_022055f8
extern int ResetLinkHandles(CenterLink *);
extern int SetSelectionMarkShape(CenterScene *, int shape);
extern SceneCallback gStep203UnselectPartners[];
extern void SetControlVisibility(void *, int);
extern void DrawBoardHeading(void *);
extern void StartPartnerSearch(void *);
extern void UnselectPartners(void *);
extern void SelectControl(void *, void *, SceneCallback);
extern void SetSignalShown(void *, int, signed char);

/* Opens the list in which two players find each other: the three nearest hosts
 * and "Be the Host". The texts are message ids: hint, label of the last row,
 * question when a partner answers, refused by the partner, refused by this
 * player, and the window of the exchange. `childAsks`: the player who joins is
 * asked the question, too. The callbacks: both accepted, the exchange's window
 * has closed, and nothing came of it. */
void OpenPartnerSearch(CenterScene *scene, int searchHintText, int hostLabelText, int ask, int refused, int refusing, int start, unsigned char childIsAsked, int partner, int partnerAdjust, int exchanged, int exchangedAdjust, int cancel, int cancelAdjust) {
    scene->searchHint = searchHintText;
    scene->hostLabel = hostLabelText;
    scene->askText = ask;
    scene->refusedText = refused;
    scene->refusingText = refusing;
    scene->startText = start;
    scene->childAsks = childIsAsked;
    scene->onPartner.function = partner;
    scene->onPartner.adjust = partnerAdjust;
    scene->onExchanged.function = exchanged;
    scene->onExchanged.adjust = exchangedAdjust;
    scene->onSearchCancel.function = cancel;
    scene->onSearchCancel.adjust = cancelAdjust;
    scene->heading = 1;                 /* row 2 of the headings picture */
    DrawBoardHeading(scene);
    SetSelectionMarkShape(scene, 1);
    UnselectPartners(scene);
    SetControlVisibility(&scene->friendChoiceList, 1);
    scene->isHost = 1;
    SetSignalShown(scene, 1, 0);
    SceneCallback unselect = gStep203UnselectPartners[0];
    /* &scene->friendChoices[3], "Be the Host" */
    SelectControl(scene, (void *)((unsigned)scene->friendChoices + 3 * sizeof(MenuSprite)), unselect);
    ResetLinkHandles(scene->link);
    StartPartnerSearch(scene);
}
