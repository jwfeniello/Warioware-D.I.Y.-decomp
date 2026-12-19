/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetHeaderValue ov030_02246db0_usa_GetHeaderValue
#define FindNextHeaderLine target_02246144
#define CompareHeaderToken target_02246284
#define NHTTPi_skipSpaceHdrRecvBuf target_02246214
#define SetRequestQueue_bss_02255868 target_02255868
#define str_HTTPSTATUSCODE_02251ee8 target_02251ee8
#define NHTTPi_loadFromHdrRecvBuf target_02246354
/* NAMES END */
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
extern int SetRequestQueue_bss_02255868;
extern char str_HTTPSTATUSCODE_02251ee8[];
int target_02246db0(Response *, char *, int *);
void NHTTPi_loadFromHdrRecvBuf(Response *, char *, int, int);
int target_0224720c(char *, char *);
int FindNextHeaderLine(Response *, int, int, int *);
int CompareHeaderToken(Response *, int, int, char *, int);
int NHTTPi_skipSpaceHdrRecvBuf(Response *, int, int);
}
extern "C" int GetHeaderValue(Response *rsp, char *key,
                                                 int *out) {
  int split;
  int pos = FindNextHeaderLine(rsp, 12, rsp->size, &split);
  while (pos > 0) {
    int next = FindNextHeaderLine(rsp, pos, rsp->size, &split);
    if (split > 0 && !CompareHeaderToken(rsp, pos, split, key, 0)) {
      if (split + 1 < *(volatile int *)&rsp->size) {
        int end = FindNextHeaderLine(rsp, split + 1, rsp->size, 0);
        if (end <= 0)
          end = rsp->size;
        else if (end < 2)
          return -1;
        else
          end -= 2;
        int start = NHTTPi_skipSpaceHdrRecvBuf(rsp, split + 1, end);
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
