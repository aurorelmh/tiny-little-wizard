#ifndef _THEME_H
#define _THEME_H

#include "graphics/TextureManager.h"

//permet de charger les textures de la map
namespace Theme {

    static void loadTextureMap(const std::string & filename, int valueMap) {
        TextureManager::getInstance()->loadTexture(filename, valueMap);
    }

    static void loadTextureMap() {
        //A compléter
        //loadTextureMap("assets/tiles/grassCenter.png",0);
        //loadTextureMap("assets/tiles/grassGreenCenter.png",1);

    for (int i = 0; i <= 9; i++) {
        std::string pathGrass = "assets/tiles/grass0" + std::to_string(i) + ".png";
        loadTextureMap(pathGrass, i);
    }

    for (int i = 10; i <= 19; i++) {
        std::string pathBrick = "assets/tiles/Brick0" + std::to_string(i-10) + ".png";
        loadTextureMap(pathBrick, i);
    }
    }


}

#endif //_THEME_H