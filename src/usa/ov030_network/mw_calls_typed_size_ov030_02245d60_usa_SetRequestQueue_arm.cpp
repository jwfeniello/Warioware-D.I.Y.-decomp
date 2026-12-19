/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRequestQueue ov030_02245d60_usa_SetRequestQueue
#define SetRequestQueue_bss_02255868 target_02255868
#define str_HTTPSTATUSCODE_02251ee8 target_02251ee8
#define GetHeaderValue target_02246db0
#define NHTTPi_loadFromHdrRecvBuf target_02246354
#define FindNextHeaderLine target_02246144
#define CompareHeaderToken target_02246284
#define NHTTPi_skipSpaceHdrRecvBuf target_02246214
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
int GetHeaderValue(Response *, char *, int *);
void NHTTPi_loadFromHdrRecvBuf(Response *, char *, int, int);
int target_0224720c(char *, char *);
int FindNextHeaderLine(Response *, int, int, int *);
int CompareHeaderToken(Response *, int, int, char *, int);
int NHTTPi_skipSpaceHdrRecvBuf(Response *, int, int);
}
extern "C" int SetRequestQueue(void *req) {
  int result = -1;
  Node *node = (Node *)target_02255854(sizeof(Node), 4);
  if (node) {
    Node *tail = (*(Node *volatile *)&target_0225586c);
    if (!tail) {
      node->prev = node;
      node->next = node;
      (*(Node *volatile *)&target_0225586c) = node;
    } else {
      node->prev = tail->prev;
      node->next = (*(Node *volatile *)&target_0225586c);
      (*(Node *volatile *)&target_0225586c)->prev->next = node;
      (*(Node *volatile *)&target_0225586c)->prev = node;
    }
    int id = (*(volatile int *)&SetRequestQueue_bss_02255868);
    (*(volatile int *)&SetRequestQueue_bss_02255868) =
        (*(volatile int *)&SetRequestQueue_bss_02255868) + 1;
    node->id = id;
    node->req = req;
    node->state = -1;
    result = node->id;
    if ((*(volatile int *)&SetRequestQueue_bss_02255868) < 0)
      (*(volatile int *)&SetRequestQueue_bss_02255868) = 0;
  }
  return result;
}
