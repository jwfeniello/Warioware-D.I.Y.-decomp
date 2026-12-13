/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Rc4Init main_02083bc4_usa_Rc4Init
/* NAMES END */
typedef unsigned char u8;

extern "C" void Rc4Init(u8 *ctx, const u8 *key, int keylen)
{
    u8 *s;
    int i;
    int j;
    int k;

    ctx[0] = 0;
    ctx[1] = 0;
    s = ctx + 2;
    for (i = 0; i < 0x100; i++)
        s[i] = (u8)i;
    j = 0;
    k = 0;
    for (i = 0; i < 0x100; i++) {
        u8 t = s[i];
        j = (j + t + key[k]) & 0xff;
        k = (k + 1) & 0xff;
        if (k >= keylen)
            k = 0;
        s[i] = s[j];
        s[j] = t;
    }
}
