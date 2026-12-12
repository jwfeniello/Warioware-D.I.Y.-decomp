/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EstimateMode main_020180a4_usa_EstimateMode
#define Abs_020a7c48 target_020a7c48
#define GetRingBufferEntry target_02018080
#define HwDivide64ThenConvert target_0208f6d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" u8 *GetRingBufferEntry(u8 *list, u32 index);
extern "C" int Abs_020a7c48(int v);
extern "C" int HwDivide64ThenConvert(int a, int b);

extern "C" u32 EstimateMode(u8 *self, u32 n) {
    u8 near[0x20];
    u8 votes[0x20];
    int vals[0x20];
    if (*(u32 *)(self + 0x2c) < n)
        return 0;
    int nonzero = 0;
    int leading = 0;
    for (u32 i = 0; i < n; i++) {
        int v = *GetRingBufferEntry(self + 0xc, i);
        vals[i] = v;
        if (v != 0)
            nonzero++;
        else if (nonzero == 0)
            leading++;
    }
    if (nonzero <= 4)
        return 0;
    if (leading >= 3)
        return 0;
    u32 best = 0;
    for (u32 i = 0; i < n; i++) {
        near[i] = 0;
        if (vals[i] == 0)
            continue;
        for (u32 j = 0; j < n; j++) {
            if (i != j && Abs_020a7c48(vals[i] - vals[j]) <= 1)
                near[i]++;
        }
        if (near[i] != 0 && (int)i < 2)
            near[i]++;
        if (near[i] > best)
            best = near[i];
    }
    if (best == 0) {
        int sum = 0;
        int count = 0;
        for (u32 i = 0; i < n; i++) {
            if (vals[i] != 0) {
                sum += vals[i];
                count++;
            }
        }
        if (count != 0)
            HwDivide64ThenConvert((sum << 12) + 0x800, count << 12);
        else
            return 0;
    } else {
        int low = 0x100;
        for (u32 i = 0; i < n; i++) {
            if (near[i] == best && vals[i] < low)
                low = vals[i];
        }
        for (u32 i = 0; i < n; i++) {
            if (Abs_020a7c48(vals[i] - low) > 1)
                vals[i] = 0;
        }
    }
    u32 top = 0;
    int result = 0;
    for (u32 i = 0; i < n; i++) {
        votes[i] = 0;
        if (vals[i] == 0)
            continue;
        int v = vals[i];
        for (u32 j = i + 1; j < n; j++) {
            if (vals[i] == vals[j])
                votes[i]++;
        }
        if (votes[i] != 0)
            votes[i] += n - i;
        if (votes[i] > top) {
            top = votes[i];
            result = v;
        }
    }
    if (top == 0)
        return vals[0] & 0xff;
    return result & 0xff;
}
