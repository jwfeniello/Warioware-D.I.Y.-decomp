/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallShutdownSceneThread ov020_021df250_usa_m2c
#define TailCallLocalFunc_021df25c ov020_021df25c_usa_m2c
#define CallSetupSceneObjectsA ov020_021df26c_usa_m2c
#define ShutdownSceneThread target_021e08a8
#define SetupSceneObjects target_021e32fc
/* NAMES END */
typedef unsigned int u32;

 target_021df314();
 ShutdownSceneThread();
 SetupSceneObjects();

void CallShutdownSceneThread(void) {
    ShutdownSceneThread();
}

void TailCallLocalFunc_021df25c(void) {
    target_021df314();
}

void CallSetupSceneObjectsA(void) {
    SetupSceneObjects();
}

