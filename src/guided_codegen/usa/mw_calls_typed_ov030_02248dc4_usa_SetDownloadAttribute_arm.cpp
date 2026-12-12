/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDownloadAttribute ov030_02248dc4_usa_SetDownloadAttribute
/* NAMES END */
struct Node {
  Node *prev, *next;
  char *key, *value;
  int flags, size;
};
typedef void *(*Alloc)(int, int);
extern "C" {
extern Alloc target_02255854, target_022566a0;
extern int target_02255850, target_022566b0, target_022568b0[],
    target_022568c0[];
extern char *target_022566bc[];
extern char target_02252630[], target_0225264c[], target_02252674[],
    target_022526a4[];
int target_02248c08(char *, char *);
int target_0224a708(char *), target_02248fb0(int),
    target_02248fcc(char *, char *, int);
void target_0224b108(int, char *, ...);
int target_0205a414(int), target_0207682c(int, int *),
    target_0224bb54(int, int), target_0224bbac(int, int),
    target_02076870(int, int);
}
extern "C" int SetDownloadAttribute(int index, char *text) {
  if (*text) {
    if (target_0224a708(text) > 10) {
      target_022566b0 = 7;
      return 0;
    }
    int len = target_0224a708(text);
    if (len > 10) {
      target_022566b0 = 7;
      return 0;
    }
    char *p = (char *)target_022566a0(target_02248fb0(len) + 1, 4);
    target_022566bc[index] = p;
    if (!p) {
      target_022566b0 = 1;
      return 0;
    }
    int size = target_02248fcc(p, text, len);
    target_022566bc[index][size] = 0;
  }
  return 1;
}
