/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiEncryptorWriteNBOLength target_02058030
#define gsimalloc target_020511fc
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
#define MD5Init target_0208766c
#define current_time target_02050664
#define Util_RandSeed target_02050bc4
#define Util_RandInt target_02050be0
#define MD5Update target_02087678
#define SHA1Input target_0205340c
#define ghiAppendDataToBuffer target_02056f1c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" u32 target_020ba5e0;
extern "C" u8 *gsimalloc(u32);
extern "C" void DestructAndReturnSelf_020a8cb0(void *, int, u32);
extern "C" void MD5Init(void *);
extern "C" void target_0205330c(void *);
extern "C" void ghiEncryptorWriteNBOLength(u8 *, int, int);
extern "C" void current_time(void);
extern "C" void Util_RandSeed(void);
extern "C" u8 Util_RandInt(int, int);
extern "C" void MD5Update(void *, u8 *, int);
extern "C" void SHA1Input(void *, u8 *, int);
extern "C" int ghiAppendDataToBuffer(void *, u8 *, int);

extern "C" int main_02058728_usa_Function(u8 *self, u32 *out)
{
    u8 b[0x32];
    u8 *p;
    int i;
    u16 v;

    if ((u32)(*(u32 *)(self + 0x5c) - *(u32 *)(self + 0x60)) < 0x32)
        return 2;
    p = gsimalloc(0x704);
    out[0] = (u32)p;
    if (p == 0)
        return 3;
    DestructAndReturnSelf_020a8cb0(p, 0, 0x704);
    p = (u8 *)out[0];
    out[2] = 1;
    out[3] = 0;
    MD5Init(p + 0x5a4);
    target_0205330c(p + 0x5fc);
    b[0] = 0x16;
    b[1] = 3;
    b[2] = 0;
    ghiEncryptorWriteNBOLength(b + 3, 0x2d, 2);
    b[5] = 1;
    b[10] = 0;
    b[9] = 3;
    ghiEncryptorWriteNBOLength(b + 6, 0x29, 3);
    ghiEncryptorWriteNBOLength(b + 0xb, 0, 4);
    current_time();
    Util_RandSeed();
    for (i = 0; i < 0x1c; i++)
        b[0xf + i] = Util_RandInt(0, 0xff);
    for (i = 0; i < 4; i++)
        p[0x684 + i] = b[0xb + i];
    for (i = 0; i < 0x1c; i++)
        p[0x688 + i] = b[0xf + i];
    v = (u16)target_020ba5e0;
    b[0x2b] = 0;
    *(u16 *)(b + 0x2c) = 0x200;
    *(u16 *)(b + 0x2e) = (u16)(((v >> 8) & 0xff) | ((v << 8) & 0xff00));
    b[0x30] = 1;
    b[0x31] = 0;
    MD5Update(p + 0x5a4, b + 5, 0x2d);
    SHA1Input(p + 0x5fc, b + 5, 0x2d);
    if (ghiAppendDataToBuffer(self + 0x54, b, 0x32) == 0)
        return 2;
    return 1;
}
