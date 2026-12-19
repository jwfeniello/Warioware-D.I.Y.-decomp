/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchStart ov030_0220e204_usa_typed_bounded_dwarf
#define OS_GetTick target_02094654
#define gAnyBssid target_020ba8c8
#define gAnySsid target_020ba8d0
#define SearchChannelAsync target_0220e770
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gAnyBssid[];
extern u8 gAnySsid[];
extern unsigned long long OS_GetTick();
extern void SearchChannelAsync();

unsigned char  SearchStart(void *a1)
{
  *((unsigned long long *)a1 + 406) = OS_GetTick();
  *((u8 *)a1 + 3345) = 0;
  *((unsigned long long *)a1 + 406) = OS_GetTick();
  SearchChannelAsync(
    (unsigned char *)((void *)gAnyBssid),
    (int)((void *)gAnySsid),
    *((char *)a1 + 3345),
    0x200000);
  return 3;
}

