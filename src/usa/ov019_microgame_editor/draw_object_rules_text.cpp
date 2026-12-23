typedef unsigned int u32;
typedef unsigned char u8;

#include "wwdiy/canvas.h"
#include "wwdiy/microgame.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/save_access.h"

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
extern u8 gMessageBank[];
void SetControlVisibility(EditorControl *, int visible);
int DrawConditionDescription(MicrogameEditor *, int draw, SavedCondition *, TextCanvas *, CanvasSurface *icons,
                             int x, int y, int color, void *ending, void *subject);
int DrawActionDescription(MicrogameEditor *, int draw, SavedAction *, int rule, TextCanvas *, CanvasSurface *icons,
                          int x, int y, int color, void *ending);
void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles);
void FillCanvas(CanvasSurface *, int color);
void CopyClampedBufferRange(CanvasSurface *, int offset, const void *source, int sourceOffset, int size);
void InitTextStringBuffer(TextArgs *);
void FreeTextStringBuffer(TextArgs *);
void NNS_G2dCharCanvasInitForBG(CharCanvas *, void *pixels, int width, int height, int colorMode);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *font, int hSpace, int vSpace);
int CountRuleConditions(SavedCondition *);
int CountRuleActions(SavedCondition *);
void *GetMessageString(void *bank, int message);
}

#define RULES 6 /* of an object: Start and AI 1-5 */
#define CONDITIONS 6
#define ACTIONS 6
#define EDITED_RULES ((SavedRules *)((u8 *)gSaveManager.writeRecord + GAME_RULES))
#define MSG(id) GetMessageString(gMessageBank, id)

/* The text is drawn on a canvas of 28 tiles (0x380 bytes) a row, images[3].
 * The frame around it is copied from rows of the 32 tiles wide sheet
 * GTCEBParts.NCGR, images[0]: 0 an empty line, 1-18 the three lines of each
 * rule's icon, 40 a plain line, 43 the line between conditions and actions,
 * 44 the bottom of a rule. */
#define FRAME_ROW(row) ((row) << 10)
#define ROW_SIZE 0x380

#pragma always_inline on
static inline const u8 *GetPixels(const CanvasSurface *canvas) { return canvas->pixels; }

/* Copies a row of the sheet to a row of the list. */
#define COPY_ROW(editor, row, source)                                            \
    CopyClampedBufferRange(EDITOR_IMAGE(editor, 3), (row) * ROW_SIZE,            \
                           GetPixels(EDITOR_IMAGE(editor, 0)), source, ROW_SIZE)
#define ADD_ROW(editor, source) COPY_ROW(editor, editor->listRows++, source)

/* Draws the object view's rule list: all six rules of the object (Start and
 * AI 1-5), each with its icon and its conditions and actions as sentences,
 * into a canvas as high as the text. The panel scrolls over it. */
extern "C" void DrawObjectRulesText(MicrogameEditor *editor) {
    editor->listScroll = 0;
    editor->listScrollTarget = 0;
    editor->listRows = 0;
    editor->listRowOffset = 11;
    editor->listVisibleRows = 21;
    SetControlVisibility(&editor->control118C8, 0);
    SetControlVisibility(&editor->control11B10, 0);

    int rows = 4;
    for (int i = 0; i < RULES; i++) {
        SavedRule *rule = &EDITED_RULES->objects[editor->object].rules[i];
        for (int j = 0; j < CONDITIONS; j++)
            rows += DrawConditionDescription(editor, 0, &rule->conditions[j], 0, 0, 0, 0, 0, 0, 0);
        for (int j = 0; j < ACTIONS; j++)
            rows += DrawActionDescription(editor, 0, &rule->actions[j], i, 0, 0, 0, 0, 0, 0);
        rows += 4;
    }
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

    for (int i = 0; i < RULES; i++) {
        SavedRule *rule = &EDITED_RULES->objects[editor->object].rules[i];
        int conditions = CountRuleConditions(rule->conditions);
        CountRuleActions(rule->conditions);
        int conditionRows = 0, actionRows = 0;
        for (int j = 0; j < CONDITIONS; j++)
            conditionRows += DrawConditionDescription(editor, 0, &rule->conditions[j], 0, 0, 0, 0, 0, 0, 0);
        for (int j = 0; j < ACTIONS; j++)
            actionRows += DrawActionDescription(editor, 0, &rule->actions[j], i, 0, 0, 0, 0, 0, 0);
        int textRows = conditionRows + actionRows;
        COPY_ROW(editor, editor->listRows, FRAME_ROW(i * 3 + 1));
        COPY_ROW(editor, editor->listRows + 1, FRAME_ROW(i * 3 + 2));
        COPY_ROW(editor, editor->listRows + 2, FRAME_ROW((i + 1) * 3));
        COPY_ROW(editor, editor->listRows + 3 + textRows, FRAME_ROW(44));
        if (textRows != 0) {
            for (int j = 0; j < textRows; j++)
                COPY_ROW(editor, editor->listRows + 3 + j, FRAME_ROW(40));
            if (conditionRows != 0)
                COPY_ROW(editor, editor->listRows + 2 + conditionRows, FRAME_ROW(43));
        } else {
            editor->listRows += 4;
            continue;
        }
        editor->listRows += 2;
        for (int j = 0; j < CONDITIONS; j++) {
            int y = editor->listRows * 8 + 5;
            void *ending = MSG(0x140150);
            void *subject = MSG(0x140150);
            if (j == conditions - 1) {
                ending = MSG(0x1401a3);
                subject = MSG(0x1401a4);
            }
            editor->listRows += DrawConditionDescription(editor, 1, &rule->conditions[j], &textCanvas,
                                                         EDITOR_IMAGE(editor, 3), 8, y, 0, ending, subject);
        }
        int top = conditionRows ? 12 : 8;
        for (int j = 0; j < ACTIONS; j++) {
            int y = top + editor->listRows * 8;
            void *ending = MSG(0x1400f3);
            editor->listRows += DrawActionDescription(editor, 1, &rule->actions[j], i, &textCanvas,
                                                      EDITOR_IMAGE(editor, 3), 8, y, 0, ending);
        }
        editor->listRows += 2;
    }
    while (editor->listRows < editor->listRowOffset + editor->listVisibleRows - 1) {
        COPY_ROW(editor, editor->listRows, FRAME_ROW(0));
        editor->listRows++;
    }
    ADD_ROW(editor, FRAME_ROW(0));
    FreeTextStringBuffer(&args);
}
