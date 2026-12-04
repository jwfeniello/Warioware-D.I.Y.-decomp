typedef unsigned char u8;
typedef unsigned short u16;
struct ThreeWords {
  unsigned words[3];
};
struct SaveRecord {
  unsigned version;
  unsigned field_0004;
  u8 field_0008[8];
  unsigned field_0010;
  unsigned sequence;
  u8 field_0018[8];
  u8 field_0020;
  u16 field_0022;
  u8 field_0024;
  u16 saveDay;
  u8 field_0028[19];
  u8 field_003b[19];
  unsigned field_0050;
  u16 field_0054;
  u8 field_0056[6];
  u8 field_005c[64];
  u8 field_009c[12];
  u8 field_00a8[600];
  u8 field_0300[950];
  u8 field_06b6;
  u8 field_06b7;
  u8 field_06b8;
  ThreeWords field_06bc;
  ThreeWords field_06c8;
  u16 field_06d4[6];
  u16 field_06e0[273];
  u16 field_0902[30];
  u16 field_093e[9];
  u8 field_0950[285];
  u8 field_0a6d[30];
  u8 field_0a8b[9];
  u8 field_0a94[32];
  u16 field_0ab4[91];
  u16 field_0b6a[90];
  u16 field_0c1e[91];
  u16 field_0cd4[90];
  u16 field_0d88[91];
  u16 field_0e3e[90];
  u16 field_0ef2[91];
  u16 field_0fa8[90];
  u16 field_105c[1092];
  u16 field_18e4[1080];
  u16 field_2154[91];
  u16 field_220a[90];
  u16 field_22be[91];
  u16 field_2374[90];
  u16 field_2428[273];
  u16 field_264a[270];
  u16 field_2866[270];
  u8 field_2a82[22];
  u16 field_2a98[66];
  u8 field_2b1c[13];
  unsigned flags;
  u8 field_2b30;
  u8 field_2b31[128];
  u8 field_2bb1[128];
  u8 field_2c31[120];
  unsigned field_2cac;
  ThreeWords field_2cb0;
  unsigned field_2cbc;
  unsigned field_2cc0;
  unsigned field_2cc4;
  unsigned field_2cc8;
  unsigned field_2ccc;
  unsigned field_2cd0;
  unsigned field_2cd4;
  u8 dayCount;
  u16 lastDay;
  u8 field_2cdc[150];
  u8 selectedEntry;
  u8 field_2d73[5];
  u8 field_2d78[6];
  u8 itemsToday;
  u8 field_2d7f;
  u8 field_2d80[637];
};
extern "C" {
extern u8 target_0219f920[], target_020ca010[];
extern int target_020c0df0[];
void target_0202b2c0(u8 *), target_02098a98(void *),
    target_02006d1c(void *, unsigned, void *, unsigned), target_0202876c(u8 *),
    target_02095568(unsigned, void *, unsigned), target_0200274c(void *),
    target_020060b8(void *, int);
u8 *target_02002730(unsigned, int);
int target_0202d2dc(u8 *, SaveRecord *), target_02028870(u8 *);
u16 target_0202d37c();
}
#define CopySaveField(out, in)                                                 \
  do {                                                                         \
    for (unsigned index = 0; index < sizeof(out) / sizeof((out)[0]); ++index)  \
      (out)[index] = (in)[index];                                              \
  } while (0)

extern "C" void main_0202a80c_usa_LoadLatestSave(u8 *save) {
  SaveRecord *dest = (SaveRecord *)save;
  target_0202b2c0(save);
  save[0x28b08] = 0;
  save[0x28b28] = 0;
  save[0x28b29] = 0;
  *(int *)(save + 0x28b2c) = 0;
  for (int i = 0; i < 3; ++i) {
    *(int *)(save + 4 * i + 0x28b30) = 0;
    *(int *)(save + 4 * i + 0x28b3c) = 0;
    *(int *)(save + 4 * i + 0x28b48) = 0;
  }
  *(int *)(save + 0x28b54) = 0;
  target_02098a98(save + 0x28b58);
  u8 *buffer = target_02002730(0x6000, 0);
  target_02006d1c(target_0219f920, 0, buffer, 0x6000);
  SaveRecord *copies[2];
  for (int i = 0; i < 2; ++i) {
    copies[i] = (SaveRecord *)(buffer + 0x3000 * i);
    if (!target_0202d2dc(save, copies[i]))
      copies[i] = 0;
  }
  SaveRecord *latest = 0;
  for (int i = 0; i < 2; ++i) {
    if (!latest || (copies[i] && (signed char)(copies[i]->sequence -
                                               latest->sequence) >= 0)) {
      latest = copies[i];
      *(int *)(save + 0x28b04) = i;
    }
  }
  if (latest) {
    dest->version = latest->version;
    dest->field_0004 = latest->field_0004;
    CopySaveField(dest->field_0008, latest->field_0008);
    dest->field_0010 = latest->field_0010;
    dest->sequence = latest->sequence;
    CopySaveField(dest->field_0018, latest->field_0018);
    dest->field_0020 = latest->field_0020;
    dest->field_0022 = latest->field_0022;
    dest->field_0024 = latest->field_0024;
    dest->saveDay = latest->saveDay;
    CopySaveField(dest->field_0028, latest->field_0028);
    CopySaveField(dest->field_003b, latest->field_003b);
    dest->field_0050 = latest->field_0050;
    dest->field_0054 = latest->field_0054;
    CopySaveField(dest->field_0056, latest->field_0056);
    CopySaveField(dest->field_005c, latest->field_005c);
    CopySaveField(dest->field_009c, latest->field_009c);
    CopySaveField(dest->field_00a8, latest->field_00a8);
    CopySaveField(dest->field_0300, latest->field_0300);
    dest->field_06b6 = latest->field_06b6;
    dest->field_06b7 = latest->field_06b7;
    dest->field_06b8 = latest->field_06b8;
    dest->field_06bc = latest->field_06bc;
    dest->field_06c8 = latest->field_06c8;
    CopySaveField(dest->field_06d4, latest->field_06d4);
    CopySaveField(dest->field_06e0, latest->field_06e0);
    CopySaveField(dest->field_0902, latest->field_0902);
    CopySaveField(dest->field_093e, latest->field_093e);
    CopySaveField(dest->field_0950, latest->field_0950);
    CopySaveField(dest->field_0a6d, latest->field_0a6d);
    CopySaveField(dest->field_0a8b, latest->field_0a8b);
    CopySaveField(dest->field_0a94, latest->field_0a94);
    CopySaveField(dest->field_0ab4, latest->field_0ab4);
    CopySaveField(dest->field_0b6a, latest->field_0b6a);
    CopySaveField(dest->field_0c1e, latest->field_0c1e);
    CopySaveField(dest->field_0cd4, latest->field_0cd4);
    CopySaveField(dest->field_0d88, latest->field_0d88);
    CopySaveField(dest->field_0e3e, latest->field_0e3e);
    CopySaveField(dest->field_0ef2, latest->field_0ef2);
    CopySaveField(dest->field_0fa8, latest->field_0fa8);
    CopySaveField(dest->field_105c, latest->field_105c);
    CopySaveField(dest->field_18e4, latest->field_18e4);
    CopySaveField(dest->field_2154, latest->field_2154);
    CopySaveField(dest->field_220a, latest->field_220a);
    CopySaveField(dest->field_22be, latest->field_22be);
    CopySaveField(dest->field_2374, latest->field_2374);
    CopySaveField(dest->field_2428, latest->field_2428);
    CopySaveField(dest->field_264a, latest->field_264a);
    CopySaveField(dest->field_2866, latest->field_2866);
    CopySaveField(dest->field_2a82, latest->field_2a82);
    CopySaveField(dest->field_2a98, latest->field_2a98);
    CopySaveField(dest->field_2b1c, latest->field_2b1c);
    dest->flags = latest->flags;
    dest->field_2b30 = latest->field_2b30;
    CopySaveField(dest->field_2b31, latest->field_2b31);
    CopySaveField(dest->field_2bb1, latest->field_2bb1);
    CopySaveField(dest->field_2c31, latest->field_2c31);
    dest->field_2cac = latest->field_2cac;
    dest->field_2cb0 = latest->field_2cb0;
    dest->field_2cbc = latest->field_2cbc;
    dest->field_2cc0 = latest->field_2cc0;
    dest->field_2cc4 = latest->field_2cc4;
    dest->field_2cc8 = latest->field_2cc8;
    dest->field_2ccc = latest->field_2ccc;
    dest->field_2cd0 = latest->field_2cd0;
    dest->field_2cd4 = latest->field_2cd4;
    dest->dayCount = latest->dayCount;
    dest->lastDay = latest->lastDay;
    CopySaveField(dest->field_2cdc, latest->field_2cdc);
    dest->selectedEntry = latest->selectedEntry;
    CopySaveField(dest->field_2d73, latest->field_2d73);
    CopySaveField(dest->field_2d78, latest->field_2d78);
    dest->itemsToday = latest->itemsToday;
    dest->field_2d7f = latest->field_2d7f;
    CopySaveField(dest->field_2d80, latest->field_2d80);
    save[0x28b28] = target_0202d37c() < dest->saveDay;
    int later = 0;
    if (!target_02028870(save) && target_0202d37c() > dest->saveDay)
      later = 1;
    save[0x28b29] = later;
  } else {
    *(int *)(save + 0x28b04) = 0;
    target_0202876c(save);
  }
  target_02095568(0, save + 0x3000, 0x10000);
  target_02095568(0, save + 0x13000, 0x10000);
  u16 day = target_0202d37c();
  if (!(dest->flags & 0x1000)) {
    dest->saveDay = day;
    dest->lastDay = day;
    save[0x28b28] = save[0x28b29] = 0;
  }
  if (dest->lastDay < day) {
    ++dest->dayCount;
    if (dest->dayCount > 99)
      dest->dayCount = 99;
    dest->itemsToday = 0;
  }
  dest->lastDay = day;
  target_0200274c(buffer);
  target_020060b8(target_020ca010, (dest->flags & 1) != 0);
  int selected = dest->selectedEntry;
  if (selected >= target_020c0df0[3])
    selected = 0;
  *(int *)(save + 0x28b48) = selected;
}