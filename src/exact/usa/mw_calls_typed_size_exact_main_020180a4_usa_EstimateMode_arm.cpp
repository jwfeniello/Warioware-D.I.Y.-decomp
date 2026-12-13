/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EstimateMode main_020180a4_usa_EstimateMode
#define Abs_020a7c48 target_020a7c48
#define GetRingBufferEntry target_02018080
#define HwDivide64ThenConvert target_0208f6d8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

/* The last 32 pitch values of the microphone (CMic, RTTI "4CMic"):
 * PushRingBufferByte (0x02017ef0) writes at head and counts up to 32. */
struct PitchRing {
    u8 values[32];
    u32 count;                /* 0x20 */
    int head;                 /* 0x24 */
};

/* The pitch smoother at CMic + 0xFD4. AdvanceSampleRingBuffer (0x02017e8c)
 * pushes each new pitch into `raw`, then pushes EstimateMode(smoother, 8)
 * into `estimates`. */
struct PitchSmoother {
    u8 pad0[0xC];
    PitchRing raw;            /* 0x0C */
    PitchRing estimates;      /* 0x34 */
};

#define MAX_SAMPLES 32
#define MAX_PITCH 0x100

extern "C" u8 *GetRingBufferEntry(PitchRing *ring, u32 back);
extern "C" int Abs_020a7c48(int v);
extern "C" int HwDivide64ThenConvert(int a, int b);

/* Returns the most frequent of the last `n` raw pitch values (0 = no pitch),
 * or 0 when there are fewer than n values, at most 4 nonzero ones, or 3 or
 * more zeros before the first nonzero one. If some values have neighbours
 * within 1, values more than 1 away from the lowest best-supported value are
 * dropped first. Among the remaining values the one repeated most (weighted
 * towards the newest) wins; if none repeats, the newest value. The average
 * computed when no value has neighbours is discarded. */
extern "C" u32 EstimateMode(PitchSmoother *smoother, u32 n) {
    u8 near[MAX_SAMPLES];
    u8 votes[MAX_SAMPLES];
    int vals[MAX_SAMPLES];
    if (smoother->raw.count < n)
        return 0;
    int nonzero = 0;
    int leading = 0;
    for (u32 i = 0; i < n; i++) {
        int v = *GetRingBufferEntry(&smoother->raw, i);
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
    /* near[i]: how many other values lie within 1 of value i */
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
        int low = MAX_PITCH;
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
