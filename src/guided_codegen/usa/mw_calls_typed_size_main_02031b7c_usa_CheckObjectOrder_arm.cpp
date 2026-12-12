/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckObjectOrder main_02031b7c_usa_CheckObjectOrder
#define GetMicrogameObjectSlotOrder target_02031618
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetMicrogameObjectSlotOrder(u8 *, int), CountActiveMicrogameObjects(u8 *);
}

extern "C" int CheckObjectOrder(u8 *game, int first,
                                                  int second) {
  int found = 0;
  for (int i = 0; i < CountActiveMicrogameObjects(game); i++) {
    if (first == GetMicrogameObjectSlotOrder(game, i))
      found = 1;
  }
  if (!found)
    return 1;
  for (int i = 0; i < CountActiveMicrogameObjects(game); i++) {
    if (first == GetMicrogameObjectSlotOrder(game, i))
      return 1;
    if (second == GetMicrogameObjectSlotOrder(game, i))
      return 0;
  }
  return 0;
}
