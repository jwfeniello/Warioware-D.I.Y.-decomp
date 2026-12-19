/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTaskPools ov030_02244974_usa_InitTaskPools
#define InitTaskPools_data_0224f00c target_0224f00c
#define ReadMenuKeys_bss_022557f4 target_022557f4
#define str_NWCUSBAP_0224eed4 target_0224eed4
#define DC_InvalidateRange target_02093df0
#define memcmp target_020a8d1c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct TaskPool {
  void *storage, *queue, *list;
  u8 first[20], last[20];
  int count;
  u8 active, pad[3];
  void *items;
};
struct Keys {
  u8 pad[48];
  u16 held, down, repeat, up;
};
extern "C" {
extern TaskPool *target_02255848;
extern u8 InitTaskPools_data_0224f00c[], ReadMenuKeys_bss_022557f4[], *target_022557b8,
    str_NWCUSBAP_0224eed4[];
extern Keys *target_022557ec[];
void *target_022438b4(int, int), *target_02242854(int, void *, int),
    *target_02242820(int), *target_022441c0();
void target_02244280(void *, void *), target_02244270(void *, void *),
    DC_InvalidateRange(void *, int);
int memcmp(void *, void *, int);
}
extern "C" void InitTaskPools() {
  target_02255848 = (TaskPool *)target_022438b4(128, 4);
  for (int i = 0; i < 2; i++) {
    target_02255848[i].count = InitTaskPools_data_0224f00c[i];
    target_02255848[i].items = target_022438b4(InitTaskPools_data_0224f00c[i] * 20, 4);
    target_02255848[i].storage =
        target_02242854(InitTaskPools_data_0224f00c[i], target_02255848[i].items, 20);
    target_02255848[i].queue = target_02242820(InitTaskPools_data_0224f00c[i]);
    target_02255848[i].list = target_022441c0();
    target_02255848[i].first[16] = 0;
    target_02255848[i].last[16] = 255;
    target_02244280(target_02255848[i].list, target_02255848[i].first);
    target_02244270(target_02255848[i].list, target_02255848[i].last);
    target_02255848[i].active = 1;
  }
}
