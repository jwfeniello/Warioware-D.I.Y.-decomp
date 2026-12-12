/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AppendIndexedBlock main_02018a20_usa_AppendIndexedBlock
#define MemCopyWrapper target_0201856c
#define GetIndexedBlockAddress target_02018a0c
#define ClampBlockSizeA target_020189dc
#define SetBlockSizeClamped target_02018b30
#define MemCopyAsm target_020956d8
#define ClampBlockSizeB target_02018d64
#define IsBlockReadComplete target_02018ba0
/* NAMES END */
typedef unsigned U;
typedef unsigned char u8;
struct Pool {
  U pad[2], size, limit, block, count, multiplier, capacity, gap[4], ready,
      gap1;
  u8 *out;
  U outSize, gap2;
  u8 *data;
};
extern "C" {
void MemCopyWrapper(int);
U GetIndexedBlockAddress(Pool *), ClampBlockSizeA(Pool *, U),
    ClampBlockSizeB(Pool *, U);
void SetBlockSizeClamped(Pool *, U);
int IsBlockReadComplete(Pool *, U);
void MemCopyAsm(void *, void *, U);
}
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }

static inline const U &larger(const U &a, const U &b) { return a < b ? b : a; }
static inline const U &clampAvailable(const U &room, const U &block) {
  return block < room ? block : room;
}

extern "C" int AppendIndexedBlock(Pool *s, u8 *data, U size) {
  if (s->count >= s->capacity)
    MemCopyWrapper(689);
  U offset = ClampBlockSizeA(s, GetIndexedBlockAddress(s));
  U amount = clampAvailable(s->size - offset, U(s->block));
  amount = smaller(size, amount);
  if (s->ready < 1)
    MemCopyWrapper(696);
  MemCopyAsm(s->data + offset, data, amount);
  ++s->count;
  SetBlockSizeClamped(s,
                  larger(ClampBlockSizeA(s, GetIndexedBlockAddress(s)), U(s->limit)));
  return s->count - 1;
}
