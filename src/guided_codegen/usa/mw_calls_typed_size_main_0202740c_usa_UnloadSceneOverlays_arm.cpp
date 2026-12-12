/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnloadSceneOverlays main_0202740c_usa_UnloadSceneOverlays
#define FS_UnloadOverlay target_02099820
#define IsModeNot3 target_021e09b8
#define IsModeNot2 target_021e09d4
#define UnloadTransferOverlay target_021e0b80
/* NAMES END */
extern "C" {
void FS_UnloadOverlay(int, unsigned);
int IsModeNot3(), IsModeNot2();
void UnloadTransferOverlay();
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

extern "C" void UnloadSceneOverlays(void *, unsigned scene) {
  switch (scene) {
  case 1:
    FS_UnloadOverlay(0, (unsigned)&target_00000000);
    break;
  case 2:
    FS_UnloadOverlay(0, (unsigned)&target_00000001);
    break;
  case 3:
    FS_UnloadOverlay(0, (unsigned)&target_00000008);
    break;
  case 4:
    FS_UnloadOverlay(0, (unsigned)&target_00000002);
    FS_UnloadOverlay(0, (unsigned)&target_0000001d);
    break;
  case 5:
    FS_UnloadOverlay(0, (unsigned)&target_00000003);
    break;
  case 6:
    FS_UnloadOverlay(0, (unsigned)&target_00000004);
    break;
  case 7: {
    int keep = IsModeNot3();
    int loaded = IsModeNot2();
    if (keep)
      UnloadTransferOverlay();
    if (loaded)
      FS_UnloadOverlay(0, (unsigned)&target_00000005);
    if (!keep)
      FS_UnloadOverlay(0, (unsigned)&target_0000001e);
  } break;
  case 9:
    FS_UnloadOverlay(0, (unsigned)&target_00000006);
    break;
  case 10:
    FS_UnloadOverlay(0, (unsigned)&target_0000000c);
    break;
  case 11:
    FS_UnloadOverlay(0, (unsigned)&target_00000011);
    break;
  case 12:
    FS_UnloadOverlay(0, (unsigned)&target_00000012);
    break;
  case 13:
    FS_UnloadOverlay(0, (unsigned)&target_00000013);
    break;
  case 14:
    FS_UnloadOverlay(0, (unsigned)&target_00000011);
    break;
  case 15:
    FS_UnloadOverlay(0, (unsigned)&target_0000000f);
    break;
  case 16:
    FS_UnloadOverlay(0, (unsigned)&target_0000000d);
    break;
  case 17:
    FS_UnloadOverlay(0, (unsigned)&target_00000012);
    break;
  case 18:
    FS_UnloadOverlay(0, (unsigned)&target_0000000e);
    break;
  case 20:
    FS_UnloadOverlay(0, (unsigned)&target_00000014);
    FS_UnloadOverlay(0, (unsigned)&target_00000015);
    break;
  case 21:
    FS_UnloadOverlay(0, (unsigned)&target_00000014);
    FS_UnloadOverlay(0, (unsigned)&target_00000016);
    break;
  case 22:
    FS_UnloadOverlay(0, (unsigned)&target_00000014);
    FS_UnloadOverlay(0, (unsigned)&target_00000017);
    break;
  case 23:
    FS_UnloadOverlay(0, (unsigned)&target_00000014);
    FS_UnloadOverlay(0, (unsigned)&target_00000018);
    break;
  case 24:
    FS_UnloadOverlay(0, (unsigned)&target_00000014);
    FS_UnloadOverlay(0, (unsigned)&target_00000019);
    break;
  case 19:
    FS_UnloadOverlay(0, (unsigned)&target_00000014);
    FS_UnloadOverlay(0, (unsigned)&target_0000001a);
    break;
  case 25:
    FS_UnloadOverlay(0, (unsigned)&target_0000001b);
    break;
  case 26:
    FS_UnloadOverlay(0, (unsigned)&target_00000007);
    break;
  case 27:
    FS_UnloadOverlay(0, (unsigned)&target_0000001c);
    break;
  case 28:
    FS_UnloadOverlay(0, (unsigned)&target_00000010);
    FS_UnloadOverlay(0, (unsigned)&target_0000001d);
    break;
  case 30:
    FS_UnloadOverlay(0, (unsigned)&target_00000009);
    break;
  case 31:
    FS_UnloadOverlay(0, (unsigned)&target_0000000a);
    break;
  case 32:
    FS_UnloadOverlay(0, (unsigned)&target_0000000b);
    break;
  }
}
