/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSameFriend main_02024aec_usa_AreEntriesEquivalent
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* ov030, probably NitroDWC: 0x022457a4 DWC_IsEqualFriendData, 0x0224560c
 * DWC_GetFriendKey, 0x02245634 DWC_GetGsProfileId(userData, friend). */
extern "C" {
void TransferAssertFailed(int);
int target_022457a4(TransferFriend *, TransferFriend *);
unsigned long long target_0224560c(TransferFriend *);
int target_02245634(TransferUserData *, TransferFriend *);
}

/* Whether two friend records name the same player: equal records, the
 * same non-zero friend key, or the same positive GameSpy profile ID. */
extern "C" int IsSameFriend(TransferUserData *userData, TransferFriend *a,
                                    TransferFriend *b) {
  if (!a)
    TransferAssertFailed(6222);
  if (!b)
    TransferAssertFailed(6223);
  if (target_022457a4(a, b))
    return 1;
  unsigned long long keyA = target_0224560c(a), keyB = target_0224560c(b);
  if (keyA && keyA == keyB)
    return 1;
  int profileA = target_02245634(userData, a);
  int profileB = target_02245634(userData, b);
  if (profileA > 0 && profileB > 0 && profileA == profileB)
    return 1;
  return 0;
}
