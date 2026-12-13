/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowShippedMessage ov016_021e242c_usa_ShowSceneRecordMessage
#define gMessageBank target_021a2760
#define InitTextStringBuffer target_0200c034
#define ExpandTextMarkers target_0200c084
#define ShowPromptPlain target_020386ec
#define GetMessageString target_0200c3cc
#define gEditLock target_021a2c24
#define gNoCallback target_020bfc00
#define FreeTextStringBuffer target_0200c05c
#define SetMessageArg target_0200c250
#define SizePromptToText target_020388fc
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define sprintf target_020ab084
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
/* data_021cb86c = gSaveManagerHigh + 0xB48: SaveManager.selection[kind];
 * for a job, its number - 1. data_ov016_021e61a4 is "%02d". */
extern "C" {
extern int gEditLock, gShipKind, target_021cb86c[];
extern u8 gMessageBank[], target_021e61a4[];
extern SceneCallback gShipCallbacks[], gNoCallback;
void InitTextStringBuffer(u8 *), FreeTextStringBuffer(u8 *),
    ExpandTextMarkers(u8 *, const u8 *), SetMessageArg(u8 *, int, u8 *),
    SizePromptToText(ShipScreen *, BgLayer *, u8 *, int, int, int, int, int),
    ShowPromptPlain(ShipScreen *, int, SceneCallback),
    SetControlVisibility(ShipWidget *, int), RestartControlAnimation(ShipWidget *, int);
const u8 *GetMessageString(u8 *, int);
int sprintf(u8 *, const u8 *, ...);
}
/* The text string buffer (InitTextStringBuffer); +4 points to the text. */
#define TEXT_BUFFER_BYTES 76
#define TEXT_BUFFER_TEXT 4

/* SHIP_CB_SHOW_MESSAGE, the fade's `done`: opens the prompt window without
 * buttons (ShowPromptPlain) on "The ... has been shipped,
 * so its ... data has been deleted ..." (by kind; for a job "... from Job
 * No. nn", argument 6), and keeps it up for 300 frames of the timer, whose
 * step (SHIP_CB_MESSAGE_STEP) and `done` (SHIP_CB_MESSAGE_DONE) close it. */
extern "C" void ShowShippedMessage(ShipScreen *ship) {
  u8 text[TEXT_BUFFER_BYTES];
  InitTextStringBuffer(text);
  switch (gEditLock) {
  case SHIP_EDIT_OWN:
  case SHIP_EDIT_LESSON:
    ExpandTextMarkers(
        text, GetMessageString(gMessageBank, SHIP_MSG_SHIPPED + gShipKind));
    break;
  case SHIP_EDIT_JOB: {
    u8 number[8];
    sprintf(number, target_021e61a4, target_021cb86c[gShipKind] + 1);
    SetMessageArg(text, 6, number);
    ExpandTextMarkers(text, GetMessageString(gMessageBank, SHIP_MSG_SHIPPED_JOB));
    break;
  }
  }
  SizePromptToText(ship, &ship->windowTilemap, *(u8 **)(text + TEXT_BUFFER_TEXT), 0x300, 1,
                   MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 0);
  ShowPromptPlain(ship, 0, gNoCallback);
  SetControlVisibility(&ship->timer, 1);
  ship->timer.timer = 0;
  RestartControlAnimation(&ship->timer, 300);
  SHIP_SET_CALLBACK(ship->timer.step, SHIP_CB_MESSAGE_STEP);
  SHIP_SET_CALLBACK(ship->timer.done, SHIP_CB_MESSAGE_DONE);
  FreeTextStringBuffer(text);
}
