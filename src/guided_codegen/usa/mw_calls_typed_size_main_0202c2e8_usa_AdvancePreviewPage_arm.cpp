/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvancePreviewPage main_0202c2e8_usa_AdvancePreviewPage
#define StartCardWriteThread target_02007188
/* NAMES END */
typedef unsigned char u8;
struct Preview {
  u8 pad[0x28b04];
  int page;
};
extern "C" {
extern u8 target_0219f920[];
void StartCardWriteThread(void *, int, int);
}

extern "C" void AdvancePreviewPage(Preview *ui) {
  ++ui->page;
  {
    int *index = &ui->page;
    while (ui->page > 1)
      ui->page -= 2;
  }
  {
    int *index = &ui->page;
    while (ui->page < 0)
      ui->page += 2;
  }
  StartCardWriteThread(target_0219f920, ui->page * 0x3000, 0x3000);
}
