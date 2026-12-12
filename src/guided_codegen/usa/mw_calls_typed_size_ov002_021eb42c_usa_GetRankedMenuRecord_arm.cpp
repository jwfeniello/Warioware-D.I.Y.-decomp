/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRankedMenuRecord ov002_021eb42c_usa_GetRankedMenuRecord
#define GetRankedRecordValue2E315 target_021eb57c
#define GetRankedRecordValue2DD75 target_021eb5b0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetRankedRecordValue2E315(u8 *, int, int), GetRankedRecordValue2DD75(u8 *, int, int);
}

extern "C" unsigned char *GetRankedMenuRecord(u8 *scene,
                                                                 int mode,
                                                                 int group,
                                                                 int rank) {
  if (rank < 0 || rank >= 10)
    return 0;
  switch (mode) {
  case 0:
  default: {
    int b;
    int a;
    int i;
    a = b = 0;
    for (i = 0; i <= rank; i++) {
      if (GetRankedRecordValue2E315(scene, group, a) > GetRankedRecordValue2DD75(scene, group, b)) {
        if (i == rank)
          return scene + 0x2e314 + group * 480 + a * 48;
        a++;
      } else {
        if (i == rank)
          return scene + 0x2dd74 + group * 480 + b * 48;
        b++;
      }
    }
    break;
  }
  case 1:
    return scene + 0x2e314 + group * 480 + rank * 48;
  case 2:
    return scene + 0x2dd74 + group * 480 + rank * 48;
  }
  return 0;
}
