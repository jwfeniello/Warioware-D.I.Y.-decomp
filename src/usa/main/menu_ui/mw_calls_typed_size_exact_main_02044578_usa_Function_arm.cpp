/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTutorialBalloon main_02044578_usa_Function
#define DrawBalloonAtWidth target_02045a5c
#define PlaySoundEffect target_02005ba4
#define IsBalloonMoving target_02044aac
#define ParseMessage target_0200ba7c
#define RunBalloonTag target_02044e04
#define UploadSpriteFrame target_02045a08
#define TickDisplayContainer target_0200fef8
#define WasTouchPressed target_020059d8
#define SetControlVisibility target_0200ea20
#define GetBalloonLeft target_02045cd4
#define ScrollBalloonTextRows target_020431e0
#define ReadMessageGlyph target_02042ebc
#define EndBalloonTextLine target_02044d8c
#define DrawOrientedTaggedText target_0200bf04
#define MeasureTextLine target_0200b678
#define ShowBalloonMessage target_02044bc4
#define gTouchInput target_020c97d8
#define gKeyInput target_020c975c
#define UpdateTutorialBalloon_data_020b80f0 target_020b80f0
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define BITS BALLOON_BITS(balloon)

extern "C" void TickDisplayContainer(TutorialBalloon *);
extern "C" void DrawBalloonAtWidth(TutorialBalloon *, int, int);
extern "C" int WasTouchPressed(void *);
extern "C" void PlaySoundEffect(void *, int);
extern "C" void SetControlVisibility(void *, int);
extern "C" int IsBalloonMoving(TutorialBalloon *);
extern "C" int GetBalloonLeft(TutorialBalloon *);
/* Scrolls the text canvas, probably (one step a frame). */
extern "C" void ScrollBalloonTextRows(SceneCharCanvas *, int, int);
extern "C" void ParseMessage(void);
extern "C" int ReadMessageGlyph(s8 *, s8 *, u8 *, MenuMessageCommand *, void (*)(void));
extern "C" void RunBalloonTag(TutorialBalloon *, MenuMessageCommand *);
extern "C" void EndBalloonTextLine(TutorialBalloon *);
extern "C" void DrawOrientedTaggedText(SceneTextCanvas *, int, int, int, s8 *, void (*)(void), int);
extern "C" int MeasureTextLine(void *, int, s8 *, int);
extern "C" void ShowBalloonMessage(TutorialBalloon *, int);
extern "C" void UploadSpriteFrame(TutorialBalloon *, int, int);
extern "C" u8 gTouchInput[];
extern "C" u8 gKeyInput[];
/* The talking blip of each speaker. */
extern "C" s16 UpdateTutorialBalloon_data_020b80f0[];

/* The tutorial balloon's update. The balloon grows BALLOON_OPEN_STEP tiles
 * a frame to fullWidth while open, or closes at once. A touch or A sets
 * `skip`, or ends a pause (BALLOON_TAG_WAIT_PRESS) with
 * MESSAGE_SOUND_CONTINUE and hides nextIcon. After `delay` and `wait` it
 * reads characters and runs tags (RunBalloonTag) until it can draw
 * one character in the speaker's colour; while `skip` it goes on to the
 * end of the line or the next pause in the same frame. Text below pen y
 * BALLOON_TEXT_BOTTOM is not drawn. A pending entry (nextEntry) is
 * selected next. While a character waits, the speaker's mouth (bit 0 of
 * its frame) toggles every other frame with its blip; otherwise it is
 * closed. */
extern "C" void UpdateTutorialBalloon(TutorialBalloon *balloon) {
  s8 buf[MESSAGE_GLYPH_SIZE];
  TickDisplayContainer(balloon);
  if (BITS->stopped)
    return;
  if (BITS->open) {
    if (balloon->width < (int)balloon->fullWidth) {
      balloon->width = balloon->width + BALLOON_OPEN_STEP;
      if (balloon->width > (s8)balloon->fullWidth)
        balloon->width = (s8)balloon->fullWidth;
      DrawBalloonAtWidth(balloon, balloon->speaker, (u8)balloon->width);
      return;
    }
  } else {
    if (balloon->width > 0) {
      if (balloon->width < 0)
        balloon->width = 0;
      DrawBalloonAtWidth(balloon, balloon->speaker, (u8)(balloon->width = 0));
      return;
    }
  }
  if (WasTouchPressed(gTouchInput) != 0 || (I32(gKeyInput, 4) & 1)) {
    if (!BITS->paused) {
      BITS->skip = 1;
    } else {
      PlaySoundEffect(balloon->list.sound, MESSAGE_SOUND_CONTINUE);
      BITS->paused = 0;
      SetControlVisibility(&balloon->nextIcon, 0);
    }
  }
  if (BITS->paused) {
    BITS->skip = 0;
    return;
  }
  if (balloon->delay >= 0) {
    balloon->delay--;
    return;
  }
  if (balloon->wait >= 0) {
    if (BITS->skip) {
      balloon->wait = 0;
    } else {
      balloon->wait--;
      return;
    }
  }
  if (IsBalloonMoving(balloon) != 0)
    return;
  if (BITS->scrolling && balloon->scrollFrames < BALLOON_SCROLL_FRAMES) {
    BITS->skip = 0;
    balloon->scrollFrames++;
    int offset = GetBalloonLeft(balloon);
    ScrollBalloonTextRows(&balloon->charCanvas, offset, balloon->fullWidth * 8 - 0x10);
    return;
  }
  if (BITS->done)
    return;
  if (balloon->text.text == 0)
    return;
outer : {
  s8 *p = (s8 *)(balloon->text.text + balloon->position);
  if (p == 0 || *p == 0) {
    BITS->done = 1;
    goto tail;
  }
  /* Read on while the tags take no time and over a newline at the start
   * of a line. */
  while (!BITS->done) {
    balloon->command.kind = MESSAGE_NO_COMMAND;
    balloon->command.more = 0;
    balloon->position += ReadMessageGlyph(p, buf, &balloon->color, &balloon->command, ParseMessage);
    if (balloon->command.kind != MESSAGE_NO_COMMAND)
      RunBalloonTag(balloon, &balloon->command);
    if (balloon->command.more == 0) {
      if (!(buf[0] == MESSAGE_NEWLINE && balloon->penX == balloon->penStartX))
        break;
    }
    p = (s8 *)(balloon->text.text + balloon->position);
    if (p == 0 || *p == 0)
      BITS->done = 1;
  }
  if (balloon->command.kind == MESSAGE_NO_COMMAND) {
    s8 c = buf[0];
    if (c == 0) {
      BITS->done = 1;
      goto tail;
    }
    if (c == MESSAGE_NEWLINE) {
      EndBalloonTextLine(balloon);
      goto check;
    }
    int y = balloon->penY;
    if (y >= BALLOON_TEXT_BOTTOM)
      goto tail;
    DrawOrientedTaggedText(&balloon->textCanvas, balloon->penX + 8, y + 4, balloon->color, buf, ParseMessage, 0);
    int w = MeasureTextLine(gFont, 2, buf, 0);
    balloon->penX = balloon->penX + w;
    if (!BITS->skip)
      balloon->wait = balloon->speed;
    else
      balloon->wait = 0;
  }
tail:
  /* Skipping: go on at once while nothing else waits. */
  if (balloon->nextEntry < 0 && !BITS->scrolling && !BITS->paused && balloon->delay < 0 &&
      balloon->wait < 0 && IsBalloonMoving(balloon) == 0) {
  check:
    if (BITS->skip && !BITS->done)
      goto outer;
  }
}
  if (balloon->nextEntry >= 0) {
    ShowBalloonMessage(balloon, balloon->nextEntry);
    return;
  }
  if (balloon->wait >= 0) {
    if (balloon->talkTimer > 1)
      balloon->talkTimer = 0;
    if (balloon->talkTimer == 0) {
      u8 *frame = &balloon->speakerFrames[balloon->speaker];
      switch (*frame) {
      case 0:
      case 1:
      case 2:
      case 3:
        *frame ^= 1;
        break;
      }
      UploadSpriteFrame(balloon, balloon->speaker, balloon->speakerFrames[balloon->speaker]);
      PlaySoundEffect(balloon->list.sound, UpdateTutorialBalloon_data_020b80f0[balloon->speaker]);
    }
    balloon->talkTimer++;
  } else {
    balloon->talkTimer = 0;
    balloon->speakerFrames[balloon->speaker] &= ~1;
    UploadSpriteFrame(balloon, balloon->speaker, balloon->speakerFrames[balloon->speaker]);
  }
}
