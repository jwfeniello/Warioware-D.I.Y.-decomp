/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGraphicsBackgrounds ov030_02235588_usa_InitGraphicsBackgrounds
#define LoadBgCharDataE target_02091e44
#define LoadBgCharDataF target_02091ea4
#define LoadBgScreenDataE target_02091c64
#define LoadBgScreenDataD target_02091c04
#define MemCopyAsm target_020956d8
#define DC_FlushRange target_02093e28
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

struct Path22 {
    char path[22];
};

struct Path23 {
    char path[23];
};

struct Path21 {
    char path[21];
};

extern "C" {
extern Path22 target_0224ea18, target_0224ec09;
extern Path23 target_0224ea2e, target_0224ec1f;
extern Path21 target_0224ebf4;
extern u8 target_022511dc[], target_022511f4[], target_022513f4[], target_02251408[],
    target_02251420[], target_02251438[], target_02255708[], target_0225574c[];
typedef void (*Load)(void *, int, int);
void LoadBgCharDataE(void *, int, int);
void LoadBgScreenDataD(void *, int, int);
void target_020918d8(void *, int, int);
void LoadBgCharDataF(void *, int, int);
void target_0209182c(void *, int, int);
void LoadBgScreenDataE(void *, int, int);
void target_02229e60(void *, Load);
void *target_02229e00(void *);
u8 *target_02241f84(void *, int, int);
void target_02214378(void *);
void MemCopyAsm(void *, void *, int);
void DC_FlushRange(void *, int);
void target_02242078(void *);
void target_0223b810(u8 *);
void target_0223b89c();
}

extern "C" void InitGraphicsBackgrounds() {
    volatile u16 *b = (volatile u16 *)0x4001008, *c = (volatile u16 *)0x400000a;
    Path23 first = target_0224ec1f;
    Path21 second = target_0224ebf4;
    Path22 third = target_0224ec09;
    c[1] = (c[1] & 0x43) | 0xe18;
    target_02229e60(target_022513f4, target_020918d8);
    target_02229e60(target_02251408, LoadBgCharDataF);
    target_02229e60(target_02251420, LoadBgCharDataE);
    target_02229e60(&second, target_0209182c);
    target_02229e60(target_02251438, LoadBgScreenDataE);
    (*(u8 ***)(target_0225574c + 8))[2] = target_02241f84(target_02229e00(&first), 0, 4);
    target_0223b810((*(u8 ***)(target_0225574c + 8))[2]);
    target_0223b89c();
    (*(u8 ***)(target_0225574c + 8))[3] = target_02241f84(target_02229e00(&second), 0, 4);
    (*(u8 ***)(target_0225574c + 8))[4] = target_02241f84(target_02229e00(&third), 0, 4);
    b[0] = (b[0] & ~3) | 3;
    b[1] = (b[1] & ~3) | 3;
    b[-2048] = (b[-2048] & ~3) | 3;
    c[0] = (c[0] & ~3) | 2;
    c[1] = (c[1] & ~3) | 3;
    c[2] = (c[2] & ~3) | 2;
}
