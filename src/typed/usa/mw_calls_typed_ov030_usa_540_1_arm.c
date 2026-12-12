/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;

extern void target_0223fc94();

void  ov030_0223effc_usa_typed(unsigned short *a1)
{
  (*(u32 *)0x22557c0u) = (int)a1;
  target_0223fc94(a1 + 55472);
  *(u32 *)((*(u32 *)0x22557c0u) + 110912) = 0;
  *(u32 *)((*(u32 *)0x22557c0u) + 110916) = 0;
}

