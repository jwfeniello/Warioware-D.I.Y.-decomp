#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kGoBackInNotice gCenterSteps2[66]  /* 021e414c */
#define kGoForwardInNotice gCenterSteps[249]  /* 021e4224 */
extern "C" {
void HideWirelessMarks(CenterScene *), HideSelectionMarks(CenterScene *),
    ShowTopNotice(CenterScene *, int shown, int wireless),
    ShowConnectMenu(CenterScene *, int show, int enter, int moving),
    DrawNoticePage(CenterScene *, int title, int text);
}

/* Shows the first page of the "[Wireless Communication Notice]" over the
 * whole touch screen. onEntry 1: it opens by itself on the first visit and
 * has the globe button instead of "Back", and "OK" on the last page. */
extern "C" void ShowWirelessNotice(CenterScene *scene, unsigned char onEntry) {
  StartCenterFadeIn(scene, gNoCallback);
  /* "If you don't understand what's written, ask someone who does!" */
  ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x2f)), 0);
  SetFooterButton(scene, CENTER_BUTTON_LEAVE, onEntry, 1);
  SetFooterButton(scene, CENTER_BUTTON_BACK, !onEntry, 1);
  SetFooterButton(scene, CENTER_BUTTON_OK, 0, 1);
  SetFooterButton(scene, CENTER_BUTTON_STAMP_OK, onEntry, 1);
  SetFooterButton(scene, CENTER_BUTTON_NOTICE, 0, 1);
  scene->footerCallbacks[CENTER_BUTTON_BACK] = kGoBackInNotice;
  scene->footerCallbacks[CENTER_BUTTON_STAMP_OK] = kGoForwardInNotice;
  scene->noticeOnEntry = onEntry;
  scene->noticePage = 0;
  SetFooterButton(scene, CENTER_BUTTON_NEXT, 1, 1);
  SetFooterButton(scene, CENTER_BUTTON_PREVIOUS, 0, 1);
  SetFooterButton(scene, CENTER_BUTTON_STAMP_OK, 0, 1);
  HideWirelessMarks(scene);       /* the DS marks */
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_WII), 0);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_DS), 0);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_WFC), 0);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_CLIP), 0);
  HideSelectionMarks(scene);       /* the red frames */
  ShowTopNotice(scene, 1, 1);
  ShowConnectMenu(scene, 0, 1, 0);
  DrawNoticePage(scene, CENTER_MESSAGE(0xb2), CENTER_MESSAGE(0xb0));
}
