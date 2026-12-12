/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveCurrentSelection ov002_021e4668_usa_SaveCurrentSelection
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define ClearMenuEntryScores target_02028600
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowEntryScoreDigits target_021eafa8
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[], gSaveManager[];
extern int target_021a2cc4;
void ClearMenuEntryScores(u8 *, int), CommitSaveWithWorkerSync(u8 *),
    ShowEntryScoreDigits(u8 *, int), SetAnimationActive(u8 *, int),
    PlaySoundEffect(u8 *, int);
}

extern "C" void SaveCurrentSelection(u8 *s) {
  ClearMenuEntryScores(gSaveManager, target_021a2cc4);
  gSaveManagerHigh[0xb08] = 1;
  if (gSaveManagerHigh[0xb08])
    CommitSaveWithWorkerSync(gSaveManager);
  ShowEntryScoreDigits(s, 1);
  SetAnimationActive(s + 0x10c2c, 0);
  PlaySoundEffect(s + 0x120, 36);
}
