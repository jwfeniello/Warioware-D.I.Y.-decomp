typedef unsigned char u8;
struct Entry {
  signed char bank, index;
  unsigned short score;
  char text[44];
};
extern "C" {
void target_021eb97c(Entry *, Entry *);
}
extern "C" void target_020b68d0(void *, unsigned);

extern "C" void ov002_021eb87c_usa_RankMenuEntriesByScore(
    void *, Entry *entries, unsigned count, Entry *first, Entry *second,
    u8 *firstRanks, u8 *secondRanks) {
  if (!entries || !first || !second)
    return;
  int used[2];
  target_020b68d0(used, sizeof(used));
  Entry *lists[2] = {first, second};
  u8 *ranks[2] = {firstRanks, secondRanks};
  int last = 0;
  u8 rank = 1;
  for (int i = 0; i < count; i++) {
    Entry *e = entries + i;
    int bank = e->bank;
    int index = e->index;
    int score = e->score;
    if (score) {
      if (used[bank] < 10) {
        target_021eb97c(lists[bank] + used[bank], e);
        used[bank]++;
      }
      if (score != last) {
        rank = i + 1;
        last = score;
      }
      if (ranks[bank])
        ranks[bank][index] = rank;
    } else if (ranks[bank])
      ranks[bank][index] = 255;
  }
}
