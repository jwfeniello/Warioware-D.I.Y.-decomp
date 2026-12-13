/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCompanyScene ov004_021e3884_usa_cppvirtual
#define UpdateMessageWindow target_020437b0
#define UpdateCompanyRoomSprites target_021e38d4
#define UpdateLobbyZoom target_021e45d8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/company.h"

typedef unsigned int uint;
typedef unsigned char undefined;
typedef unsigned int undefined4;
/* The control's virtual methods; slot 3 updates it with the frame time. */
struct ControlMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int update(...);
};
extern "C" u8 UpdateMessageWindow(...);
extern "C" u8 target_021a2b5d[];       /* gCompanyRoom */
extern "C" void UpdateCompanyRoomSprites(...);
extern "C" void UpdateLobbyZoom(...);

/* The frame time: word 0x1C of the scene's virtual base, whose offset
 * the vtable keeps at entry -3 (the C++ ABI's virtual base offset). */
#define FRAME_TIME(scene) \
    (*(undefined4 *)((undefined *)(scene) + *(int *)(*(int *)(scene) + -0xc) + 0x1c))

/* The scene's per-frame update (probably a virtual method): runs the zoom,
 * updates the control (and the widget tree under it) with the frame
 * time, scrolls the message window's text, and updates the room's
 * layout entries. */
extern "C" void UpdateCompanyScene(CompanyScene *scene)

{
  UpdateLobbyZoom(scene);
  ((ControlMethods *)(&scene->base.control))->update(FRAME_TIME(scene));
  UpdateMessageWindow(scene->base.messageWindow);
  UpdateCompanyRoomSprites(scene,(uint)(*(u8 *)target_021a2b5d));
  return;
}
