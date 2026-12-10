/* Software model of the DS sound hardware; see chip.c. */
#ifndef SND7_CHIP_H
#define SND7_CHIP_H
extern unsigned char snd7_io[0x200];  /* registers 0x04000400-0x040005ff */
void snd7_chip_reset(void);
void snd7_chip_touch(int ch);         /* the driver reprogrammed channel `ch` */
void snd7_chip_sample(short *left, short *right);
#endif
