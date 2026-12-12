/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSendBufferSize main_0201d454_usa_GetSendBufferSize
/* NAMES END */
typedef unsigned U;
struct Config {
  char pad[36];
  unsigned char groups, rest[3];
  U block, receive, send;
};
extern "C" {
extern Config *target_021a2b34;
extern U target_020c090c[], target_020c0918, target_020c0920;
}

extern "C" int GetSendBufferSize(void *) {
  Config *cfg = target_021a2b34;
  U size = 0;
  size += 2;
  if (cfg->block)
    size += cfg->block * (cfg->groups + 1);
  U configured = cfg->send;
  size += *(target_020c090c[5] < configured ? &configured : &target_020c0920);
  return size;
}
