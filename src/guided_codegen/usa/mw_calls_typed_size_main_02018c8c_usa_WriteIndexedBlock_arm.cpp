/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteIndexedBlock main_02018c8c_usa_WriteIndexedBlock
#define MemCopyWrapper target_0201856c
#define ClampBlockSizeB target_02018d64
#define GetIndexedBlockAddress target_02018a0c
#define SetBlockSizeClamped target_02018b30
#define IsBlockReadComplete target_02018ba0
#define MemCopyAsm target_020956d8
#define ClampBlockSizeA target_020189dc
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

extern "C" void WriteIndexedBlock(Pool *s, u8 *data, U size,
                                                    U id) {
  if (IsBlockReadComplete(s, id)) {
    U index = ClampBlockSizeB(s, s->capacity * s->multiplier + id);
    U count = smaller(s->outSize - index, size);
    if (!count)
      MemCopyWrapper(829);
    MemCopyAsm(data, s->out + index, count);
    if (s->count >= s->capacity)
      MemCopyWrapper(834);
    ++s->count;
    SetBlockSizeClamped(s, ClampBlockSizeB(s, GetIndexedBlockAddress(s)));
  }
}
