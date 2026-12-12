/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyEditorObjectOrder ov019_021e86a4_usa_ApplyEditorObjectOrder
#define SetObjectOrder target_020315fc
#define ResetEditorToolbarSelection target_021e872c
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
struct Scene{u8 pad[0x2b74d];s8 order[15];};
struct Data{u8 pad[0xe606];u8 map[1];};
extern "C" {
extern Data *target_021cb850;
void SetObjectOrder(Data *, int, int), ResetEditorToolbarSelection(Scene *, u8 *);
int CountActiveMicrogameObjects(Data *);
}
extern "C" void ApplyEditorObjectOrder(Scene *s, u8 *w) {
  int i;
  int j;
  Data **data = &target_021cb850;
  for (i = 0; i < 15; i++) SetObjectOrder(*data, i, s->order[i]); for (j = 0; j < CountActiveMicrogameObjects(*data); j++) (*data)->map[s->order[j]] = j; ResetEditorToolbarSelection(s, w); }
