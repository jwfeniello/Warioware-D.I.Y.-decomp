/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsAnimationFinished main_02047940_usa_linear_guards
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

/* A keyframe of a control's motion; the frame it ends at first. */
typedef struct MotionFrame {
    u16 end;
    u16 pad[5];
} MotionFrame;

/* A control's motion (control + 0x24): its time (20.12), and its keyframes
 * at + 0x20 with their count at + 0x24. */
typedef struct Motion {
    s32 time;
    u32 pad4[7];
    MotionFrame *frames;
    u32 count;
} Motion;

/* Whether a motion has reached the end of its last keyframe. */
s32 IsAnimationFinished(Motion *motion) {
    u16 end;
    end = motion->frames[motion->count - 1].end;
    return ((motion->time >= (end << 0xcu)) ? 1 : 0);
}
