#include <escenas.h>

const SceneEntry kScenes[] = {
    {  0, "Taller 1: plano con tablero, dos esferas difusas, luz puntual", build_scene_00 },
    {  1, "Luces y sombras de colores", build_scene_01 },
    {2,"Espejos paralelos", build_scene_02},
    {3,"Pasillo de espejos", build_scene_03},
    {4,"Espejos paralelos", build_scene_04},
    {8,"Matrioska", build_scene_08}
};

const int kSceneCount = int(sizeof(kScenes) / sizeof(kScenes[0]));
