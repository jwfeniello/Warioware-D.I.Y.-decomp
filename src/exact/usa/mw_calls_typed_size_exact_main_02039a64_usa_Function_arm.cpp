typedef unsigned char u8;
typedef signed char s8;

struct Builder {
    u8 data[0x28];
};

extern "C" {
extern int target_020b7ef8[];
void target_01ff81c4(Builder *);
void target_01ff81fc(Builder *);
void target_01ff82f0(Builder *, int, int);
void target_01ff8398(Builder *, int);
void target_01ff89bc(Builder *, int, int, int);
void target_01ff8724(Builder *, int, int);
int target_0200aa84(int);
}

#define ALL_EMPTY(p) ((p)[0] == -1 && (p)[1] == -1 && (p)[2] == -1 && (p)[3] == -1)

extern "C" int main_02039a64_usa_Function(void *self, u8 *data, int id, int small) {
    Builder b;
    int found = 0;
    target_01ff81c4(&b);
    target_01ff82f0(&b, 2, 2);
    target_01ff8398(&b, found);
    for (int col = 0; col < 0x20; col += 4) {
        for (int i = 0; i < 4; i++) {
            s8 *p = (s8 *)data + col + i * 32;
            int b0 = p[0];
            int b1 = p[1];
            int b2 = p[2];
            int b3 = p[3];
            if (!(b0 == -1 && b1 == -1 && b2 == -1 && b3 == -1)) {
                target_01ff89bc(&b, col / 2, i * 3 + 1, target_020b7ef8[i]);
                found = 1;
            }
        }
        for (int i = 0; i < 4; i++) {
            s8 *p = (s8 *)data + col + i * 32;
            int b1 = p[0x81];
            int b2 = p[0x82];
            int b3 = p[0x83];
            int b0 = p[0x80];
            if (!(b0 == -1 && b1 == -1 && b2 == -1 && b3 == -1)) {
                target_01ff89bc(&b, col / 2, 0xd, 4);
                found = 1;
            }
        }
    }
    int n = target_0200aa84(id);
    if (small)
        target_01ff8724(&b, 0x18, n << 7);
    else
        target_01ff8724(&b, 0x28, n << 7);
    int result;
    if (found || !data[0x110])
        result = 1;
    else
        result = 0;
    target_01ff81fc(&b);
    return result;
}
