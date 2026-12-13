#ifndef SCENE_MOTION_TRACKS_H
#define SCENE_MOTION_TRACKS_H
typedef unsigned char u8;
extern "C" {
extern int target_020c0b70;
int target_020b3f68(int numerator, int denominator);
void target_0200ea20(u8 *, int), target_0200d814(u8 *),
    target_0200d75c(u8 *, unsigned short, int, int, int, int),
    target_02005b84(u8 *, int);
void target_0200d7bc(u8 *, unsigned short, int, int, int, int, int, int);
}
// Motion times are scaled by the active scene rate.
#define SCENE_MOTION_TIME(ticks) ((unsigned short)((ticks) / target_020c0b70))
#endif
