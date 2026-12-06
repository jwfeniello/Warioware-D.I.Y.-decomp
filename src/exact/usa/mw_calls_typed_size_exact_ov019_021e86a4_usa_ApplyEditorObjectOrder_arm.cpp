typedef signed char s8;
typedef unsigned char u8;
struct Scene{u8 pad[0x2b74d];s8 order[15];};
struct Data{u8 pad[0xe606];u8 map[1];};
extern "C" {
extern Data *target_021cb850;
void target_020315fc(Data *, int, int), target_021e872c(Scene *, u8 *);
int target_020313b4(Data *);
}
extern "C" void ov019_021e86a4_usa_ApplyEditorObjectOrder(Scene *s, u8 *w) {
  int i;
  int j;
  Data **data = &target_021cb850;
  for (i = 0; i < 15; i++) target_020315fc(*data, i, s->order[i]); for (j = 0; j < target_020313b4(*data); j++) (*data)->map[s->order[j]] = j; target_021e872c(s, w); }
