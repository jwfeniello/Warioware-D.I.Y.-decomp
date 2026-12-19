/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetAnimationFrameCount main_0204f2b4_usa_ghidra_infer
/* NAMES END */
/* NitroSystem's animation sequence (NNSG2dAnimSequenceData) and its frames,
 * as far as they are used here. */
typedef struct AnimationFrame {
    int content;
    unsigned short frames;         /* how long it is shown */
    unsigned short pad6;
} AnimationFrame;
typedef struct AnimationSequence {
    unsigned short frameCount;
    unsigned short pad2[5];
    AnimationFrame *frames;        /* 0x0C */
} AnimationSequence;

/* How many frames an animation lasts; the tutorial stage waits that long
 * before it hides an object's effect. */
int GetAnimationFrameCount(AnimationSequence *animation)
{
    unsigned int i;
    int total;

    total = 0;
    for (i = 0; i < animation->frameCount; i = i + 1) {
        total = total + (unsigned int)animation->frames[i].frames;
    }
    return total;
}
