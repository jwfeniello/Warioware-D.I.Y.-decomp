/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


struct ApText {char value[13];};struct ApInfo {int type, subtype;char name[9];};
extern const struct ApText target_0224f104;extern struct ApInfo target_02256740,target_02256740_a1;
extern char target_02256748[];extern int target_022163b8(struct ApInfo *),target_0224a758(char *,int);
extern void target_0224a734(char *,char *,int),target_02248fcc(char *,char *,int);

int ov030_02249488_usa_DWCi_Ndi_getApInfo(char *apinfo){struct ApText text=target_0224f104;if(target_022163b8(&target_02256740)){int type=target_02256740_a1.type;if(type>=0 && type<10)text.value[1]=type+48;else if(type>=10 && type<100)target_0224a758(text.value,type);if(target_02256740_a1.type==4 || target_02256740_a1.type==8){int subtype=target_02256740_a1.subtype;if(subtype>=0 && subtype<10)text.value[3]=subtype+48;target_0224a734(text.value+4,target_02256748,9);}target_02248fcc(apinfo,text.value,13);return 1;}return 0;}
