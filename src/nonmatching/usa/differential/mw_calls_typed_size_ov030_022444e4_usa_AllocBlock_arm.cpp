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
Block *target_02242908(void *pool);
s32 target_0209284c(s32 v);
void target_0209281c(s32 v);
void target_02244240(Block *at, Block *node);
void target_02094ec0(void);
}

#define MGR(idx) (target_02255810 + (idx) * 0x1a0)
#define HEAD(idx) ((Block *)(MGR(idx) + 0x180))
#define TAIL(idx) ((Block *)(MGR(idx) + 0x18c))

extern "C" Block *ov030_022444e4_usa_AllocBlock(s32 idx, s32 size, s32 fromFront, u32 *outOffset)
{
    Block *node;
    Block *cur;
    s32 units;
    s32 saved;

    node = target_02242908(*(void **)(MGR(idx) + 0x19c));
    units = (s32)((size + 3) & ~3) >> 2;
    node->size = units;
    saved = target_0209284c(1);
    if (fromFront) {
        cur = HEAD(idx);
        if (cur != TAIL(idx)) {
            Block *end = TAIL(idx);
            do {
                Block *nxt = cur->next;
                s32 start = cur->offset + cur->size;
                if (start + units <= nxt->offset) {
                    node->offset = start;
                    target_02244240(nxt, node);
                    break;
                }
                cur = nxt;
            } while (cur != end);
        }
        if (cur == TAIL(idx)) {
            target_02094ec0();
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
                    target_02244240(cur, node);
                    break;
                }
                cur = prv;
            } while (cur != stop);
        }
        if (cur == HEAD(idx)) {
            target_02094ec0();
        }
    }
    *outOffset = node->offset;
    target_0209281c(saved);
    return node;
}
