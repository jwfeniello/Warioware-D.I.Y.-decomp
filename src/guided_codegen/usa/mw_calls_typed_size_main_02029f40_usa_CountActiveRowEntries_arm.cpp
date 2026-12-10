// Counts the rewards of one 18-reward row of a group that are obtained but
// not done.
#include "wwdiy/save.h"

extern "C" int main_02029f40_usa_CountActiveRowEntries(SaveRecord *save, int group,
                                                       int row) {
  int count = 0;
  for (int i = 0; i < 18; ++i) {
    u8 value = save->rewardOwned[group][row * 18 + i];
    if (value && value != 3)
      ++count;
  }
  return count;
}
