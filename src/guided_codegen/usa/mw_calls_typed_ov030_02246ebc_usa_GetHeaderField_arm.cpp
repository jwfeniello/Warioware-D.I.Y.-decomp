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
extern "C" int ov030_02246ebc_usa_GetHeaderField(Response *rsp, char *key,
                                                 char **out) {
  if (!rsp->ready)
    return -1;
  if (rsp->field) {
    target_02255858(rsp->field);
    rsp->field = 0;
  }
  int offset;
  int len = target_02246db0(rsp, key, &offset);
  if (len >= 0) {
    rsp->field = target_02255854(len + 1, 4);
    rsp->field[len] = 0;
    target_02246354(rsp, rsp->field, offset, len);
    *out = rsp->field;
    return len;
  }
  if (target_0224720c(target_02251ee8, key))
    return -1;
  rsp->field = target_02255854(4, 4);
  rsp->field[3] = 0;
  target_02246354(rsp, rsp->field, 9, 3);
  *out = rsp->field;
  return 3;
}
