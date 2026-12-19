/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitSqrtResult main_02032284_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
/* NAMES END */
#define REG_SQRTCNT (*(volatile unsigned short *)0x040002B0)
#define REG_SQRT_RESULT (*(volatile int *)0x040002B4)
#define SQRTCNT_BUSY 0x8000

/* The result of the hardware square root started before, once it is ready. */
int WaitSqrtResult(void) {
    do {
    } while (REG_SQRTCNT & SQRTCNT_BUSY);
    return REG_SQRT_RESULT;
}
