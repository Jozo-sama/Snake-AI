#ifndef GAME_H
#define GAME_H
#define WIDTH 600
#define HEIGHT 640
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <iostream>
#include <vector>
#include <windows.h>
#include <math.h>
#include <cstdlib>
#include "Graph.h"

struct Pos{
    int x, y;
};

struct Node{
    int row, column;
};

class Game{

    public:
        Game();//le constructeur de la classe Game
        void render();//la méthode chargé du rendu
        void update();//la mise à jour des objects et des éléments du jeu
        void handleEvents();//la gestion des évènements
        void moveSnake();
        void spawnNewApple();//pour repositionner la pomme si elle est mangé
        void checkCollision();//voir si le serpent est mort ou pas
        void displaySnake(SDL_Renderer *renderer);
        struct Node calculateShortRoad();
        ~Game();//le deconstructeur de la classe
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        int  actuelTimer = 0, afterGraphicTimer = 0, afterTimer = 0, fps = 33, moveFps = 100;
        bool running = true;
        SDL_Surface *icon = nullptr;
        SDL_Event event;

        std::vector <SDL_Rect> snakeBody;
        SDL_Rect appleRect; 
        int pathCounter = 0; //pour pouvoir savoir quelle niveau de chemin ou on en est*/
        //Pathfinding pathfinder;
        Graph graphe;
        std::vector<struct Vertex> path;
        int numColumn = 13, numRow = 14, gridSize = 40, margin = 40;
        bool hideHamiltonCycle = true;

        SDL_Texture *body_bl = nullptr;
        SDL_Texture *body_br = nullptr;
        SDL_Texture *body_horizontal = nullptr;
        SDL_Texture *body_tl = nullptr;
        SDL_Texture *body_tr = nullptr;
        SDL_Texture *body_vertical = nullptr;
        SDL_Texture *head_down = nullptr;
        SDL_Texture *head_up = nullptr;
        SDL_Texture *head_right = nullptr;
        SDL_Texture *head_left = nullptr;
        SDL_Texture *tail_down = nullptr;
        SDL_Texture *tail_up = nullptr;
        SDL_Texture *tail_right = nullptr;
        SDL_Texture *tail_left = nullptr;
        SDL_Texture *appleTexture = nullptr;
        bool HamiltonienActive = true;
        std::vector<std::vector<int>> Grille;

        int score = 0;

};
#endif
