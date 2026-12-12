/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectScriptForSceneLevel main_02034cdc_usa_SelectScriptForSceneLevel
#define ClampInt_02034dec target_02034dec
#define SelectScriptAndLoadRecord target_02034c58
/* NAMES END */
typedef unsigned char u8;
struct SceneIDs {
  int id[8];
};
extern "C" {
extern SceneIDs target_020b7d74;
void ClampInt_02034dec(int *, int, int), SelectScriptAndLoadRecord(u8 *, int);
}

extern "C" void SelectScriptForSceneLevel(u8 *script,
                                                            int group, int item,
                                                            int level) {
  if (group < 0 || group >= 3 || item < 0 || item >= 3)
    return;
  int id = 0;
  switch (group) {
  case 0:
    switch (item) {
    case 0:
      ClampInt_02034dec(&level, 0, 5);
      id = level;
      break;
    case 1:
      ClampInt_02034dec(&level, 0, 7);
      id = level + 6;
      break;
    case 2: {
      SceneIDs choices = target_020b7d74;
      ClampInt_02034dec(&level, 0, 7);
      id = choices.id[level];
      break;
    }
    }
    break;
  case 1:
    id = 22;
    break;
  case 2:
    id = 23;
    break;
  }
  *(int *)(script + 0xe0) = group;
  *(int *)(script + 0xe4) = item;
  *(int *)(script + 0xe8) = level;
  SelectScriptAndLoadRecord(script, id);
}
