/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMappedState main_02023c64_usa_GetMappedState
#define MemClearWrapper target_02020b8c
/* NAMES END */
struct Lookup {
  int values[12];
};
extern "C" {
extern Lookup target_020b7a0c;
void MemClearWrapper(int);
}

extern "C" int GetMappedState(char *s) {
  switch (*(int *)(s + 0xf9c)) {
  case 1: {
    Lookup table = target_020b7a0c;
    int i = *(int *)(s + 0xfac) - 1;
    if (i < 0 || (unsigned)i >= 12)
      MemClearWrapper(4739);
    return table.values[i];
  }
  case 2:
    return 2;
  case 3:
    return 0;
  default:
    MemClearWrapper(4753);
    return 0;
  }
}
