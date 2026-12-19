/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiProfileListAdd main_02066f30_usa_Function
#define gpiGetProfile target_02066fe0
#define TableEnter target_0204fd30
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern "C" int gpiGetProfile(void *, s32, u32 *);
extern "C" void TableEnter(u32, u32 *);

extern "C" u32 gpiProfileListAdd(u8 **self, s32 size)
{
    u8 *st = *self;
    u32 out;
    u32 req[8];
    int i;

    if (size <= 0)
        return 0;
    if (gpiGetProfile(self, size, &out))
        return out;
    for (i = 0; i < 8; i++)
        req[i] = 0;
    req[0] = size;
    TableEnter(*(u32 *)(st + 0x5c8), req);
    *(u32 *)(st + 0x5cc) += 1;
    if (gpiGetProfile(self, size, &out))
        return out;
    return 0;
}
