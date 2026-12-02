struct Pair {
  int first, second;
};
struct MapEntry {
  int x, y;
  Pair value;
};
struct Map {
  MapEntry entries[4];
};
extern "C" {
extern Map target_020b7a3c;
extern Pair target_020bfc00;
}

extern "C" Pair main_02023050_usa_LookupMappedPair(void *, int x, int y) {
  Map map = target_020b7a3c;
  for (unsigned i = 0; i < 4; ++i) {
    if (x == map.entries[i].x && y == map.entries[i].y) {
      return map.entries[i].value;
    }
  }
  return target_020bfc00;
}
