typedef unsigned int u32;

#define ROL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

// SHA-1 compression over len bytes (processed in 64-byte blocks, at least one).
extern "C" void main_0209a3e0_usa_Sha1Transform(u32 *h, const u32 *data, int len) {
    do {
        u32 w[16];
        u32 a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int t = 0; t < 80; t++) {
            u32 x;
            if (t < 16) {
                u32 v = *data++;
                x = ((v & 0xff00ff) << 24 | (v & 0xff00ff) >> 8) | (((v >> 24) | (v << 8)) & 0xff00ff);
                w[t] = x;
            } else {
                x = w[(t - 3) & 15] ^ w[(t - 8) & 15] ^ w[(t - 14) & 15] ^ w[t & 15];
                x = ROL(x, 1);
                w[t & 15] = x;
            }
            u32 f, k;
            if (t < 20) {
                f = ((c ^ d) & b) ^ d;
                k = 0x5a827999;
            } else if (t < 40) {
                f = b ^ c ^ d;
                k = 0x6ed9eba1;
            } else if (t < 60) {
                f = ((b | c) & d) | (b & c);
                k = 0x8f1bbcdc;
            } else {
                f = b ^ c ^ d;
                k = 0xca62c1d6;
            }
            u32 tmp = ROL(a, 5) + f + e + k + x;
            e = d;
            d = c;
            c = ROL(b, 30);
            b = a;
            a = tmp;
        }
        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
        len -= 0x40;
    } while (len > 0);
}
