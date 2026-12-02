extern "C" {
void target_02099820(int, unsigned);
int target_021e09b8(), target_021e09d4();
void target_021e0b80();
extern char target_00000000;
extern char target_00000001;
extern char target_00000002;
extern char target_00000003;
extern char target_00000004;
extern char target_00000005;
extern char target_00000006;
extern char target_00000007;
extern char target_00000008;
extern char target_00000009;
extern char target_0000000a;
extern char target_0000000b;
extern char target_0000000c;
extern char target_0000000d;
extern char target_0000000e;
extern char target_0000000f;
extern char target_00000010;
extern char target_00000011;
extern char target_00000012;
extern char target_00000013;
extern char target_00000014;
extern char target_00000015;
extern char target_00000016;
extern char target_00000017;
extern char target_00000018;
extern char target_00000019;
extern char target_0000001a;
extern char target_0000001b;
extern char target_0000001c;
extern char target_0000001d;
extern char target_0000001e;
}

extern "C" void main_0202740c_usa_UnloadSceneOverlays(void *, unsigned scene) {
  switch (scene) {
  case 1:
    target_02099820(0, (unsigned)&target_00000000);
    break;
  case 2:
    target_02099820(0, (unsigned)&target_00000001);
    break;
  case 3:
    target_02099820(0, (unsigned)&target_00000008);
    break;
  case 4:
    target_02099820(0, (unsigned)&target_00000002);
    target_02099820(0, (unsigned)&target_0000001d);
    break;
  case 5:
    target_02099820(0, (unsigned)&target_00000003);
    break;
  case 6:
    target_02099820(0, (unsigned)&target_00000004);
    break;
  case 7: {
    int keep = target_021e09b8();
    int loaded = target_021e09d4();
    if (keep)
      target_021e0b80();
    if (loaded)
      target_02099820(0, (unsigned)&target_00000005);
    if (!keep)
      target_02099820(0, (unsigned)&target_0000001e);
  } break;
  case 9:
    target_02099820(0, (unsigned)&target_00000006);
    break;
  case 10:
    target_02099820(0, (unsigned)&target_0000000c);
    break;
  case 11:
    target_02099820(0, (unsigned)&target_00000011);
    break;
  case 12:
    target_02099820(0, (unsigned)&target_00000012);
    break;
  case 13:
    target_02099820(0, (unsigned)&target_00000013);
    break;
  case 14:
    target_02099820(0, (unsigned)&target_00000011);
    break;
  case 15:
    target_02099820(0, (unsigned)&target_0000000f);
    break;
  case 16:
    target_02099820(0, (unsigned)&target_0000000d);
    break;
  case 17:
    target_02099820(0, (unsigned)&target_00000012);
    break;
  case 18:
    target_02099820(0, (unsigned)&target_0000000e);
    break;
  case 20:
    target_02099820(0, (unsigned)&target_00000014);
    target_02099820(0, (unsigned)&target_00000015);
    break;
  case 21:
    target_02099820(0, (unsigned)&target_00000014);
    target_02099820(0, (unsigned)&target_00000016);
    break;
  case 22:
    target_02099820(0, (unsigned)&target_00000014);
    target_02099820(0, (unsigned)&target_00000017);
    break;
  case 23:
    target_02099820(0, (unsigned)&target_00000014);
    target_02099820(0, (unsigned)&target_00000018);
    break;
  case 24:
    target_02099820(0, (unsigned)&target_00000014);
    target_02099820(0, (unsigned)&target_00000019);
    break;
  case 19:
    target_02099820(0, (unsigned)&target_00000014);
    target_02099820(0, (unsigned)&target_0000001a);
    break;
  case 25:
    target_02099820(0, (unsigned)&target_0000001b);
    break;
  case 26:
    target_02099820(0, (unsigned)&target_00000007);
    break;
  case 27:
    target_02099820(0, (unsigned)&target_0000001c);
    break;
  case 28:
    target_02099820(0, (unsigned)&target_00000010);
    target_02099820(0, (unsigned)&target_0000001d);
    break;
  case 30:
    target_02099820(0, (unsigned)&target_00000009);
    break;
  case 31:
    target_02099820(0, (unsigned)&target_0000000a);
    break;
  case 32:
    target_02099820(0, (unsigned)&target_0000000b);
    break;
  }
}
