typedef unsigned char u8;
struct Flags {
  u8 rest : 7, hidden : 1;
};
struct Messages {
  int ids[3][3];
};
extern "C" {
extern Messages target_021ed410;
extern int target_021a2c60, target_021a2c04, target_021a2be0;
extern u8 target_021cc990[], target_021a2760[];
int target_021ec6f4(u8 *, int, int, int, int), target_02034e88(u8 *),
    target_0200c3cc(u8 *, int);
void target_02043ae4(u8 *, int);
}

extern "C" void ov002_021e2c58_usa_ShowSelectedMenuMessage(u8 *scene) {
  if (((Flags *)(scene + 0x18148))->hidden || target_021a2c60 != 0)
    return;
  int type = target_021a2c04, mode = target_021a2be0;
  int msg = 0x50024 + type;
  if (!mode ||
      target_021ec6f4(scene, type, mode, *(int *)(scene + 0x21ab4), 0)) {
    Messages messages = target_021ed410;
    msg = (messages.ids[target_021a2c04][target_021a2be0]);
    msg += *(int *)(scene + 0x21ab4);
  }
  if (target_02034e88(target_021cc990))
    target_02043ae4(scene + 0x23e8, target_0200c3cc(target_021a2760, msg));
}
