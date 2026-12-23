typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;

#include "wwdiy/canvas.h"
#include "wwdiy/display.h"
#include "wwdiy/microgame.h"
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
extern u8 gMessageBank[];
extern u8 gSaveManagerHigh[];
extern const s16 gRuleItemButtonLayout[];
extern int gEditLock;
void SetControlVisibility(EditorControl *, int visible);
void WriteRuleBits(void *bits, int bit, int width, int value);
int WriteRuleBitsB(void *bits, int bit, int width, int value);
void CopyRuleEntries(SavedRule *to, const SavedRule *from);
int CountRuleConditions(SavedRule *);
int CountRuleActions(SavedRule *);
int IsNewRuleLocked(MicrogameEditor *);
void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles);
void FillCanvas(CanvasSurface *, int color);
void CopyClampedBufferRange(CanvasSurface *, int offset, const void *source, int sourceOffset, int size);
void InitTextStringBuffer(TextArgs *);
void FreeTextStringBuffer(TextArgs *);
void NNS_G2dCharCanvasInitForBG(CharCanvas *, void *pixels, int width, int height, int colorMode);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *font, int hSpace, int vSpace);
int DrawConditionDescription(MicrogameEditor *, int draw, SavedCondition *, TextCanvas *, CanvasSurface *icons,
                             int x, int y, int color, void *ending, void *subject);
int DrawActionDescription(MicrogameEditor *, int draw, SavedAction *, int rule, TextCanvas *, CanvasSurface *icons,
                          int x, int y, int color, void *ending);
void *GetRuleDescriptionMessage(MicrogameEditor *, SavedCondition *, int);
int HasTextMarker(void *message, int marker);
void *GetMessageString(void *bank, int message);
}

#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define EDITED_RULES ((SavedRules *)(EDITED_GAME + GAME_RULES))
#define MSG(id) GetMessageString(gMessageBank, id)
#define CONDITIONS 6 /* of a rule */
#define ACTIONS 6
#define NO_OBJECT 0xf
#define NO_POSITION -0x200
#define NO_TIME 0x41
#define NEW_RULES_LOCKED 4 /* gEditLock */

/* The text is drawn on a canvas of 28 tiles (0x380 bytes) a row, images[3].
 * The frame around it is copied from rows of the 32 tiles wide sheet
 * GTCEBParts.NCGR, images[0]: 0 the edges, 39 the first line, 40 a plain
 * line, 19-20 and 21-22 the headings of the conditions and the actions,
 * 41-42 and 43 the line between the two, 23-38 the lines behind a sentence,
 * 45-46 and 47-48 an empty slot for a condition and an action, 44 the
 * bottom. */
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

#define CONDITION (&rule.conditions[editor->conditionIndex])
#define ACTION (&rule.actions[editor->actionIndex])
#define NEXT_ACTION (&rule.actions[editor->actionIndex + 1])

/* Draws the rule being edited as text, with the settings not asked yet
 * marked as open: copies the rule, writes "not set" values into the fields
 * that the current question and the later ones fill in, then writes its
 * conditions and actions as sentences. With `forList` it is the list of the
 * bottom screen: the ruleItemButtons are placed on the sentences and
 * enabled, with one more for the first empty slot of either kind unless the
 * rule is locked. */
extern "C" void DrawEditedRuleText(MicrogameEditor *editor, int rowOffset, int visibleRows, int forList) {
    SavedRule rule = editor->editingRule;
    int notChosen = 0;
    SetControlVisibility(&editor->control118C8, 0);
    SetControlVisibility(&editor->control11B10, 0);
    switch (editor->state.current) {
    case EDITOR_START_ART_PLAYBACK:
        WriteRuleBits(NEXT_ACTION, 0, 4, 0);
        WriteRuleBits(ACTION, 20, 8, 3);
        notChosen = 1;
        break;
    case EDITOR_START_PLACE_KIND:
        WriteRuleBits(ACTION, 4, 3, 2);
        notChosen = 1;
        break;
    case EDITOR_START_POINT_OR_AREA:
        WriteRuleBits(ACTION, 7, 3, 2);
        notChosen = 1;
        break;
    case EDITOR_START_OVERLAP:
    case EDITOR_START_POINT:
    case EDITOR_START_AREA:
        WriteRuleBitsB(ACTION, 17, 10, NO_POSITION);
        notChosen = 1;
        break;
    case EDITOR_START_ATTACH_OBJECT:
        WriteRuleBits(ACTION, 13, 4, NO_OBJECT);
        notChosen = 1;
        break;
    case EDITOR_OBJECT_RULE:
    case EDITOR_RULE_ITEM:
        CopyRuleEntries(&rule, &EDITED_RULES->objects[editor->object].rules[editor->rule]);
        break;
    case EDITOR_PICK_CONDITION:
        WriteRuleBits(CONDITION, 0, 4, 7);
        notChosen = 1;
        break;
    case EDITOR_TAP_TARGET:
        WriteRuleBits(CONDITION, 4, 2, 2);
        notChosen = 1;
        break;
    case EDITOR_TIME_KIND:
        WriteRuleBits(CONDITION, 4, 8, 2);
        notChosen = 1;
        break;
    case EDITOR_TIME:
        WriteRuleBitsB(CONDITION, 12, 8, NO_TIME);
        notChosen = 1;
        break;
    case EDITOR_CONTACT_KIND:
        WriteRuleBits(CONDITION, 4, 2, 2);
        notChosen = 1;
        break;
    case EDITOR_TOUCH_SHAPE:
    case EDITOR_OVERLAP_SHAPE:
    case EDITOR_CONTACT_OBJECT:
    case EDITOR_CONTACT_AREA:
        WriteRuleBits(CONDITION, 50, 2, 2);
        WriteRuleBits(CONDITION, 50, 2, 2);
        break;
    case EDITOR_SWITCH_OBJECT:
        WriteRuleBits(CONDITION, 12, 4, NO_OBJECT);
        WriteRuleBits(CONDITION, 16, 8, 4);
        notChosen = 1;
        break;
    case EDITOR_SWITCH_TEST:
        WriteRuleBits(CONDITION, 16, 8, 4);
        notChosen = 1;
        break;
    case EDITOR_ART_TEST:
        WriteRuleBits(CONDITION, 4, 8, 2);
        notChosen = 1;
        break;
    case EDITOR_ART_TEST_ART:
        WriteRuleBits(CONDITION, 12, 8, 4);
        notChosen = 1;
        break;
    case EDITOR_OUTCOME_TEST:
        WriteRuleBits(CONDITION, 4, 8, 6);
        notChosen = 1;
        break;
    case EDITOR_PICK_ACTION:
        WriteRuleBits(ACTION, 0, 4, 8);
        notChosen = 1;
        break;
    case EDITOR_TRAVEL_TYPE:
        WriteRuleBits(ACTION, 4, 4, 6);
        notChosen = 1;
        break;
    case EDITOR_GO_START_KIND:
    case EDITOR_GO_START_POINT_OR_OBJECT:
    case EDITOR_GO_START_POINT:
    case EDITOR_GO_START_OBJECT:
    case EDITOR_GO_START_OBJECT_POINT:
        WriteRuleBits(ACTION, 8, 2, 2);
        notChosen = 1;
        break;
    case EDITOR_GO_DIRECTION_KIND:
    case EDITOR_GO_TARGET_POINT:
    case EDITOR_GO_DIRECTION:
        WriteRuleBits(ACTION, 36, 2, 3);
        notChosen = 1;
        break;
    case EDITOR_JUMP_KIND:
    case EDITOR_JUMP_POINT_OR_AREA:
        WriteRuleBits(ACTION, 8, 4, 2);
        notChosen = 1;
        break;
    case EDITOR_JUMP_OVERLAP:
    case EDITOR_JUMP_POINT:
    case EDITOR_JUMP_AREA:
        WriteRuleBitsB(ACTION, 22, 10, NO_POSITION);
        notChosen = 1;
        break;
    case EDITOR_JUMP_OBJECT:
        WriteRuleBits(ACTION, 18, 4, NO_OBJECT);
        notChosen = 1;
        break;
    case EDITOR_SWAP_OBJECT:
        WriteRuleBits(ACTION, 8, 4, NO_OBJECT);
        notChosen = 1;
        break;
    case EDITOR_ROAM_STYLE:
    case EDITOR_ROAM_OVERLAP:
    case EDITOR_ROAM_AREA:
        WriteRuleBits(ACTION, 8, 4, 4);
        notChosen = 1;
        break;
    case EDITOR_TARGET_OBJECT:
        WriteRuleBits(ACTION, 8, 4, NO_OBJECT);
        notChosen = 1;
        break;
    case EDITOR_SWITCH_ACTION:
        WriteRuleBits(ACTION, 4, 8, 2);
        notChosen = 1;
        break;
    case EDITOR_ART_ACTION:
        WriteRuleBits(ACTION, 4, 8, 2);
        notChosen = 1;
        break;
    case EDITOR_START_ART:
        WriteRuleBits(NEXT_ACTION, 0, 4, 0);
        /* fall through */
    case EDITOR_ART_ACTION_ART:
        WriteRuleBits(ACTION, 12, 8, 4);
        notChosen = 1;
        break;
    case EDITOR_SOUND_CATEGORY:
    case EDITOR_SOUND:
        WriteRuleBits(ACTION, 12, 8, 8);
        notChosen = 1;
        break;
    case EDITOR_STAGE_EFFECT:
        WriteRuleBits(ACTION, 4, 8, 4);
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

    int conditions = CountRuleConditions(&rule);
    int actions = CountRuleActions(&rule);
    int rows = (conditions + actions) * 3 + 8;
    if (actions != 0)
        rows += 4;
    if (editor->state.current == EDITOR_OBJECT_RULE)
        rows += 1;
    if (forList)
        rows += 6;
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
    if (editor->rule) {
        ADD_ROW(editor, FRAME_ROW(19));
        ADD_ROW(editor, FRAME_ROW(20));
    }
    s16 buttonY = gRuleItemButtonLayout[2];
    EditorControl *button = &editor->ruleItemButtons[0];
    for (int i = 0; i < CONDITIONS; i++) {
        int textY = (editor->listRows + 1) * 8 + 3;
        if (DrawConditionDescription(editor, 0, &rule.conditions[i], 0, 0, 0, 0, 0, 0, 0) < 2)
            break;
        ADD_ROW(editor, FRAME_ROW(40));
        if (i != conditions - 1) {
            int row = forList ? 33 : 25;
            ADD_ROW(editor, FRAME_ROW(row));
            ADD_ROW(editor, FRAME_ROW(row + 1));
        } else {
            void *message = GetRuleDescriptionMessage(editor, &rule.conditions[i], 0);
            int row;
            if (editor->editingCondition && notChosen && editor->conditionIndex == i)
                row = 23;
            else if (forList)
                row = HasTextMarker(message, 0) ? 35 : 37;
            else
                row = HasTextMarker(message, 0) ? 27 : 29;
            ADD_ROW(editor, FRAME_ROW(row));
            ADD_ROW(editor, FRAME_ROW(row + 1));
        }
        if (forList) {
            SetLocked(button, 0);
            button->y = buttonY;
            button++;
        }
        buttonY += 24;
        DrawConditionDescription(editor, 1, &rule.conditions[i], &textCanvas, EDITOR_IMAGE(editor, 3), 8, textY, 0, 0, 0);
    }
    if (editor->rule)
        ADD_ROW(editor, FRAME_ROW(40));
    if (forList && CountRuleConditions(&rule) < CONDITIONS && !IsNewRuleLocked(editor) && gEditLock != NEW_RULES_LOCKED) {
        ADD_ROW(editor, FRAME_ROW(45));
        ADD_ROW(editor, FRAME_ROW(46));
        ADD_ROW(editor, FRAME_ROW(40));
        SetLocked(button, 0);
        button->y = buttonY;
        buttonY += 24;
    }

    if (actions != 0) {
        button = &editor->ruleItemButtons[6];
        if (editor->rule) {
            if (editor->state.current == EDITOR_OBJECT_RULE) {
                buttonY += 40;
                ADD_ROW(editor, FRAME_ROW(41));
                ADD_ROW(editor, FRAME_ROW(42));
                ADD_ROW(editor, FRAME_ROW(40));
            } else {
                buttonY += 32;
                ADD_ROW(editor, FRAME_ROW(43));
                ADD_ROW(editor, FRAME_ROW(40));
            }
            ADD_ROW(editor, FRAME_ROW(21));
            ADD_ROW(editor, FRAME_ROW(22));
        }
        for (int i = 0; i < ACTIONS; i++) {
            int textY = (editor->listRows + 1) * 8 + 3;
            if (DrawActionDescription(editor, 0, &rule.actions[i], editor->rule, &textCanvas, EDITOR_IMAGE(editor, 3), 8, textY, 0, 0) < 2)
                break;
            int row = forList ? 31 : 23;
            int nextRow = row + 1;
            if (editor->rule == 0) {
                row = 40;
                nextRow = 40;
            }
            ADD_ROW(editor, FRAME_ROW(40));
            ADD_ROW(editor, FRAME_ROW(row));
            ADD_ROW(editor, FRAME_ROW(nextRow));
            buttonY += 8;
            if (forList) {
                SetLocked(button, 0);
                button->y = buttonY;
                button++;
            }
            buttonY += 16;
            DrawActionDescription(editor, 1, &rule.actions[i], editor->rule, &textCanvas, EDITOR_IMAGE(editor, 3), 8, textY, 0, MSG(0x1400f3));
        }
        if (forList && CountRuleActions(&rule) <= ACTIONS - 1 && !IsNewRuleLocked(editor) && gEditLock != NEW_RULES_LOCKED) {
            ADD_ROW(editor, FRAME_ROW(40));
            ADD_ROW(editor, FRAME_ROW(47));
            ADD_ROW(editor, FRAME_ROW(48));
            SetLocked(button, 0);
            button->y = buttonY + 8;
        }
    }
    while (editor->listRows < editor->listRowOffset + editor->listVisibleRows - 2) {
        COPY_ROW(editor, editor->listRows, FRAME_ROW(40));
        editor->listRows++;
    }
    ADD_ROW(editor, FRAME_ROW(44));
    ADD_ROW(editor, FRAME_ROW(0));
    FreeTextStringBuffer(&args);
}
