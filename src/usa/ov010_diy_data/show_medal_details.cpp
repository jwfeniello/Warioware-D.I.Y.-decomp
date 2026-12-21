typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "generated/prompt_char_canvas.h"
#include "wwdiy/diy_data.h"
extern "C" {
extern u8 gMessageBank[], gFont[], gMedalGameNames[];
extern const signed char gMedalRewardIcons[];
int IsMedalLocked(DiyData *, int), IsMedalRewarded(DiyData *, int),
    GetSpriteTileNumber(u8 *);
u8 *GetMessageString(u8 *, int);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int),
    NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, u8 *, Direction),
    NNSi_G2dTextCanvasDrawString(TextCanvas *, int, int, int, u8 *, u8 **, Direction),
    InitTextStringBuffer(u8 *), SetMessageArg(u8 *, int, u8 *),
    ExpandTextMarkers(u8 *, u8 *), FreeTextStringBuffer(u8 *),
    SetControlVisibility(MenuSprite *, int), SetSpriteAnimationIndex(u8 *, short);
Direction NNSi_G2dGetTextDirection(void *);
}

/* The colours of the details' text: a locked medal's in the second. */
#define DIY_DATA_TEXT_COLOR 1
#define DIY_DATA_LOCKED_TEXT_COLOR 2
/* NNSi_G2dTextCanvasDrawText flags of the title (origin and alignment). */
#define DIY_DATA_TITLE_TEXT_FLAGS 0x209

/* Draws the selected medal's details (DIY_DATA_HANDLER_SHOW_DETAILS, when
 * the details panel's motion ends, and the setup): its title, its
 * description in two lines (the text up to the first line break goes into
 * the first line image, the rest into the second; medals 30-35 get their
 * game's name), and its number, 1-based, in three digits; for a locked
 * medal the "????????????" title and the "???" description, in the locked
 * colour. A MEDAL_REWARDED medal with a reward icon shows it. The string
 * buffer is 76 bytes on the stack; its text pointer is at +4. */
extern "C" void ShowMedalDetails(DiyData *data) {
  int locked = 0;
  if (IsMedalLocked(data, data->selectedMedal))
    locked = 1;
  u8 *title =
      GetMessageString(gMessageBank, data->selectedMedal + DIY_DATA_MESSAGE_TITLE);
  if (locked)
    title = GetMessageString(gMessageBank, DIY_DATA_MESSAGE_LOCKED_TITLE);
  if (title) {
    CharCanvas ch;
    TextCanvas tx;
    NNS_G2dCharCanvasInitForOBJ1D(&ch, (u8 *)(SCENE_SUB_OBJ_VRAM + (GetSpriteTileNumber(data->detailTitle.image) << 7)),
                    DIY_DATA_TEXT_WIDTH, 2, MENU_CHAR_COLORMODE_16);
    ch.methods->clear(&ch, 0);
    NNS_G2dTextCanvasInit(&tx, &ch, gFont, 0, 1);
    if (locked)
      NNSi_G2dTextCanvasDrawText(&tx, 0, 4, DIY_DATA_LOCKED_TEXT_COLOR, DIY_DATA_TITLE_TEXT_FLAGS, title, NNSi_G2dGetTextDirection(tx.font));
    else
      NNSi_G2dTextCanvasDrawText(&tx, 0, 4, DIY_DATA_TEXT_COLOR, DIY_DATA_TITLE_TEXT_FLAGS, title, NNSi_G2dGetTextDirection(tx.font));
    SetControlVisibility(&data->detailTitle, 1);
  } else
    SetControlVisibility(&data->detailTitle, 0);
  u8 msg[76];
  InitTextStringBuffer(msg);
  if (locked)
    ExpandTextMarkers(msg, GetMessageString(gMessageBank,
                                         data->selectedMedal + DIY_DATA_MESSAGE_LOCKED_DESCRIPTION));
  else {
    int index = data->selectedMedal;
    if (index >= DIY_DATA_FIRST_GAME_MEDAL && index <= DIY_DATA_LAST_GAME_MEDAL)
      SetMessageArg(msg, DIY_DATA_GAME_NAME_ARG,
                    gMedalGameNames + (index - DIY_DATA_FIRST_GAME_MEDAL) * DIY_DATA_GAME_NAME_BYTES);
    ExpandTextMarkers(msg, GetMessageString(gMessageBank,
                                         data->selectedMedal + DIY_DATA_MESSAGE_DESCRIPTION));
  }
  u8 *next = 0;
  if ((*(u8 **)(msg + 4))) {
    CharCanvas ch;
    TextCanvas tx;
    NNS_G2dCharCanvasInitForOBJ1D(&ch, (u8 *)(SCENE_SUB_OBJ_VRAM + (GetSpriteTileNumber(data->detailLines[0].image) << 7)),
                    DIY_DATA_TEXT_WIDTH, 2, MENU_CHAR_COLORMODE_16);
    ch.methods->clear(&ch, 0);
    NNS_G2dTextCanvasInit(&tx, &ch, gFont, 0, 1);
    if (locked) {
      u8 *line = (*(u8 **)(msg + 4));
      NNSi_G2dTextCanvasDrawString(&tx, 0, 4, DIY_DATA_LOCKED_TEXT_COLOR, (u8 *)line, &next,
                      NNSi_G2dGetTextDirection(tx.font));
    } else {
      u8 *line = (*(u8 **)(msg + 4));
      NNSi_G2dTextCanvasDrawString(&tx, 0, 4, DIY_DATA_TEXT_COLOR, (u8 *)line, &next,
                      NNSi_G2dGetTextDirection(tx.font));
    }
    SetControlVisibility(&data->detailLines[0], 1);
  } else
    SetControlVisibility(&data->detailLines[0], 0);
  if (next) {
    CharCanvas ch;
    TextCanvas tx;
    NNS_G2dCharCanvasInitForOBJ1D(&ch, (u8 *)(SCENE_SUB_OBJ_VRAM + (GetSpriteTileNumber(data->detailLines[1].image) << 7)),
                    DIY_DATA_TEXT_WIDTH, 2, MENU_CHAR_COLORMODE_16);
    ch.methods->clear(&ch, 0);
    NNS_G2dTextCanvasInit(&tx, &ch, gFont, 0, 1);
    if (locked) {
      u8 *line = next;
      NNSi_G2dTextCanvasDrawString(&tx, 0, 4, DIY_DATA_LOCKED_TEXT_COLOR, (u8 *)line, 0, NNSi_G2dGetTextDirection(tx.font));
    } else {
      u8 *line = next;
      NNSi_G2dTextCanvasDrawString(&tx, 0, 4, DIY_DATA_TEXT_COLOR, (u8 *)line, 0, NNSi_G2dGetTextDirection(tx.font));
    }
    SetControlVisibility(&data->detailLines[1], 1);
  } else
    SetControlVisibility(&data->detailLines[1], 0);
  FreeTextStringBuffer(msg);
  SetSpriteAnimationIndex(data->detailNumber[0].image, ((data->selectedMedal + 1) / 100) % 10 + DIY_DATA_ANIM_NUMBER_DIGIT);
  SetSpriteAnimationIndex(data->detailNumber[1].image, ((data->selectedMedal + 1) / 10) % 10 + DIY_DATA_ANIM_NUMBER_DIGIT);
  SetSpriteAnimationIndex(data->detailNumber[2].image, ((data->selectedMedal + 1) / 1) % 10 + DIY_DATA_ANIM_NUMBER_DIGIT);
  SetControlVisibility(&data->detailNumber[0], 1);
  SetControlVisibility(&data->detailNumber[1], 1);
  SetControlVisibility(&data->detailNumber[2], 1);
  int index = data->selectedMedal;
  int icon = gMedalRewardIcons[index];
  int show = 0;
  if (IsMedalRewarded(data, index))
    show = 1;
  if (show && icon >= 0) {
    SetSpriteAnimationIndex(data->rewardIcon.image, icon + DIY_DATA_ANIM_REWARD);
    SetControlVisibility(&data->rewardIcon, 1);
  }
}
