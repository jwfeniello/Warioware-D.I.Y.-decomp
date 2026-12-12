/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSessionModeReady main_02022e04_usa_IsSessionModeReady
#define GetLastConnectionState target_0202324c
#define MemClearWrapper target_02020b8c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetLastConnectionState(u8 *);
void MemClearWrapper(int);
}

extern "C" int IsSessionModeReady(u8 *s) {
  int expected = 1;
  switch (*(int *)(s + 20)) {
  case 0:
    break;
  case 1:
    expected = 2;
    break;
  default:
    MemClearWrapper(0xc4e);
  }
  if (!s[0xf60] && *(int *)(s + 0xf20) == 3 && expected == GetLastConnectionState(s))
    return 1;
  return 0;
}
