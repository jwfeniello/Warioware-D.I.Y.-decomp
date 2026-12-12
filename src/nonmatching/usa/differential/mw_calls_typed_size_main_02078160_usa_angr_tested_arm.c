

typedef _Bool bool;

unsigned char *main_02078160_usa_angr(unsigned char *a0, const unsigned char *iter, int n, unsigned char *out)
{
    unsigned char *S = a0 + 4;
    unsigned char x = a0[0] + 1;
    unsigned char y = a0[1];
    unsigned char sx = S[x];
    while (--n >= 0) {
        unsigned char sy;
        unsigned char k;
        unsigned char t;
        y += sx;
        sy = S[y];
        k = *iter++;
        S[x] = sy;
        S[y] = sx;
        t = S[(unsigned char)(sx + sy)];
        x++;
        sx = S[x];
        *out++ = k ^ t;
    }
    S[-4] = x - 1;
    S[-3] = y;
    return S;
}
