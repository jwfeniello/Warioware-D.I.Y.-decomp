/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindWorkerRecordIndex main_02022044_usa_FindWorkerRecordIndex
#define AreEntriesEquivalent target_02024aec
#define GetNetworkStatusFlags target_020249b4
/* NAMES END */
typedef unsigned char u8;
struct Record {
  int fields[3];
};
extern "C" {
int GetNetworkStatusFlags(int);
int AreEntriesEquivalent(void *, Record *, int);
}

extern "C" int FindWorkerRecordIndex(u8 *state, int key) {
  if (!GetNetworkStatusFlags(key))
    return -1;
  if (AreEntriesEquivalent(*(void **)(state + 0x31c0), *(Record **)(state + 0x90),
                      key))
    return -1;
  for (int i = 0; i < *(int *)(state + 0x8c); ++i)
    if (AreEntriesEquivalent(*(void **)(state + 0x31c0),
                        *(Record **)(state + 0x31cc) + i, key))
      return i;
  return -1;
}
