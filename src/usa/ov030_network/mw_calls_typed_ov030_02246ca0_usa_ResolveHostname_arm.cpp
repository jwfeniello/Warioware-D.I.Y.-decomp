/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResolveHostname ov030_02246ca0_usa_ResolveHostname
/* NAMES END */
typedef unsigned char u8;
struct Powers {
  unsigned value[9];
};
extern "C" {
int target_0207ac6c(char *, unsigned *);
unsigned target_0207a228(char *);
extern Powers target_0224f09c;
}
extern "C" unsigned ResolveHostname(u8 *req) {
  char *url = *(char **)(req + 0x24);
  int end = *(int *)(req + 12);
  char old = url[end];
  url[end] = 0;
  char *base = *(char **)(req + 0x24);
  int skip = *(int *)(req + 8) ? 8 : 7;
  unsigned addr, out;
  if (target_0207ac6c(base + skip, &out))
    addr = out;
  else {
    unsigned n = target_0207a228(base + skip);
    if (!n)
      return 0;
    addr = ((n >> 24) & 255) | ((n >> 8) & 0xff00) | ((n << 8) & 0xff0000) |
           ((n << 24) & 0xff000000);
  }
  (*(char **)(req + 0x24))[*(int *)(req + 12)] = old;
  return addr;
}
