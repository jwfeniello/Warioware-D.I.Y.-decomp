/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocBlock ov030_022444e4_usa_AllocBlock
#define DWCi_LSTlInsert target_02244240
#define HaltForever target_02094ec0
#define DWCi_QUElPopBack target_02242908
#define DisableIrqMask target_0209284c
#define EnableIrqMask target_0209281c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct Block {
    Block *prev;   /* 0x00 */
    Block *next;   /* 0x04 */
    u16 offset;    /* 0x08 */
    u16 size;      /* 0x0a */
};

extern "C" {
extern u8 *target_02255810;
Block *DWCi_QUElPopBack(void *pool);
s32 DisableIrqMask(s32 v);
void EnableIrqMask(s32 v);
void DWCi_LSTlInsert(Block *at, Block *node);
void HaltForever(void);
}

#define MGR(idx) (target_02255810 + (idx) * 0x1a0)
#define HEAD(idx) ((Block *)(MGR(idx) + 0x180))
#define TAIL(idx) ((Block *)(MGR(idx) + 0x18c))

extern "C" Block *AllocBlock(s32 idx, s32 size, s32 fromFront, u32 *outOffset)
{
    Block *node;
    Block *cur;
    s32 units;
    s32 saved;

    node = DWCi_QUElPopBack(*(void **)(MGR(idx) + 0x19c));
    units = (s32)((size + 3) & ~3) >> 2;
    node->size = units;
    saved = DisableIrqMask(1);
    if (fromFront) {
        cur = HEAD(idx);
        if (cur != TAIL(idx)) {
            Block *end = TAIL(idx);
            do {
                Block *nxt = cur->next;
                s32 start = cur->offset + cur->size;
                if (start + units <= nxt->offset) {
                    node->offset = start;
                    DWCi_LSTlInsert(nxt, node);
                    break;
                }
                cur = nxt;
            } while (cur != end);
        }
        if (cur == TAIL(idx)) {
            HaltForever();
        }
    } else {
        cur = TAIL(idx);
        if (cur != HEAD(idx)) {
            Block *stop = HEAD(idx);
            do {
                Block *prv = cur->prev;
                s32 start = cur->offset - units;
                if (start >= prv->offset + prv->size) {
                    node->offset = start;
                    DWCi_LSTlInsert(cur, node);
                    break;
                }
                cur = prv;
            } while (cur != stop);
        }
        if (cur == HEAD(idx)) {
            HaltForever();
        }
    }
    *outOffset = node->offset;
    EnableIrqMask(saved);
    return node;
}
