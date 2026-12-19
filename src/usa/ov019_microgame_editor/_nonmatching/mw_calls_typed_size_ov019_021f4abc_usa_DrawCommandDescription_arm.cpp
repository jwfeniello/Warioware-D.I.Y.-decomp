/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawActionDescription ov019_021f4abc_usa_DrawCommandDescription
#define gEditorSpaceText target_0220f360
#define gMessageBank target_021a2760
#define ShowDescriptionBalloon target_021f8fe4
#define InitTextStringBuffer target_0200c034
#define CopyUppercaseMessage target_0200c404
#define ExpandTextMarkers target_0200c084
#define GetObjectName target_02030f94
#define gSaveManagerHigh target_021cad24
#define MemClear target_020b68d0
#define GetMessageString target_0200c3cc
#define FreeTextStringBuffer target_0200c05c
#define SetMessageArg target_0200c250
#define ReadRuleBits target_0202d690
#define ReadSignedRuleBits target_0202d6f8
#define ClampUnsigned_021e389c target_021e389c
#define GetObjectArtName target_02031018
#define GetObjectArtFrameCount target_02031458
#define HandleTextColorTag target_0200b9d8
#define DrawTaggedTextOptionallyCentered target_0200bfd4
#define CopyTextUntilMarker target_0200b574
#define MeasureTextLine target_0200b678
#define DrawPositionPreviewIcon target_02205e54
#define DrawRegionPreviewIcon target_02205fc4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_engine.h"

/* A text string buffer (InitTextStringBuffer): str is the built string. */
struct MsgBuilder {
  u32 head;
  void *str;
  u8 rest[0x44];
};

extern "C" {
extern u8 gMessageBank[];
extern u8 target_021a0a50[];
extern u8 gSaveManagerHigh[];
extern u16 gEditorSpaceText[];
void MemClear(void *, int);
void *GetMessageString(void *, int);
void *CopyUppercaseMessage(void *, void *, int, int);
void InitTextStringBuffer(MsgBuilder *);
void FreeTextStringBuffer(MsgBuilder *);
void SetMessageArg(MsgBuilder *, int, void *);
void ExpandTextMarkers(MsgBuilder *, void *);
int ReadRuleBits(void *, int, int);
int ReadSignedRuleBits(void *, int, int);
int ClampUnsigned_021e389c(int, int, int);
void *GetObjectName(u32, int);
void *GetObjectArtName(u32, u32, int);
int GetObjectArtFrameCount(u32, u32, int);
void HandleTextColorTag(void);
int DrawTaggedTextOptionallyCentered(int, int, int, int, void *, void (*)(void), int, int);
void CopyTextUntilMarker(void *, void *, int);
int MeasureTextLine(void *, int, void *, int);
void DrawPositionPreviewIcon(u8 *, int, int, int, int, int);
void DrawRegionPreviewIcon(u8 *, int, int, int, int, int, int, int);
void ShowDescriptionBalloon(u8 *, int, int, int);
}

/* ---- The saved bit fields of an action (12 bytes), by kind ------------
 * The kind is bits 0-3 (RULE_KIND_BIT), the lesson state bits 68-69
 * (RULE_ACTION_LOCK_BIT); positions are signed 10-bit fields in pixels of
 * the stage. A field one above its last value means "not chosen yet", as
 * the editor sets it while the action is being made. */
#define ACTION_VALUE_BIT 4          /* 8 bits: the mode of every kind but ACTION_MOVE */
/* MOVE_TRAVEL, "Go" */
#define GO_START_BIT 8              /* 0 from the current location, 1 from another */
#define GO_START_KIND_BIT 10        /* 0 a point, 1 an object */
#define GO_START_OBJECT_BIT 12
#define GO_START_X_BIT 16
#define GO_START_Y_BIT 26
#define GO_DIRECTION_KIND_BIT 36    /* 0 a direction, 1 a random one, 2 to a point */
#define GO_TARGET_X_BIT 38
#define GO_TARGET_Y_BIT 48
#define GO_DIRECTION_BIT 58         /* 0 north, clockwise to 7 */
/* MOVE_PLACE, "Jump to" */
#define JUMP_KIND_BIT 8             /* 0 a location, 1 another object */
#define JUMP_SHAPE_BIT 12           /* 0 a point, 1 an area */
#define JUMP_OBJECT_BIT 18
#define JUMP_LEFT_BIT 22            /* also the x and y of a point */
#define JUMP_TOP_BIT 32
#define JUMP_RIGHT_BIT 42
#define JUMP_BOTTOM_BIT 52
/* MOVE_SWAP and MOVE_FOLLOW ("Target") */
#define MOVE_OBJECT_BIT 8
/* MOVE_IN_AREA, "Roam" */
#define ROAM_STYLE_BIT 8            /* enum RoamStyle */
#define ROAM_LEFT_BIT 15
#define ROAM_TOP_BIT 25
#define ROAM_RIGHT_BIT 35
#define ROAM_BOTTOM_BIT 45
/* ACTION_SOUND: the category is the value; ACTION_ANIMATION uses
 * START_ART_BIT and START_PLAYBACK_BIT of wwdiy/microgame.h. */
#define SOUND_ENTRY_BIT 12
/* ACTION_START_POSITION: START_PLACEMENT_BIT, START_PARENT_BIT, START_X_BIT
 * and START_Y_BIT (the left and top of an area) of wwdiy/microgame.h. */
#define START_SHAPE_BIT 7           /* 0 a point, 1 an area */
#define START_RIGHT_BIT 37
#define START_BOTTOM_BIT 47

#define NOT_A_KIND 8                /* ACTION_START_POSITION + 1: shown as " " */
#define NO_OBJECT 15
#define NOT_PLACED (-0x200)         /* x of a position not chosen yet */

/* `width` bits at `bit` of the action, at most `most`. */
#define FIELD(bit, width, most) ClampUnsigned_021e389c(ReadRuleBits(bits, bit, width), 0, most)
#define SIGNED_FIELD(bit) ((s16)ReadSignedRuleBits(bits, bit, 10))
#define MSG(id) GetMessageString(gMessageBank, id)
/* Argument {i} of the text. */
#define SET_ARG(i, v) SetMessageArg(&builder, i, v)
#define EDITED_GAME (*(u32 *)(gSaveManagerHigh + 0xb2c))
#define EDITED_OBJECT (*(u32 *)(scene + 0x2b768))
/* Argument {2}: the name of the object in a 4-bit field. */
#define SET_OBJECT(pos, mx) \
  do { \
    int v_ = FIELD(pos, 4, mx); \
    SET_ARG(2, GetObjectName(EDITED_GAME, v_)); \
  } while (0)
/* The same, with a gap while no object is chosen. */
#define SET_OBJECT_IF_CHOSEN(pos, mx1, mx2) \
  do { \
    SET_ARG(2, gap); \
    if (FIELD(pos, 4, mx1) != 15) \
      SET_OBJECT(pos, mx2); \
  } while (0)
/* Argument {3}: the name of an art of the edited object. */
#define SET_ART(v) \
  do { \
    int c_ = (v); \
    SET_ARG(3, GetObjectArtName(EDITED_GAME, EDITED_OBJECT, c_)); \
  } while (0)
/* The width of the text up to its marker `n`, where the argument goes. */
#define WIDTH(buf, src, n) \
  (CopyTextUntilMarker(buf, src, n), ExpandTextMarkers(&builder, buf), \
   MeasureTextLine(target_021a0a50, 0, builder.str, 0))
/* Draws the little stage map with the point, or the area, in the gap at
 * marker `n`. */
#define DRAW_POINT(buf, n, pa, pb) \
  do { \
    int a_ = SIGNED_FIELD(pa); \
    int b_ = SIGNED_FIELD(pb); \
    int w_ = WIDTH(buf, text, n); \
    DrawPositionPreviewIcon(scene, b_, a_, icons, base + w_, y - 2); \
  } while (0)
#define DRAW_AREA(buf, n, pa, pb, pc, pd) \
  do { \
    int a_ = SIGNED_FIELD(pa); \
    int b_ = SIGNED_FIELD(pb); \
    int c_ = SIGNED_FIELD(pc); \
    int d_ = SIGNED_FIELD(pd); \
    int w_ = WIDTH(buf, text, n); \
    DrawRegionPreviewIcon(scene, d_, c_, b_, a_, icons, base + w_, y - 2); \
  } while (0)

/* Draws one action of a rule as a sentence, "Go N-EAST", "Play Gong sound
 * effect", on `canvas` at (x, y) in `color`, ending with `ending` (" and" or
 * "."), or only measures it when `draw` is 0. Returns the lines it takes: 2,
 * 0 for an empty slot. `rule` is the rule number: in rule 0 (Start) an
 * animation action reads "Set art to ..." instead of "Change art to ...".
 *
 * Points and areas are shown as a small map of the stage on `icons` at the
 * place of the argument. While the action is being made, the part that is
 * not chosen yet is a gap with a description balloon: kind 1 over a word,
 * kind 0 over a map, kind 2 over the whole line. An action that a lesson
 * disabled (RULE_LOCK_DISABLED) is shown as the mark the player has to fill
 * in (0x1401ab). */
extern "C" int DrawActionDescription(
    u8 *scene, int draw, void *bits, int rule, int canvas, int icons, int x,
    int y, u8 color, void *ending) {
  u16 textBefore[0x40];
  MsgBuilder builder;
  u16 soundName[0x80];
  u16 effectName[0x80];
  u16 targetText[0x20], startText[0x20], jumpText[0x20], jumpAreaText[0x20], roamText[0x20], placeText[0x20], placeAreaText[0x20];
  void *gap;
  void *iconGap;
  void *text;
  int start;
  int choice;

  MemClear(textBefore, 0x80);
  gap = MSG(0x1401a8);
  iconGap = MSG(0x1401a9);
  InitTextStringBuffer(&builder);
  SET_ARG(0, ending);
  text = 0;

  switch (FIELD(RULE_KIND_BIT, 4, 8)) {
  case ACTION_MOVE:
    switch (FIELD(ACTION_MOVE_MODE_BIT, 4, 6)) {
    case MOVE_TRAVEL:
      SET_ARG(8, iconGap);
      SET_ARG(10, iconGap);
      switch (FIELD(GO_START_BIT, 2, 2)) {
      case 0:
        switch (FIELD(GO_DIRECTION_KIND_BIT, 2, 3)) {
        case 0:
          text = MSG(0x1400d6);  /* "Go {9}{0}" */
          SET_ARG(9, MSG(FIELD(GO_DIRECTION_BIT, 4, 7) + 0x1400ba));
          break;
        case 1:
          text = MSG(0x1400db);  /* "Go some direction{0}" */
          break;
        case 2:
          text = MSG(0x1400d7);  /* "Go to {10}{0}" */
          break;
        default:
          text = MSG(0x1400d6);  /* "Go {9}{0}" */
          SET_ARG(9, gap);
          break;
        }
        break;
      case 1:
        switch (FIELD(GO_START_KIND_BIT, 2, 1)) {
        case 0:
          switch (FIELD(GO_DIRECTION_KIND_BIT, 2, 3)) {
          case 0:
            text = MSG(0x1400d9);  /* "Go {9} from {8}{0}" */
            SET_ARG(9, MSG(FIELD(GO_DIRECTION_BIT, 4, 7) + 0x1400ba));
            break;
          case 1:
            text = MSG(0x1400dd);  /* "Go some direction from {8}{0}" */
            break;
          case 2:
            text = MSG(0x1400da);  /* "Go from {8} to {10}{0}" */
            break;
          default:
            text = MSG(0x1400d9);  /* "Go {9} from {8}{0}" */
            SET_ARG(9, gap);
            break;
          }
          break;
        case 1:
          switch (FIELD(GO_DIRECTION_KIND_BIT, 2, 3)) {
          case 0:
            text = MSG(0x1400d8);  /* "Go {9} from {2}{0}" */
            SET_OBJECT_IF_CHOSEN(GO_START_OBJECT_BIT, 14, 14);
            SET_ARG(9, MSG(FIELD(GO_DIRECTION_BIT, 4, 7) + 0x1400ba));
            break;
          case 1:
            text = MSG(0x1400dc);  /* "Go some direction from {2}{0}" */
            SET_OBJECT_IF_CHOSEN(GO_START_OBJECT_BIT, 14, 14);
            break;
          case 2:
            text = MSG(0x1400de);  /* "Go from {2} to {10}{0}" */
            SET_OBJECT_IF_CHOSEN(GO_START_OBJECT_BIT, 14, 14);
            break;
          default:
            text = MSG(0x1400d8);  /* "Go {9} from {2}{0}" */
            SET_OBJECT_IF_CHOSEN(GO_START_OBJECT_BIT, 14, 14);
            SET_ARG(9, gap);
            break;
          }
          break;
        default:
          text = MSG(0x1400d6);  /* "Go {9}{0}" */
          SET_ARG(9, gap);
          break;
        }
        break;
      default:
        text = MSG(0x1400d6);  /* "Go {9}{0}" */
        SET_ARG(9, gap);
        break;
      }
      break;
    case MOVE_STOP:
      text = MSG(0x1400d2);  /* "Stop traveling{0}" */
      break;
    case MOVE_PLACE:
      switch (FIELD(JUMP_KIND_BIT, 4, 2)) {
      case 0:
        switch (FIELD(JUMP_SHAPE_BIT, 3, 1)) {
        case 0:
          text = MSG(0x1400c7);  /* "Jump to {10}{0}" */
          break;
        case 1:
          text = MSG(0x1400ca);  /* "Jump to somewhere in {10}{0}" */
          break;
        }
        SET_ARG(10, iconGap);
        break;
      case 1:
        text = MSG(0x1400c8);  /* "Jump to {2}{0}" */
        SET_OBJECT_IF_CHOSEN(JUMP_OBJECT_BIT, 0xf, 14);
        break;
      default:
        text = MSG(0x1400c9);  /* "Jump to {1}{0}" */
        SET_ARG(1, gap);
        break;
      }
      break;
    case MOVE_SWAP:
      text = MSG(0x1400c2);  /* "Swap places with {2}{0}" */
      SET_OBJECT_IF_CHOSEN(MOVE_OBJECT_BIT, 0xf, NO_OBJECT);
      break;
    case MOVE_IN_AREA:
      if (FIELD(ROAM_STYLE_BIT, 4, 4) == 4) {
        text = MSG(0x1400ec);  /* "Roam within {8}{0}" */
        SET_ARG(8, gap);
      } else {
        text = MSG(0x1400eb);  /* "Roam within {8}{0}" */
        SET_ARG(8, iconGap);
      }
      break;
    case MOVE_FOLLOW:
      text = MSG(0x1400b9);  /* "Target {2}{0}" */
      SET_OBJECT_IF_CHOSEN(MOVE_OBJECT_BIT, 0xf, NO_OBJECT);
      break;
    default:
      text = gEditorSpaceText;
      break;
    }
    break;
  case ACTION_SWITCH:
    SET_ARG(2, GetObjectName(EDITED_GAME, EDITED_OBJECT));
    if (FIELD(ACTION_VALUE_BIT, 8, 2) != 2) {
      text = MSG(FIELD(ACTION_VALUE_BIT, 8, 2) + 0x140143);  /* "Turn {2} switch ON{0}" */
    } else {
      text = MSG(0x140145);  /* "Turn {2} switch {1}{0}" */
      SET_ARG(1, gap);
    }
    break;
  case ACTION_LOSE:
    text = MSG(0x1400b8);  /* "End game in a loss{0}" */
    break;
  case ACTION_ANIMATION:
    if (rule == 0) {
      if (FIELD(START_ART_BIT, 8, 4) == 4) {
        text = MSG(0x1401b0);  /* "Set art to {3}{0}" */
        SET_ARG(3, gap);
      } else if (FIELD(START_PLAYBACK_BIT, 8, 3) == 3) {
        text = MSG(0x1401b1);  /* "Set art to {3} and {1}{0}" */
        SET_ART(FIELD(START_ART_BIT, 8, 4));
        SET_ARG(1, gap);
      } else {
        int c = FIELD(START_ART_BIT, 8, 4);
        if (GetObjectArtFrameCount(EDITED_GAME, EDITED_OBJECT, c) >= 2) {
          text = MSG(FIELD(START_PLAYBACK_BIT, 8, 2) + 0x1401ad);  /* "Set art to {3} and hold{0}" */
          SET_ART(FIELD(START_ART_BIT, 8, 4));
        } else {
          text = MSG(0x1401b2);  /* "Set art to {3}{0}" */
          SET_ART(FIELD(START_ART_BIT, 8, 4));
        }
      }
    } else {
      switch (FIELD(ACTION_VALUE_BIT, 8, 2)) {
      case 0:
        text = MSG(0x1400a6);  /* "Change art to {3}{0}" */
        if (FIELD(START_ART_BIT, 8, 4) == 4) {
          SET_ARG(3, gap);
        } else {
          SET_ART(FIELD(START_ART_BIT, 8, 4));
        }
        break;
      case 1:
        text = MSG(0x1400a7);  /* "Stop playing art{0}" */
        break;
      default:
        text = gEditorSpaceText;
        break;
      }
    }
    break;
  case ACTION_SOUND:
    if (FIELD(SOUND_ENTRY_BIT, 8, 8) != 8) {
      text = MSG(0x140142);  /* "Play {4} sound effect{0}" */
      int a = FIELD(ACTION_VALUE_BIT, 8, 7);
      int b = FIELD(SOUND_ENTRY_BIT, 8, 8);
      SET_ARG(4, CopyUppercaseMessage(gMessageBank, soundName, 0x100,
                              b + a * 8 + 0x140102));
    } else {
      text = MSG(0x140142);  /* "Play {4} sound effect{0}" */
      SET_ARG(4, gap);
    }
    break;
  case ACTION_EFFECT:
    if (FIELD(ACTION_VALUE_BIT, 8, 4) != 4) {
      text = MSG(0x1400ab);  /* "Activate {5} effect{0}" */
      SET_ARG(5, CopyUppercaseMessage(gMessageBank, effectName, 0x100,
                              FIELD(ACTION_VALUE_BIT, 8, 4) + 0x1400ac));
    } else {
      text = MSG(0x1400ab);  /* "Activate {5} effect{0}" */
      SET_ARG(5, gap);
    }
    break;
  case ACTION_START_POSITION:
    switch (FIELD(START_PLACEMENT_BIT, 3, 2)) {
    case 0:
      switch (FIELD(START_SHAPE_BIT, 3, 2)) {
      case 0:
        text = MSG(0x1401b3);  /* "Locate at {8}{0}" */
        SET_ARG(8, iconGap);
        break;
      case 1:
        text = MSG(0x1401b6);  /* "Locate within {8}{0}" */
        SET_ARG(8, iconGap);
        break;
      default:
        text = MSG(0x1401b5);  /* "Locate {1}{0}" */
        SET_ARG(1, gap);
        break;
      }
      break;
    case 1:
      text = MSG(0x1401b4);  /* "Attach to {2}{0}" */
      SET_ARG(2, gap);
      if (FIELD(START_PARENT_BIT, 4, NO_OBJECT) != NO_OBJECT && FIELD(START_PARENT_BIT, 4, NO_OBJECT) != -1)
        SET_OBJECT(START_PARENT_BIT, 14);
      break;
    default:
      text = gEditorSpaceText;
      break;
    }
    break;
  case NOT_A_KIND:
    text = gEditorSpaceText;
    break;
  }

  int custom = FIELD(RULE_ACTION_LOCK_BIT, RULE_LOCK_WIDTH, 2) == RULE_LOCK_DISABLED;
  if (custom)
    text = MSG(color + 0x1401ab);

  if (draw != 0 && text != 0) {
    ExpandTextMarkers(&builder, text);
    int base = DrawTaggedTextOptionallyCentered(canvas, x, y, 2, builder.str, HandleTextColorTag,
                               0, color);
    int gapBalloon = 0;
    int iconBalloon = 0;
    int lineBalloon = 0;
    int marker = 0;
    if (!custom) {
      switch (FIELD(RULE_KIND_BIT, 4, 8)) {
      case ACTION_MOVE:
        switch (FIELD(ACTION_MOVE_MODE_BIT, 4, 6)) {
        case MOVE_TRAVEL:
          start = FIELD(GO_START_BIT, 2, 2);
          if (start == 0 || start == 1) {
            choice = FIELD(GO_DIRECTION_KIND_BIT, 2, 3);
            if (choice != 0 && choice != 1) {
              if (choice == 2) {
                DRAW_POINT(targetText, 10, GO_TARGET_Y_BIT, GO_TARGET_X_BIT);
              } else {
                gapBalloon = 1;
                marker = 9;
              }
            }
          }
          start = FIELD(GO_START_BIT, 2, 2);
          if (start == 0)
            break;
          if (start == 1) {
            choice = FIELD(GO_START_KIND_BIT, 2, 1);
            if (choice == 0) {
              DRAW_POINT(startText, 8, GO_START_Y_BIT, GO_START_X_BIT);
            } else if (choice != 1) {
              gapBalloon = 1;
              marker = 9;
            }
          } else {
            gapBalloon = 1;
            marker = 9;
          }
          break;
        case MOVE_STOP:
          break;
        case MOVE_PLACE:
          switch (FIELD(JUMP_KIND_BIT, 4, 2)) {
          case 0:
            switch (FIELD(JUMP_SHAPE_BIT, 3, 1)) {
            case 0:
              if (SIGNED_FIELD(JUMP_LEFT_BIT) == NOT_PLACED) {
                iconBalloon = 1;
                marker = 10;
              } else {
                DRAW_POINT(jumpText, 10, JUMP_TOP_BIT, JUMP_LEFT_BIT);
              }
              break;
            case 1:
              if (SIGNED_FIELD(JUMP_LEFT_BIT) == NOT_PLACED) {
                iconBalloon = 1;
                marker = 10;
              } else {
                DRAW_AREA(jumpAreaText, 10, JUMP_BOTTOM_BIT, JUMP_RIGHT_BIT, JUMP_TOP_BIT, JUMP_LEFT_BIT);
              }
              break;
            }
            break;
          case 1:
            if (FIELD(JUMP_OBJECT_BIT, 4, NO_OBJECT) == NO_OBJECT) {
              gapBalloon = 1;
              marker = 2;
            }
            break;
          default:
            gapBalloon = 1;
            marker = 1;
            break;
          }
          break;
        case MOVE_SWAP:
          if (FIELD(MOVE_OBJECT_BIT, 4, NO_OBJECT) == NO_OBJECT) {
            gapBalloon = 1;
            marker = 2;
          }
          break;
        case MOVE_IN_AREA:
          if (FIELD(ROAM_STYLE_BIT, 4, 4) == 4) {
            gapBalloon = 1;
            marker = 8;
          } else {
            DRAW_AREA(roamText, 8, ROAM_BOTTOM_BIT, ROAM_RIGHT_BIT, ROAM_TOP_BIT, ROAM_LEFT_BIT);
          }
          break;
        case MOVE_FOLLOW:
          if (FIELD(MOVE_OBJECT_BIT, 4, NO_OBJECT) == NO_OBJECT) {
            gapBalloon = 1;
            marker = 2;
          }
          break;
        default:
          lineBalloon = 1;
          break;
        }
        break;
      case ACTION_SWITCH:
        if (FIELD(ACTION_VALUE_BIT, 8, 2) == 2) {
          gapBalloon = 1;
          marker = 1;
        }
        break;
      case ACTION_ANIMATION:
        if (rule == 0) {
          if (FIELD(START_ART_BIT, 8, 4) == 4) {
            gapBalloon = 1;
            marker = 3;
          } else if (FIELD(START_PLAYBACK_BIT, 8, 3) == 3) {
            gapBalloon = 1;
            marker = 1;
          }
        } else {
          switch (FIELD(ACTION_VALUE_BIT, 8, 2)) {
          case 0:
            if (FIELD(START_ART_BIT, 8, 4) == 4) {
              gapBalloon = 1;
              marker = 3;
            }
            break;
          case 1:
            break;
          default:
            lineBalloon = 1;
            break;
          }
        }
        break;
      case ACTION_SOUND:
        if (FIELD(SOUND_ENTRY_BIT, 8, 8) == 8) {
          gapBalloon = 1;
          marker = 4;
        }
        break;
      case ACTION_EFFECT:
        if (FIELD(ACTION_VALUE_BIT, 8, 4) == 4) {
          gapBalloon = 1;
          marker = 5;
        }
        break;
      case ACTION_START_POSITION:
        switch (FIELD(START_PLACEMENT_BIT, 3, 2)) {
        case 0:
          switch (FIELD(START_SHAPE_BIT, 3, 2)) {
          case 0:
            if (SIGNED_FIELD(START_X_BIT) == NOT_PLACED) {
              iconBalloon = 1;
              marker = 8;
            } else {
              DRAW_POINT(placeText, 8, START_Y_BIT, START_X_BIT);
            }
            break;
          case 1:
            if (SIGNED_FIELD(START_X_BIT) == NOT_PLACED) {
              iconBalloon = 1;
              marker = 8;
            } else {
              DRAW_AREA(placeAreaText, 8, START_BOTTOM_BIT, START_RIGHT_BIT, START_Y_BIT, START_X_BIT);
            }
            break;
          default:
            gapBalloon = 1;
            marker = 1;
            break;
          }
          break;
        case 1:
          if (FIELD(START_PARENT_BIT, 4, NO_OBJECT) == NO_OBJECT) {
            gapBalloon = 1;
            marker = 2;
          }
          break;
        default:
          lineBalloon = 1;
          break;
        }
        break;
      case NOT_A_KIND:
        lineBalloon = 1;
        break;
      }
    }

    if (gapBalloon) {
      int w = WIDTH(textBefore, text, marker);
      ShowDescriptionBalloon(scene, (s16)(w + (base + 16)), (s16)(y + 53), 1);
    } else if (iconBalloon) {
      int w = WIDTH(textBefore, text, marker);
      ShowDescriptionBalloon(scene, (s16)(w + (base + 16)), (s16)(y + 53), 0);
    } else if (lineBalloon) {
      ShowDescriptionBalloon(scene, (s16)(x + 16), (s16)(y + 53), 2);
    }
  }

  int ret = FIELD(RULE_KIND_BIT, 4, 7) == 0 ? 0 : 2;
  FreeTextStringBuffer(&builder);
  return ret;
}
