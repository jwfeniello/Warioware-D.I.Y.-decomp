#define REG_SQRTCNT (*(volatile unsigned short *)0x040002B0)
#define REG_SQRT_RESULT (*(volatile int *)0x040002B4)
#define SQRTCNT_BUSY 0x8000

/* The result of the hardware square root started before, once it is ready. */
int WaitSqrtResult(void) {
    do {
    } while (REG_SQRTCNT & SQRTCNT_BUSY);
    return REG_SQRT_RESULT;
}
