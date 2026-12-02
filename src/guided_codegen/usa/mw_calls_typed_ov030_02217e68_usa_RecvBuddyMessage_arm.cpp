typedef unsigned char u8;
extern "C" {
extern char target_02250824[], target_0225082c[];
extern u8 *target_02252874;
unsigned target_020ab40c(const char *);
int target_020a8d1c(const char *, const char *, unsigned);
char *target_020ab6b8(char *, int);
char *target_020ab4f0(char *, const char *, unsigned);
long target_020acf44(char *, char **, int);
void target_0221be18(void *, int, char *);
}
extern "C" void ov030_02217e68_usa_RecvBuddyMessage(void *conn, u8 *msg) {
  char version[12] = {0};
  char *p = *(char **)(msg + 8);
  if (target_020a8d1c(p, target_02250824, target_020ab40c(target_02250824)))
    return;
  p += target_020ab40c(target_02250824);
  unsigned n = target_020ab6b8(p, 'v') - p;
  target_020ab4f0(version, p, n);
  if (n > 10)
    return;
  if (target_020acf44(version, 0, 10) != 3)
    return;
  p += n + 1;
  if (target_020a8d1c(p, target_0225082c, target_020ab40c(target_0225082c)))
    return;
  int state = *(int *)(target_02252874 + 0x24);
  if (state != 5 &&
      (state != 6 || (*(volatile u8 *)(target_02252874 + 0x38d) != 2 &&
                      *(volatile u8 *)(target_02252874 + 0x38d) != 3)))
    return;
  target_0221be18(conn, *(int *)msg, p + target_020ab40c(target_0225082c));
}
