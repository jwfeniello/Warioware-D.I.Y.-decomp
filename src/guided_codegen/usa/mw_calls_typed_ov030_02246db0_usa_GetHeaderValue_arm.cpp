typedef unsigned char u8;
struct Response {
  int size, reserved, ready, pad[2];
  char *field;
};
typedef char *(*Allocator)(int, int);
typedef void (*Deallocator)(void *);
struct Node {
  Node *prev, *next;
  int id;
  void *req;
  int state;
};
extern "C" {
extern Deallocator target_02255858;
extern Allocator target_02255854;
extern Node *target_0225586c;
extern int target_02255868;
extern char target_02251ee8[];
int target_02246db0(Response *, char *, int *);
void target_02246354(Response *, char *, int, int);
int target_0224720c(char *, char *);
int target_02246144(Response *, int, int, int *);
int target_02246284(Response *, int, int, char *, int);
int target_02246214(Response *, int, int);
}
extern "C" int ov030_02246db0_usa_GetHeaderValue(Response *rsp, char *key,
                                                 int *out) {
  int split;
  int pos = target_02246144(rsp, 12, rsp->size, &split);
  while (pos > 0) {
    int next = target_02246144(rsp, pos, rsp->size, &split);
    if (split > 0 && !target_02246284(rsp, pos, split, key, 0)) {
      if (split + 1 < *(volatile int *)&rsp->size) {
        int end = target_02246144(rsp, split + 1, rsp->size, 0);
        if (end <= 0)
          end = rsp->size;
        else if (end < 2)
          return -1;
        else
          end -= 2;
        int start = target_02246214(rsp, split + 1, end);
        if (start < 0)
          start = end;
        *out = start;
        return end - start;
      } else
        return 0;
    }
    pos = next;
  }
  return -1;
}
