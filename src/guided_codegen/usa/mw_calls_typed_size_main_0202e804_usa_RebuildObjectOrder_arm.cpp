typedef signed char s8;
extern "C" {
int target_020313b4(s8 *), target_02030964(s8 *, int),
    target_02030a34(s8 *, int, int);
}
extern "C" void target_020b68d0(s8 *, int);

extern "C" int main_0202e804_usa_RebuildObjectOrder(s8 *game) {
  s8 old[15];
  target_020b68d0(old, 15);
  int i, priority, object, count;
  for (i = 0; i < 15; i++)
    old[i] = game[0xe5f6 + i];
  for (i = 0; i < 15; i++)
    game[0xe606 + i] = 0;
  for (i = 0; i < target_020313b4(game); i++)
    game[0xe606 + game[0xe5f6 + i]] = i;
  for (i = 0; i < 15; i++)
    game[0xe5f6 + i] = 0;
  priority = 0;
  count = 0;
  for (; priority < 15; priority++)
    for (object = 0; object < 15; object++) {
      if (target_02030964(game, object) && target_02030a34(game, object, 0) &&
          priority == game[0xe606 + object])
        game[0xe5f6 + count++] = object;
    }
  for (i = 0; i < target_020313b4(game); i++)
    if (old[i] != game[0xe5f6 + i])
      return 0;
  return 1;
}
