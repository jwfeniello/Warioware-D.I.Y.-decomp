typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/save_access.h"

/* EditorControl.touchState as bit fields: bit 6 is CONTROL_HELD. */
struct ButtonFlags {
  unsigned char unused : 6, held : 1, remaining : 1;
};
/* EditorControl.attr164 as bit fields. */
struct SpriteAttributes {
  unsigned short tile : 12, palette : 4;
};
extern "C" {
extern u8 gTouchInput[];
int IsNewRuleLocked(MicrogameEditor *);
u16 *GetTouchHistoryEntry(u8 *, int touch);
int CountActiveMicrogameObjects(u8 *game);
void ClampInt_021e93b8(int *value, int low, int high);
void SetMotionOffset(EditorControl *, short x, short y);
void PlaceDisplayObjectAt(EditorControl *, EditorControl *other);
void MoveDisplayObjectTo(EditorControl *, short x, short y, int frames, int curve);
void PositionObjectSelectionCursor(MicrogameEditor *);
void NNS_SndArcPlayerStartSeq(void *, int sequence);
}
#pragma always_inline on
static inline void SetPalette(EditorControl *control, int palette) {
  ((SpriteAttributes *)&control->attr164)->palette = palette;
}
static inline void Swap(s8 &a, s8 &b) {
  s8 t = a;
  a = b;
  b = t;
}

/* Every frame while a card of the layer order view is held: slides it along
 * the diagonal after the stylus, sorts the order by the cards' places and,
 * when the held object's place changed, moves the other cards and labels. */
extern "C" void DragEditorOrderObject(MicrogameEditor *editor, EditorControl *card) {
  if (IsNewRuleLocked(editor))
    return;
  if (!((ButtonFlags *)&card->touchState)->held || editor->object != card->id)
    return;
  short labelY; /* declared here to match */
  int touch = card->touchIndex;
  short left = card->left54;
  short cardX = card->x;
  int touchX = GetTouchHistoryEntry(gTouchInput, touch)[0];
  short top = card->top56;
  short cardY = card->y;
  int touchY = GetTouchHistoryEntry(gTouchInput, touch)[1];
  short dx = touchX - (cardX + left);
  short dy = touchY - (cardY + top);
  int x = (dx * 11 / 5 - dy) * 55 / 146;
  int count = CountActiveMicrogameObjects(gSaveManager.EditedGame());
  int base = editor->controls21828[editor->object].x;
  int half = (EDITOR_OBJECTS - count) / 2;
  ClampInt_021e93b8(&x, half * 11 + 51 - base, ((count + EDITOR_OBJECTS) / 2 - 1) * 11 + 59 - base);
  SetMotionOffset(&editor->controls21828[editor->object], x, -x * 5 / 11);
  PlaceDisplayObjectAt(&editor->control22DB8, &editor->controls21828[editor->object]);

  int before;
  for (before = 0; before < count; before++) {
    if (editor->object == editor->objectOrder[before])
      break;
  }
  for (int i = 0; i < count - 1; i++) {
    for (int j = count - 1; j > i; j--) {
      EditorControl *cardA = &editor->controls21828[editor->objectOrder[j]];
      EditorControl *cardB = &editor->controls21828[editor->objectOrder[j - 1]];
      if (cardA->x + cardA->originX < cardB->x + cardB->originX) {
        Swap(editor->objectOrder[j], editor->objectOrder[j - 1]);
      }
    }
  }
  for (int i = 0; i < EDITOR_OBJECTS; i++)
    editor->controls21828[i].pad18[0] = EDITOR_OBJECTS;
  for (int i = 0; i < count; i++)
    editor->controls21828[editor->objectOrder[i]].pad18[0] = i;
  int after;
  for (after = 0; after < count; after++) {
    if (editor->object == editor->objectOrder[after])
      break;
  }
  if (before == after)
    return;
  for (int i = 0; i < count; i++) {
    int id = editor->objectOrder[i];
    if (i == after)
      continue;
    EditorControl *control = &editor->controls21828[id];
    SetPalette(control, 2);
    int row = i + half;
    MoveDisplayObjectTo(control, row * 11 + 54, 135 - row * 5, 8, 4);
    if (before != after) {
      int step = i - after;
      short labelX = step + 93;
      labelY = 74 - (step + 1) * 14;
      MoveDisplayObjectTo(&editor->controls24870[id], labelX, labelY, 8, 4);
      MoveDisplayObjectTo(&editor->controls232E0[id], labelX, labelY, 8, 4);
      MoveDisplayObjectTo(&editor->controls25E00[id], labelX - 46, labelY, 8, 4);
    }
  }
  PositionObjectSelectionCursor(editor);
  NNS_SndArcPlayerStartSeq(editor->soundEffects, 214);
}
