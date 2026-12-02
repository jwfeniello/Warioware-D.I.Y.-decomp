struct TimedEntry {
  int value;
  int duration;
};
extern "C" int ov026_021ebc74_usa_SelectTimedEntry(void *, int time,
                                                   const TimedEntry *entries,
                                                   int count, int restart) {
  int index = 0;
  for (;;) {
    const TimedEntry *entry = entries + index;
    time -= entry->duration;
    if (time <= 0)
      return entry->value;
    if (++index >= count)
      index = restart;
  }
}