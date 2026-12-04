typedef unsigned char u8;
struct Record {
  int fields[3];
};
extern "C" {
int target_020249b4(int);
int target_02024aec(void *, Record *, int);
}

extern "C" int main_02022044_usa_FindWorkerRecordIndex(u8 *state, int key) {
  if (!target_020249b4(key))
    return -1;
  if (target_02024aec(*(void **)(state + 0x31c0), *(Record **)(state + 0x90),
                      key))
    return -1;
  for (int i = 0; i < *(int *)(state + 0x8c); ++i)
    if (target_02024aec(*(void **)(state + 0x31c0),
                        *(Record **)(state + 0x31cc) + i, key))
      return i;
  return -1;
}
