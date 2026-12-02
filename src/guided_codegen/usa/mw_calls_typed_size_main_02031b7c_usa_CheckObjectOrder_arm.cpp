typedef unsigned char u8;
extern "C" {
int target_02031618(u8 *, int), target_020313b4(u8 *);
}

extern "C" int main_02031b7c_usa_CheckObjectOrder(u8 *game, int first,
                                                  int second) {
  int found = 0;
  for (int i = 0; i < target_020313b4(game); i++) {
    if (first == target_02031618(game, i))
      found = 1;
  }
  if (!found)
    return 1;
  for (int i = 0; i < target_020313b4(game); i++) {
    if (first == target_02031618(game, i))
      return 1;
    if (second == target_02031618(game, i))
      return 0;
  }
  return 0;
}
