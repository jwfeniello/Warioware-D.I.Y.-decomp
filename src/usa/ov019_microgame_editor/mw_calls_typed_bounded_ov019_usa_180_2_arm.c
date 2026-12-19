/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEditorTimelineScale ov019_02206258_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
#define GetEditorTimelineScale_data_022089b8 target_022089b8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame.h"

extern u8 gSaveManagerHigh[];
/* Two words, chosen by the game length: [0] short, [1] long. */
extern u8 GetEditorTimelineScale_data_022089b8[];

/* The game being edited: the word at data_021cad24 + 0xB2C (CurrentGame).
 * It is addressed from data_021cad24 as the retail code does. */
#define EDITED_GAME (*(u32 *)(gSaveManagerHigh + 0xb2c))

/* Returns the word of data_022089b8 for the game's length setting
 * ([1] when the game is long, [0] otherwise), probably a timeline scale. */
int GetEditorTimelineScale()
{
  return ((u32 *)GetEditorTimelineScale_data_022089b8)[*(u8 *)(EDITED_GAME + GAME_LENGTH_SETTING) == 1];
}
