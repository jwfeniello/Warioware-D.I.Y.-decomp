/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RebuildObjectOrder main_0202e804_usa_RebuildObjectOrder
#define CountActiveMicrogameObjects target_020313b4
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define MemClear target_020b68d0
/* NAMES END */
typedef signed char s8;
extern "C" {
int CountActiveMicrogameObjects(s8 *), IsObjectSlotUsed(s8 *, int),
    IsObjectRuleSlotUsed(s8 *, int, int);
}
extern "C" void MemClear(s8 *, int);

extern "C" int RebuildObjectOrder(s8 *game) {
  s8 old[15];
  MemClear(old, 15);
  int i, priority, object, count;
  for (i = 0; i < 15; i++)
    old[i] = game[0xe5f6 + i];
  for (i = 0; i < 15; i++)
    game[0xe606 + i] = 0;
  for (i = 0; i < CountActiveMicrogameObjects(game); i++)
    game[0xe606 + game[0xe5f6 + i]] = i;
  for (i = 0; i < 15; i++)
    game[0xe5f6 + i] = 0;
  priority = 0;
  count = 0;
  for (; priority < 15; priority++)
    for (object = 0; object < 15; object++) {
      if (IsObjectSlotUsed(game, object) && IsObjectRuleSlotUsed(game, object, 0) &&
          priority == game[0xe606 + object])
        game[0xe5f6 + count++] = object;
    }
  for (i = 0; i < CountActiveMicrogameObjects(game); i++)
    if (old[i] != game[0xe5f6 + i])
      return 0;
  return 1;
}
