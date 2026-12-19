/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangePageFromStore ov005_021ef9ec_usa_BeginTransferSelectionTransition
#define gNoCallback target_020bfc00
#define HideFooterButtons target_0220193c
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
#define HideStoreSprites target_021f46a4
#define UpdateNote target_02202f1c
#define LoadStoreGraphics target_021ef884
/* NAMES END */
#include "wwdiy/center.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
void HideFooterButtons(CenterScene *), SetPage(CenterScene *, Callback page, int first),
    StartCenterFadeIn(CenterScene *, Callback done);
void HideStoreSprites(CenterScene *), UpdateNote(CenterScene *, int),
    LoadStoreGraphics(CenterScene *, int show, int first);
}

/* Behind the dark screen: changes from a page of the NinSoft Store to the
 * player's shelf (the page `next`), with the Center's palettes, and fades
 * in. */
extern "C" void
ChangePageFromStore(CenterScene *scene, Callback next) {
    HideFooterButtons(scene);
    SetPage(scene, next, 1);
    StartCenterFadeIn(scene, gNoCallback);
    HideStoreSprites(scene);
    UpdateNote(scene, 0);
    LoadStoreGraphics(scene, 0, 1);
}
