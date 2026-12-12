/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseScenePanelResources ov024_021eed68_usa_ReleaseScenePanelResources
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define ReleaseImageBuffer target_01ff8364
/* NAMES END */
typedef unsigned char u8;
struct Panel {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void remove(u8 *);
};
extern "C" {
extern u8 gMessageBank[];
void FreeResourceSlot(u8 *, int), ReleaseImageBuffer(u8 *), ReleaseTileBuffer(u8 *);
}

extern "C" void ReleaseScenePanelResources(u8 *scene) {
  ((Panel *)(scene + 0x2704))->remove(scene + 0x44998);
  ((Panel *)(scene + 0x2704))->remove(scene + 0x44b08);
  ((Panel *)(scene + 0x2704))->remove(scene + 0x44c78);
  ((Panel *)(scene + 0x2704))->remove(scene + 0x44de8);
  ((Panel *)(scene + 0x2704))->remove(scene + 0x457f8);
  for (int i = 0; i < 2; i++)
    ((Panel *)(scene + 0x2704))->remove(scene + 0x44f58 + i * 0x170);
  ((Panel *)(scene + 0x2704))->remove(scene + 0x45238);
  ((Panel *)(scene + 0x2704))->remove(scene + 0x453a8);
  for (int i = 0; i < 2; i++)
    ((Panel *)(scene + 0x2704))->remove(scene + 0x45518 + i * 0x170);
  ((Panel *)(scene + 0x2704))->remove(scene + 0x45968);
  ((Panel *)(scene + 0x2704))->remove(scene + 0x45ad8);
  FreeResourceSlot(gMessageBank, 56);
  for (int i = 0; i < 7; i++)
    ReleaseImageBuffer(scene + 0x44768 + i * 40);
  ReleaseTileBuffer(scene + 0x44880);
  for (int i = 0; i < 13; i++)
    ReleaseTileBuffer(scene + 0x44894 + i * 20);
}
