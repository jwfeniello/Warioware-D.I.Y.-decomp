/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAvailableSlot ov018_021ef800_usa_SelectAvailableSlot
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define SelectSoundPattern target_021f6550
#define InitTempoTiming target_020346e8
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define SetWidgetTextFromTable target_02037c78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ApplyTrackInstrumentToChannel target_021ebce4
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2c50, *target_021a2c1c, target_0220ad1c[];
extern int target_021a2bac, target_021a2c48;
void SetWidgetTextFromTable(u8 *, u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int), ApplyTrackInstrumentToChannel(u8 *, int),
    PlaySoundEffect(u8 *, int), SetSoundEditorMode(u8 *, int),
    SelectArrangementSlot(u8 *, int, int), SelectSoundPattern(u8 *, int),
    InitTempoTiming(u8 *, int), SetSpriteAnimationIndex(u8 *, int),
    SetControlVisibility(u8 *, int);
int IsSoundPatternInactive_021ed3c8(u8 *, int);
}
extern "C" void SelectAvailableSlot(u8 *editor) {
  SetSoundEditorMode(editor, 2);
  for (int i = 0; i < (*(u8 *volatile *)&target_021a2c1c)[6]; i++) {
    if (!IsSoundPatternInactive_021ed3c8(target_021a2c1c, i)) {
      SelectArrangementSlot(editor, i, 0);
      SelectSoundPattern(editor, i);
      InitTempoTiming(editor + 0x1c5e4, i << 5);
      break;
    }
  }
  editor[0x58] &= ~128;
}
