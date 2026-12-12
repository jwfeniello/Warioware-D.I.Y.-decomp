/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenNamedNetworkTransfer ov030_0224ad2c_usa_OpenNamedNetworkTransfer
#define GameDatabasePostCallback target_0224b5dc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern void *target_022568b0;
extern int target_022568c0[];
extern char target_02252384[], target_022523a4[];
void target_0224b70c(), target_0224b108(int, char *, ...), target_0224bc04(int);
int target_0224b160(int *), target_02076704(void *, int, u8 *),
    target_0224b920(int, int),
    target_02222b50(u8 *, u8 *, int, int, void (*)(), int);
}

extern "C" {
int target_02076770(void *, u8 *),
    target_0205a488(int, char *, int, int, char *, int),
    target_022228dc(u8 *, int *, void (*)(), int);
void GameDatabasePostCallback(), target_022228b8(int *);
extern char target_022523c4[], target_022523e4[], target_02252400[],
    target_02252408[], target_0225242c[];
}

extern "C" int
OpenNamedNetworkTransfer(int x, int y, char *name, int tag) {
  int result;
  u8 tmp[128];
  if (target_0224b160(&result))
    return result;
  int *const state = target_022568c0;
  state[2] = tag;
  if (!target_02076770(target_022568b0, tmp)) {
    target_0224b108(547, target_022523c4);
    return target_0224b920(6, 14);
  }
  target_022228b8(state);
  if (!state[0]) {
    target_0224b108(553, target_022523e4);
    return 21;
  }
  if (!target_0205a488(state[0], name ? name : target_02252400, x, y,
                       name ? name : target_02252400, 0)) {
    target_0224b108(564, target_02252408);
    return target_0224b920(6, 2);
  }
  int handle = target_022228dc(tmp, state, GameDatabasePostCallback, 0);
  state[1] = handle;
  if (handle < 0) {
    target_0224b108(571, target_0225242c, handle);
    return 21;
  }
  target_0224bc04(6);
  return 0;
}
