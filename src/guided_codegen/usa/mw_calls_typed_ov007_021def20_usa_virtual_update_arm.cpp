/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordPlaybackScene ov007_021def20_usa_virtual_update
#define PlayRecordInstrumentSelection target_021e2670
#define SetSceneControlsVisibility_021e3020 target_021e3020
#define RefreshVisibleRecordRows target_021e2c84
#define UpdateRecordPlaybackClock target_021e3468
#define SetRecordTempoAnimation target_021e3640
#define AssignVisibleRecordRows target_021e3360
/* NAMES END */
extern "C" void PlayRecordInstrumentSelection(void *);
extern "C" void SetSceneControlsVisibility_021e3020(void *);
extern "C" void RefreshVisibleRecordRows(void *);
extern "C" void UpdateRecordPlaybackClock(void *);
extern "C" void SetRecordTempoAnimation(void *);
extern "C" void AssignVisibleRecordRows(void *);
struct Component { virtual int entry0(); virtual int entry1(); virtual int entry2(); virtual int update(int); };

extern "C" int UpdateRecordPlaybackScene(unsigned char *self) {
 self[0x11fb5] = 0;
 PlayRecordInstrumentSelection(self);
 SetSceneControlsVisibility_021e3020(self);
 RefreshVisibleRecordRows(self);
 UpdateRecordPlaybackClock(self);
 SetRecordTempoAnimation(self);
 int count = *(int *)(self + 0x11c38);
 if (count) {
  count--; *(int *)(self + 0x11c38) = count;
  if (count == 0) {
  for (int i=0;i<180;i++) ((int *)(self + 0x11968))[i]=0;
  AssignVisibleRecordRows(self);
  }
 }
 int offset = ((int **)self)[0][-3];
 return ((Component *)(self+0x38))->update(*(int *)(self+offset+28));
}
