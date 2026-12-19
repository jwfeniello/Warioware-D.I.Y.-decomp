/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyEditorObjectOrder ov019_021e86a4_usa_ApplyEditorObjectOrder
#define CloseEditorObjectOrder target_021e872c
#define gSaveWriteRecord target_021cb850
#define SetGameObjectOrder target_020315fc
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* The loaded microgame data, as far as used here. */
struct GameData {
  u8 pad[GAME_OBJECT_RANK];
  u8 rank[1];  /* GAME_OBJECT_RANK: each object's place in the order */
};
extern "C" {
extern GameData *gSaveWriteRecord;  /* the game being edited (CurrentGame) */
void SetGameObjectOrder(GameData *, int place, int object),
    CloseEditorObjectOrder(MicrogameEditor *, void *);
int CountActiveMicrogameObjects(GameData *);
}

/* Button handler that ends the reordering of objects: writes objectOrder
 * into the game's object order, rebuilds each active object's rank (its
 * place in the order), then resets the toolbar (CloseEditorObjectOrder
 * with the same button). */
extern "C" void ApplyEditorObjectOrder(MicrogameEditor *editor, void *button) {
  int i;
  int j;
  GameData **game = &gSaveWriteRecord;
  for (i = 0; i < EDITOR_OBJECTS; i++)
    SetGameObjectOrder(*game, i, editor->objectOrder[i]);
  for (j = 0; j < CountActiveMicrogameObjects(*game); j++)
    (*game)->rank[editor->objectOrder[j]] = j;
  CloseEditorObjectOrder(editor, button);
}
