/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureScoreWindow ov018_021ea214_usa_register_locals
#define ClampInt_021de4e0 target_021de4e0
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* Part of the display settings at data_020c94f4 (see SetDisplaySettings in
 * main). The names are probable: a window rectangle with the layers and
 * effects inside and outside it, then a colour effect (SetDisplaySettings
 * writes mode 2 and layers 61 here; the note editor's frame update writes
 * blend weights at 0x124 and 0x128). */
typedef struct DisplaySettings {
  u8 pad0[0xE4];
  u32 windowLeft;     /* 0xE4 */
  u32 windowTop;
  u32 windowRight;
  u32 windowBottom;   /* 0xF0 */
  u8 padF4[0xFC - 0xF4];
  u32 insideLayers;   /* 0xFC */
  u8 insideEffect;    /* 0x100 */
  u8 pad101[0x10C - 0x101];
  u32 outsideLayers;  /* 0x10C */
  u8 outsideEffect;   /* 0x110 */
  u8 pad111[3];
  u32 windowMask;     /* 0x114 probably the enabled windows; the other screen's is 0x128 bytes on (UpdateNoteSelectionHighlight_021eaf3c) */
  u32 effectMode;     /* 0x118 */
  u32 effectLayers;   /* 0x11C */
  u32 effectLayers2;  /* 0x120 */
} DisplaySettings;

/* Declared as bytes and cast: declaring the global as a DisplaySettings
 * compiles the last four stores in a different order. */
extern u8 gScreens[];
#define DISPLAY ((DisplaySettings *)gScreens)
extern void ClampInt_021de4e0();

#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 192
/* Screen position of the score grid's pixel 0. */
#define GRID_SCREEN_X 25
#define GRID_SCREEN_Y 8

/* Sets the display window to the score grid (25,8 - 216,160) with the
 * default layers and colour effect. With the microphone tool the effect
 * mode is 0. With the select tool and a selection being made, moved or
 * shown (selectState 1-3), the effect mode and layers become 2 and 4 and
 * the window covers the selection after its move (selectLeft/selectRight
 * plus moveX, the full grid height), clamped to the screen; with no
 * selection the effect layers are 0. Probably what lights up the selected
 * steps. */
void ConfigureScoreWindow(NoteEditor *editor) {
  register int mode;
  register int edge;
  int left;
  int top;
  int right;
  int bottom;

  DISPLAY->effectMode = 1;
  DISPLAY->effectLayers = 1;
  DISPLAY->effectLayers2 = 20;
  DISPLAY->windowLeft = GRID_SCREEN_X;
  DISPLAY->windowTop = GRID_SCREEN_Y;
  DISPLAY->windowRight = 216;
  DISPLAY->windowBottom = 160;
  DISPLAY->insideLayers = 31;
  DISPLAY->insideEffect = 1;
  DISPLAY->outsideLayers = 31;
  DISPLAY->outsideEffect = 0;
  DISPLAY->windowMask = 2;
  mode = editor->toolGroup.selected;
  if (mode == NOTE_TOOL_MICROPHONE) {
    DISPLAY->effectMode = 0;
  } else if (mode == NOTE_TOOL_SELECT) {
    /* selectState is 1, 2 or 3. */
    if ((unsigned int)(editor->selectState - 1) <= 2) {
      DISPLAY->effectMode = 2;
      DISPLAY->effectLayers = 4;
      edge = editor->selectLeft + editor->moveX + GRID_SCREEN_X;
      top = GRID_SCREEN_Y;
      left = edge;
      right = editor->selectRight + editor->moveX + GRID_SCREEN_X - 1;
      bottom = 160;
      ClampInt_021de4e0(&left, 0, SCREEN_WIDTH - 1);
      ClampInt_021de4e0(&right, 0, SCREEN_WIDTH - 1);
      ClampInt_021de4e0(&top, 0, SCREEN_HEIGHT - 1);
      ClampInt_021de4e0(&bottom, 0, SCREEN_HEIGHT - 1);
      DISPLAY->windowLeft = left;
      DISPLAY->windowTop = top;
      DISPLAY->windowRight = right;
      DISPLAY->windowBottom = bottom;
    } else {
      DISPLAY->effectLayers = 0;
    }
  }
}
