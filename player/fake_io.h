/* The few DS hardware registers the engine touches directly (the square
   root unit) are redirected to this array; platform.c computes results. */
#ifndef WWDIY_FAKE_IO_H
#define WWDIY_FAKE_IO_H
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char wwdiy_io[0x1000];
#ifdef __cplusplus
}
#endif
#endif
