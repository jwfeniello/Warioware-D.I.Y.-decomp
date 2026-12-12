/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitSelectedCreationRecord ov008_021e27e4_usa_CommitSelectedCreationRecord
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define ClearAndInitRecord_0203029c target_0203029c
#define CallClearAndInitTrackData target_02031fa4
#define ClearBuffer3800_02032160 target_02032160
#define SetRecordSlotHalfword target_0202a3dc
#define CommitSaveWithWorkerSync target_0202c25c
#define RefreshSelectedRecordPreview target_021e2d8c
#define UpdateRecordSlotActions target_021e2f18
#define FocusSelectedRecordSlot target_021e3118
#define DrawRecordSlotEntry target_021e3244
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2c34, target_021a2bec;
extern u8 gSaveManagerHigh[], gSaveManager[];
void ClearAndInitRecord_0203029c(u8 *), CallClearAndInitTrackData(u8 *), ClearBuffer3800_02032160(u8 *),
    SetRecordSlotHalfword(u8 *, int, int, int), CommitSaveWithWorkerSync(u8 *),
    RefreshSelectedRecordPreview(u8 *), UpdateRecordSlotActions(u8 *), FocusSelectedRecordSlot(u8 *),
    DrawRecordSlotEntry(u8 *), PlaySoundEffect(u8 *, int);
}

extern "C" void CommitSelectedCreationRecord(u8 *s) {
  switch (target_021a2c34) {
  case 0:
    ClearAndInitRecord_0203029c(s + 0x24c8 + target_021a2bec * 65536);
    break;
  case 1:
    CallClearAndInitTrackData(s + 0x24c8 + target_021a2bec * 65536);
    break;
  case 2:
    ClearBuffer3800_02032160(s + 0x24c8 + target_021a2bec * 65536);
    break;
  }
  SetRecordSlotHalfword(gSaveManager, target_021a2c34, target_021a2bec, 0);
  gSaveManagerHigh[0xb08] = 1;
  if (gSaveManagerHigh[0xb08])
    CommitSaveWithWorkerSync(gSaveManager);
  RefreshSelectedRecordPreview(s);
  UpdateRecordSlotActions(s);
  FocusSelectedRecordSlot(s);
  DrawRecordSlotEntry(s);
  PlaySoundEffect(s + 0x22654, 36);
}
