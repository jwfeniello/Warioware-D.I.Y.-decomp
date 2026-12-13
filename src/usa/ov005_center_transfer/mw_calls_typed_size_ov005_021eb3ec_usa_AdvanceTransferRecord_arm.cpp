/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceTransferRecord ov005_021eb3ec_usa_AdvanceTransferRecord
#define ClearTransferRecordSlots target_021f0c44
#define MatchTransferRecordFormatDefault target_022014c8
/* NAMES END */
typedef unsigned char u8;
class Scene;
typedef void (Scene::*Callback)();
extern "C" {
extern Callback target_02204fa0[];
extern u8 *target_021a2b90;
void ClearTransferRecordSlots(u8 *);
int MatchTransferRecordFormatDefault(u8 *, u8 *);
}

extern "C" void AdvanceTransferRecord(u8 *s) {
  int index = *(int *)(target_021a2b90 + 0xf94);
  if (index < *(int *)(target_021a2b90 + 0x1738)) {
    if (!MatchTransferRecordFormatDefault(s, (target_021a2b90 + 0x189c) + index * 221)) {
      ClearTransferRecordSlots(s);
    } else {
      ++*(int *)(target_021a2b90 + 0xf94);
      if (*(int *)(target_021a2b90 + 0xf94) <
          *(int *)(target_021a2b90 + 0x1738)) {
        *(Callback *)(s + 0x2588) = target_02204fa0[365];
        return;
      }
    }
  }
  *(int *)(target_021a2b90 + 0xf94) = 0;
  *(Callback *)(s + 0x2588) = target_02204fa0[364];
}
