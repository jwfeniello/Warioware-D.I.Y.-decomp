/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveBuffer ov030_02247358_usa_SaveBuffer
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void target_0224606c(void *, int, int *, int *);
int target_022460c8(void *, int *, int *);
extern u8 target_02256294[];
void target_022472a0(u8 *, u8 *, int);
int target_022471a4(int *, void *, u8 *, int, int);
}
extern "C" int SaveBuffer(int *request, void *connection,
                                             int *used, u8 *data, int size) {
  int left = size;
  while (left > 0) {
    if (request[1])
      return -1;
    int n = 1024 - *used;
    if (left <= n)
      n = left;
    target_022472a0(target_02256294 + *used, data, n);
    *used += n;
    data += n;
    left -= n;
    if (*used == 1024) {
      int sent = target_022471a4(request, connection, target_02256294, 1024, 0);
      if (sent <= 0)
        return sent;
      *used -= sent;
    }
  }
  return size;
}
