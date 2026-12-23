typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;

#include "wwdiy/canvas.h"
#include "wwdiy/display.h"
#include "wwdiy/microgame_editor.h"

/* A text string buffer (InitTextStringBuffer). */
struct TextArgs {
    u32 words[19];
};
struct CharCanvas {
    u32 words[6];
};
struct TextCanvas {
    u32 words[4];
};

extern "C" {
extern u8 target_021a0a50[]; /* the text font */
extern u8 gSaveManagerHigh[];
void SetControlVisibility(EditorControl *, int visible);
void WriteRuleBits(void *bits, int bit, int width, int value);
int CountWinConditions(SavedWinConditionGroup *);
int IsWinConditionsLocked(MicrogameEditor *);
void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles);
void FillCanvas(CanvasSurface *, int color);
void CopyClampedBufferRange(CanvasSurface *, int offset, const void *source, int sourceOffset, int size);
void InitTextStringBuffer(TextArgs *);
void FreeTextStringBuffer(TextArgs *);
void NNS_G2dCharCanvasInitForBG(CharCanvas *, void *pixels, int width, int height, int colorMode);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *font, int hSpace, int vSpace);
int DrawWinConditionGroupText(MicrogameEditor *, int draw, void *condition, TextCanvas *, int x, int y, int, int, int);
}

#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define NO_OBJECT 0xf
#define WIN_CONDITIONS 6        /* in a group */

/* The text is drawn on a canvas of 28 tiles (0x380 bytes) a row, images[3].
 * The frame around it is copied from rows of the 32 tiles wide sheet
 * GTCEBParts.NCGR, images[0]: 0 the edges, 39 the first line, 40 a plain
 * line, 23-24 the end of the list, 25-26 and 33-34 the line between two
 * conditions (on the top screen and in the list), 49-50 an empty slot, 44
 * the bottom. */
#define FRAME_ROW(row) ((row) << 10)
#define ROW_SIZE 0x380

#pragma always_inline on
/* Whether a control takes no touch (DisplayFlags.locked, CONTROL_BUSY). */
static inline void SetLocked(EditorControl *control, int locked) {
    ((DisplayFlags *)&control->flags)->locked = locked;
}
static inline const u8 *GetPixels(const CanvasSurface *canvas) { return canvas->pixels; }

/* Copies a row of the sheet to the next row of the list. */
#define COPY_ROW(editor, row, source)                                            \
    CopyClampedBufferRange(EDITOR_IMAGE(editor, 3), (row) * ROW_SIZE,            \
                           GetPixels(EDITOR_IMAGE(editor, 0)), source, ROW_SIZE)
#define ADD_ROW(editor, source) COPY_ROW(editor, editor->listRows++, source)

/* Draws the win conditions of a group as text, three rows a condition
 * ("While the ball switch is ON and ..."), for the top screen or, with
 * `forList`, for the list of the bottom screen, where it also places the
 * ruleItemButtons on the conditions and enables them, with one more button
 * for the first empty slot unless the win conditions are locked. The group
 * comes from the game in the two list views; while a condition is being made
 * (EDITOR_PICK_WIN_CONDITION, EDITOR_WIN_SWITCH_TEST) it is the edited copy
 * with the parts not chosen yet left open. Sets the list scroll to the top
 * and listRows to the rows drawn, at least `rowOffset` + `visibleRows`; both
 * description balloons are hidden first. */
extern "C" void DrawWinGroupText(MicrogameEditor *editor, int rowOffset, int visibleRows, int forList) {
    SavedWinConditionGroup group = editor->editingWinGroup;
    int notChosen = 0;
    SetControlVisibility(&editor->control118C8, 0);
    SetControlVisibility(&editor->control11B10, 0);
    switch (editor->state.current) {
    case EDITOR_WIN_GROUP:
    case EDITOR_WIN_CONDITION:
        group = ((SavedWinConditionGroup *)(EDITED_GAME + GAME_WIN_CONDITIONS))[editor->rule];
        break;
    case EDITOR_PICK_WIN_CONDITION:
        /* "When ... switch ...": neither the object nor the test is chosen */
        WriteRuleBits((u8 *)&group + editor->conditionIndex, 0, 4, WIN_UNSET);
        WriteRuleBits((u8 *)&group + editor->conditionIndex, 4, 4, NO_OBJECT);
        notChosen = 1;
        break;
    case EDITOR_WIN_SWITCH_TEST:
        WriteRuleBits((u8 *)&group + editor->conditionIndex, 0, 4, WIN_UNSET);
        notChosen = 1;
        break;
    }
    if (forList) {
        for (int i = 0; i < 6; i++)
            SetLocked(&editor->ruleItemButtons[i], 1);
        for (int i = 0; i < 6; i++)
            SetLocked(&editor->ruleItemButtons[i + 6], 1);
    }
    editor->listScroll = 0;
    editor->listScrollTarget = 0;
    editor->listRows = 0;
    editor->listRowOffset = rowOffset;
    editor->listVisibleRows = visibleRows;
    editor->panel117F0.originY = -editor->listScroll * 8;
    editor->panel11A38.originY = -editor->listScroll * 8;

    int conditions = CountWinConditions(&group);
    int rows = conditions * 3 + 4;
    if (forList && CountWinConditions(&group) <= WIN_CONDITIONS - 1)
        rows += 4;
    if (rows < editor->listRowOffset + editor->listVisibleRows)
        rows = editor->listRowOffset + editor->listVisibleRows;
    InitCanvasSurface(EDITOR_IMAGE(editor, 3), 28, rows);
    FillCanvas(EDITOR_IMAGE(editor, 3), 0);

    TextArgs args;
    InitTextStringBuffer(&args);
    CharCanvas charCanvas;
    NNS_G2dCharCanvasInitForBG(&charCanvas, EDITOR_IMAGE(editor, 3)->pixels, 28, rows, 4);
    TextCanvas textCanvas;
    NNS_G2dTextCanvasInit(&textCanvas, &charCanvas, target_021a0a50, 0, 6);

    ADD_ROW(editor, FRAME_ROW(0));
    ADD_ROW(editor, FRAME_ROW(39));
    s16 buttonY = 64;
    EditorControl *button = &editor->ruleItemButtons[0];
    for (int i = 0; i < WIN_CONDITIONS; i++) {
        int textY = (editor->listRows + 1) * 8 + 3;
        if (DrawWinConditionGroupText(editor, 0, (u8 *)&group + i, 0, 0, 0, 0, 0, 0) >= 2) {
            ADD_ROW(editor, FRAME_ROW(40));
            if (i != conditions - 1) {
                int row = forList ? 33 : 25;
                ADD_ROW(editor, FRAME_ROW(row));
                ADD_ROW(editor, FRAME_ROW(row + 1));
            } else {
                /* The same row either way; the test is still in retail's code. */
                const int last = 23;
                int row = notChosen ? last : 23;
                ADD_ROW(editor, FRAME_ROW(row));
                ADD_ROW(editor, FRAME_ROW(row + 1));
            }
            if (forList) {
                SetLocked(button, 0);
                button->y = buttonY;
                button++;
            }
            buttonY += 24;
            DrawWinConditionGroupText(editor, 1, (u8 *)&group + i, &textCanvas, 8, textY, 0, 0, 0);
        }
    }
    if (forList && CountWinConditions(&group) <= WIN_CONDITIONS - 1 && !IsWinConditionsLocked(editor)) {
        ADD_ROW(editor, FRAME_ROW(40));
        ADD_ROW(editor, FRAME_ROW(49));
        ADD_ROW(editor, FRAME_ROW(50));
        ADD_ROW(editor, FRAME_ROW(40));
        SetLocked(button, 0);
        button->y = buttonY;
    }
    while (editor->listRows < editor->listRowOffset + editor->listVisibleRows - 2) {
        COPY_ROW(editor, editor->listRows, FRAME_ROW(40));
        editor->listRows++;
    }
    ADD_ROW(editor, FRAME_ROW(44));
    ADD_ROW(editor, FRAME_ROW(0));
    FreeTextStringBuffer(&args);
}
