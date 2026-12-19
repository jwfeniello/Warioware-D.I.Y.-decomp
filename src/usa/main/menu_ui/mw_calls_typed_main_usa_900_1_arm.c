/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShelf main_0203d70c_usa_typed
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestroyArray target_020b6020
#define DestructDisplayContainerBase target_02011b80
#define DestroySoundHandle target_02005b70
#define ReleaseShelf target_0203dc58
/* NAMES END */
typedef unsigned int u32;

extern int ** DestructDisplayContainerBase();
extern int ** DestructDisplayContainer();
extern int DestroySoundHandle();
extern int DestructSprite();
extern void ReleaseShelf();
extern void DestroyArray();

int ** DestructShelf(int **a1)
{
  *a1 = (int *)0x20c1d70u;
  ReleaseShelf(a1);
  DestroySoundHandle((int)(a1 + 9838));
  DestructSprite((int)(a1 + 9733));
  DestructSprite((int)(a1 + 9641));
  DestructSprite((int)(a1 + 9549));
  DestroyArray((int)(a1 + 8813), 8, 368, 0x02012898u);
  DestructDisplayContainer(a1 + 8759);
  DestructDisplayContainer(a1 + 8705);
  DestructSprite((int)(a1 + 8613));
  DestructSprite((int)(a1 + 8521));
  DestroyArray((int)(a1 + 58), 91, 372, 0x0203d6e4u);
  DestructDisplayContainerBase(a1);
  return a1;
}

