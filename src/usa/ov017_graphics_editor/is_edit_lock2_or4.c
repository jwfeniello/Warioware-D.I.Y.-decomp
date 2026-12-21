typedef int s32;
typedef unsigned char u8;

/* The edit lock (021a2c24): 0 none, 1 everything, 2 per item (the lock
 * bytes of the microgame); 3 also selects other pattern and stamp save
 * blocks; 4 is not known. */
extern u8 gEditLock[];

/* Returns 1 while the edit lock is 2 or 4. RefreshObjectAnimationControls
 * hides the copy button then. */
int IsEditLock2Or4(void)
{
  if ((*(s32 *)gEditLock) == 2) {
    return 1;
  }
  return (unsigned int)((*(s32 *)gEditLock) == 4);
}
