/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeUoreSettings ov005_021e0bbc_usa_InitializeUoreSettings
#define AllocateSceneMemory target_02027ae0
#define FreeSceneMemory target_02027b5c
#define SetTransferConfigName target_02020c24
/* NAMES END */
typedef int (*Callback)(int);
struct Config {
  Callback begin, end;
  int param, mode, limit, reserved, gameCode, size, a, b;
  char pad[0x34];
  short enabled, period;
  int x, y, flags;
  char state;
};
extern "C" {
int AllocateSceneMemory(int), FreeSceneMemory(int);
extern const int target_020b7b48, target_020b7b4c, target_020b7b50,
    target_020b7b54, target_020b7b58;
void SetTransferConfigName(Config *, int);
}

extern "C" void InitializeUoreSettings(Config *c) {
  c->begin = AllocateSceneMemory;
  c->end = FreeSceneMemory;
  c->param = 19;
  c->mode = 1;
  c->limit = 50;
  c->gameCode = 0x554f5245;
  c->size = 0x2c68;
  c->a = target_020b7b48;
  c->b = target_020b7b4c;
  SetTransferConfigName(c, target_020b7b50);
  c->enabled = 1;
  c->period = 20;
  c->x = target_020b7b54;
  c->y = target_020b7b58;
  c->flags = 0x802;
  c->state = 0;
}
