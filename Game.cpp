#include "Game.h"

Game:: Game(){

    if(SDL_Init(SDL_INIT_VIDEO) >= 0){//on va initialiser les éléments dont la SDL a besoin
        //initialisation bien passée
        window = SDL_CreateWindow("Snake Robot", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
        if(window == NULL){
            //on a pas pu créer la fenêtre du jeu donc on ne lance pas le jeu
            running =  false;
            std::cout<<"Echec creation de la fenetre\n";
        }
        else{//on a reussi à créer la fenetre du jeu on passe donc à la suite
            renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
            if(renderer == NULL){
                //on a pas reussi à creer le rendu de la fenetre pour l'affichage des différentes images du jeu
                running = false;//on ne lance donc pas le jeu
                std::cout<<"Echec creation du rendu de la fenetre\n";
            }
            else{//en fin de compte on a reussi à creer le rendu donc on peut continuer les autres initialisations
                icon = IMG_Load("Graphics/robot.png");
                if(icon != NULL){//chargement de l'icone du jeu parfaitement faite on continue les initialisations
                    SDL_SetWindowIcon(window,icon);
                    //les hostilités commencent ici
                    body_bl = IMG_LoadTexture(renderer, "Graphics/body_bl.png");
                    body_br = IMG_LoadTexture(renderer, "Graphics/body_br.png");
                    body_horizontal = IMG_LoadTexture(renderer, "Graphics/body_horizontal.png");
                    body_tl = IMG_LoadTexture(renderer, "Graphics/body_tl.png");
                    body_tr = IMG_LoadTexture(renderer, "Graphics/body_tr.png");
                    body_vertical = IMG_LoadTexture(renderer, "Graphics/body_vertical.png");
                    head_down = IMG_LoadTexture(renderer, "Graphics/head_down.png");
                    head_up = IMG_LoadTexture(renderer, "Graphics/head_up.png");
                    head_right = IMG_LoadTexture(renderer, "Graphics/head_right.png");
                    head_left = IMG_LoadTexture(renderer, "Graphics/head_left.png");
                    tail_down = IMG_LoadTexture(renderer, "Graphics/tail_down.png");
                    tail_up = IMG_LoadTexture(renderer, "Graphics/tail_up.png");
                    tail_right = IMG_LoadTexture(renderer, "Graphics/tail_right.png");
                    tail_left = IMG_LoadTexture(renderer, "Graphics/tail_left.png");
                    appleTexture = IMG_LoadTexture(renderer, "Graphics/pomme.png");
                    Grille = std::vector<std::vector<int>>(numRow, std::vector<int>(numColumn, 0));
                    snakeBody.push_back({2*gridSize, 6 * gridSize, gridSize, gridSize});//on créé la tête de notre serpent
                    snakeBody.push_back({gridSize, 6 * gridSize, gridSize, gridSize});//sa queue
                    appleRect = {3 * gridSize, 3 * gridSize, gridSize, gridSize};
                    spawnNewApple();//pour placer une nouvelle pomme
                    graphe.initialise_graph(numRow, numColumn, gridSize);
                    path = graphe.HamCycle(renderer);
                    pathCounter = 0;
                    if(path.empty()){
                        running = false;//pas de cycle hamiltonien pas d'IA
                    }
                    //
                } 
                else{//on a pas réussi à charger l'image de l'icone du jeu donc on arrête le jeu
                    running = false;
                    std::cout<<"Echec chargement de l'icone du jeu\n";
                }
            }
        }
    }
    else{
        running = false;//si l'initialisation c'est mal passée pas de lancement du jeu
        std::cout<<"Echec lors de l'initialisation\n";
    }
}

void Game:: render(){

    if(!hideHamiltonCycle){
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        SDL_RenderClear(renderer);
        graphe.drawGraph(renderer);//on va visualiser le graphe
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
        /*for (int i = 0; i <= numRow; i++) {
            SDL_RenderDrawLine(renderer,gridSize,(i + 1) * gridSize,(numColumn + 1) * gridSize,(i + 1) * gridSize);
        }

        // 🔹 Lignes verticales
        for (int j = 0; j <= numColumn; j++) {
            SDL_RenderDrawLine(renderer,(j + 1) * gridSize,gridSize,(j + 1) * gridSize,(numRow + 1) * gridSize);
        }*/
        //on dessine la pomme
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 0);//couleur rouge 
        SDL_RenderFillRect(renderer, &appleRect);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);

        for(SDL_Rect snakeBodyPart : snakeBody){
            SDL_RenderFillRect(renderer, &snakeBodyPart);
        }
    }
    if(hideHamiltonCycle){
        SDL_SetRenderDrawColor(renderer, 74, 117, 44, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 175, 215, 70, SDL_ALPHA_OPAQUE);
        SDL_Rect secondtrect = {margin, margin, WIDTH- 2 * margin, HEIGHT - 2 * margin};
        SDL_RenderFillRect(renderer, &secondtrect);

        for(int i = 1; i <= numRow; i++){
                for(int j = 1; j <= numColumn; j++){
                    if((j+i)%2 ==0){
                        SDL_SetRenderDrawColor(renderer, 167, 209, 61, SDL_ALPHA_OPAQUE);
                        SDL_Rect rect = {j*gridSize, i*gridSize, gridSize, gridSize};
                        SDL_RenderFillRect(renderer, &rect);
                    }
                }
        }
            SDL_RenderCopy(renderer, appleTexture, NULL, &appleRect);
            displaySnake(renderer);
    }
    SDL_RenderPresent(renderer);
    
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN:
                switch(event.key.keysym.sym){
                    case SDLK_UP:
                        if(hideHamiltonCycle)
                            hideHamiltonCycle = false;
                        else
                            hideHamiltonCycle = true;
                        break;
                }
                break;
            case SDL_QUIT:
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= fps){
            render();
            afterGraphicTimer = actuelTimer;
        } 
        if(actuelTimer - afterTimer >= moveFps){
            spawnNewApple();
            moveSnake();
            //checkCollision();
            afterTimer = actuelTimer;
        }
        handleEvents();  
    }
}

Game:: ~Game(){
    SDL_DestroyTexture(head_down);
    SDL_DestroyTexture(head_left);
    SDL_DestroyTexture(head_right);
    SDL_DestroyTexture(head_up);
    SDL_DestroyTexture(body_horizontal);
    SDL_DestroyTexture(body_vertical);
    SDL_DestroyTexture(body_bl);
    SDL_DestroyTexture(body_br);
    SDL_DestroyTexture(body_tl);
    SDL_DestroyTexture(body_tr);
    SDL_DestroyTexture(tail_down);
    SDL_DestroyTexture(tail_left);
    SDL_DestroyTexture(tail_right);
    SDL_DestroyTexture(tail_up);
    SDL_DestroyTexture(appleTexture);
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_Quit();
}

void Game::moveSnake(){
    for(int i = snakeBody.size() - 1; i > 0; i--){
        snakeBody[i] = snakeBody[i - 1];//le mouvement du reste du corps
    }
    if(HamiltonienActive){
        int snakeSize = snakeBody.size(); // on a la taille du serpent
        int appleRow = (appleRect.y - margin) / gridSize;
        int appleColumn = (appleRect.x - margin) / gridSize;
        int appleIndex = -1, queueIndex = -1, shortRoadIndex = -1;
        struct Node current = calculateShortRoad();
        //maintenant il nous faut la position dans notre cycle ou il y a la pomme , la queue du serpent et le prochain endroit ou aller
        for(int i = 0; i < path.size(); i++){
            if(path[i].column == appleColumn && path[i].row == appleRow){
                appleIndex = i;
            }
            if(path[i].column == (snakeBody.back().x - margin) / gridSize && path[i].row == (snakeBody.back().y - margin) / gridSize){
                queueIndex = i;
            }
            if(path[i].column == current.column - 1 && path[i].row == current.row - 1){//c'est normale de faire -1 à cause des marges de 40 qu'on ajoute au rect quand on veut afficher les éléments
                shortRoadIndex = i;
            } 
        }

        int N = path.size();
        bool canTakeShortRoad = false;
        if(!(shortRoadIndex == -1 || appleIndex == -1 || queueIndex == -1)){
            if(!(shortRoadIndex >= queueIndex && shortRoadIndex <= pathCounter)){//première condition on ne doit pas être entre la queue et la tête  
                if( shortRoadIndex  <= appleIndex ){//on ne doit pas non plus sauter la pomme ni la queue
                    if(abs(shortRoadIndex - queueIndex)  > snakeSize){//la troisième condition: l'espace entre le raccourci et la queue doit être superieur à celle de la tête avec la queue
                        canTakeShortRoad = true;
                    }
                }
            }
        }
        if(canTakeShortRoad && score < (numColumn * numRow) / 2){ //on utilise ce système tant qu"on a pas encore rempli la moitié de la grille
                pathCounter = shortRoadIndex;
        }
        snakeBody[0].x = (path[pathCounter].column * gridSize) + margin;
        snakeBody[0].y = (path[pathCounter].row * gridSize) + margin;
        pathCounter++;
        if(pathCounter >= path.size() - 1){
            pathCounter = 0;
        }
    }
}

void Game::spawnNewApple(){
    if(snakeBody[0].x == appleRect.x && snakeBody[0].y == appleRect.y){
        snakeBody.push_back(snakeBody.back());//on crée un nouveau corps en se basant sur la position de l'ancienne
        score++;

        bool repeat;
        do{
            repeat = false;
            int min = 1, max = 13;
            appleRect.x = (min + rand() % (max - min + 1)) * gridSize;
            appleRect.y = (min + rand() %(max - min + 1)) * gridSize;

            for(SDL_Rect rect: snakeBody){
                if(rect.x == appleRect.x && rect.y == appleRect.y){
                    repeat = true;
                    break;
                }
            }
            
        }while(repeat); 
    }
}

void Game::checkCollision(){
    for(int i = 1; i < snakeBody.size(); i++){
        if(snakeBody[0].x == snakeBody[i].x && snakeBody[0].y == snakeBody[i].y){//check si le serpent a bouffé sa propre queue
            running = false;
        }
    }
    if(snakeBody[0].x > 520 || snakeBody[0].x < 40 || snakeBody[0].y > 520 || snakeBody[0].y < 40){//si le serpent a quitté l'aire du jeu 
        running = false;
    }
}

void Game::displaySnake(SDL_Renderer *renderer){
    for(int i = 0; i <= snakeBody.size()-1; i++){
        if(i == 0){
                if(snakeBody[i].x > snakeBody[i+1].x){
                    SDL_RenderCopy(renderer, head_right, NULL, &snakeBody[i]);
                }
                else if(snakeBody[i].x < snakeBody[i+1].x){
                    SDL_RenderCopy(renderer, head_left, NULL, &snakeBody[i]);
                }
                else if(snakeBody[i].y < snakeBody[i+1].y){
                    SDL_RenderCopy(renderer, head_up, NULL, &snakeBody[i]);
                }
                else{
                    SDL_RenderCopy(renderer, head_down, NULL, &snakeBody[i]);
                }
            }
        else if(i == snakeBody.size()-1){
                if(snakeBody[i].y > snakeBody[i-1].y) {
                    SDL_RenderCopy(renderer, tail_down, NULL, &snakeBody[i]);
                }
                else if(snakeBody[i].y < snakeBody[i-1].y){
                    SDL_RenderCopy(renderer, tail_up, NULL, &snakeBody[i]);
                }
                else if(snakeBody[i].x > snakeBody[i-1].x){
                    SDL_RenderCopy(renderer, tail_right, NULL, &snakeBody[i]);
                }
                else{
                    SDL_RenderCopy(renderer, tail_left, NULL, &snakeBody[i]);
                }
            }

        else{
            
            int x_previous = (snakeBody[i-1].x - snakeBody[i].x);
            int y_previous = (snakeBody[i-1].y - snakeBody[i].y);
            int x_next = (snakeBody[i].x - snakeBody[i+1].x);
            int y_next = (snakeBody[i].y - snakeBody[i+1].y);
            
            if(snakeBody[i+1].x == snakeBody[i-1].x) {
                    SDL_RenderCopy(renderer, body_vertical, NULL, &snakeBody[i]);
            }
            else if(snakeBody[i+1].y == snakeBody[i-1].y){
                    SDL_RenderCopy(renderer, body_horizontal, NULL, &snakeBody[i]);
            }
            else{
                if (x_previous == -40 && y_next == 40 || y_previous == -40 && x_next == 40){
                    SDL_RenderCopy(renderer, body_tl, NULL, &snakeBody[i]);
                }
                else if( x_previous == -40 && y_next == -40 || y_previous == 40 && x_next == 40){
                    SDL_RenderCopy(renderer, body_bl, NULL, &snakeBody[i]);
                }
                else if(x_previous == 40 && y_next == 40 || y_previous == -40 && x_next == -40){
                    SDL_RenderCopy(renderer, body_tr, NULL, &snakeBody[i]);
                }
                else if(x_previous == 40 && y_next == -40 || y_previous == 40 && x_next == -40){
                    SDL_RenderCopy(renderer, body_br, NULL, &snakeBody[i]);
                }
            }
        }
    }
}

struct Node Game::calculateShortRoad(){
    int appleRow = appleRect.y/ gridSize;
    int appleColumn = appleRect.x / gridSize;

    int headRow = snakeBody[0].y / gridSize;
    int headColumn = snakeBody[0].x  / gridSize;

    float distances[4] = { 99999, 99999, 99999, 99999};
    //la gauche, le haut, la droite, le bas
    distances[0] = abs(appleRow - (headRow - 1)) + abs(appleColumn - headColumn);
    distances[1] = abs(appleRow - headRow) + abs(appleColumn - (headColumn - 1));
    distances[2] = abs(appleRow - (headRow + 1)) + abs(appleColumn - headColumn);
    distances[3] = abs(appleRow - headRow) + abs(appleColumn - (headColumn + 1));

    for(SDL_Rect& rect : snakeBody){
        if((rect.y)/ gridSize == headRow - 1 && (rect.x)  / gridSize == headColumn){
            distances[0] = 99999;
        }
        if((rect.y)/ gridSize == headRow && (rect.x )  / gridSize == headColumn - 1){
            distances[1] = 99999;
        }
        if((rect.y)/ gridSize == headRow + 1 && (rect.x) / gridSize == headColumn){
            distances[2] = 99999;
        }
        if((rect.y) / gridSize == headRow && (rect.x) / gridSize == headColumn + 1){
            distances[3] = 99999;
        }
    }
    if(headRow - 1 < 0){
        distances[0] = 99999;
    }
    if(headColumn - 1 < 0){
        distances[1] = 99999;
    }
    if(headRow + 1 < 0){
        distances[2] = 99999;
    }
    if(headColumn + 1 < 0){
        distances[3] = 99999;
    }

    float min = distances[0];
    int index = 0;
    for(int i = 1; i < 4; i++){
        if(distances[i] <= min){
            min = distances[i];
            index = i;
        }
    }
    struct Node noeud;
    switch (index){
        case 0:
            noeud.row = headRow - 1;
            noeud.column = headColumn;
            break;
        case 1:
            noeud.row = headRow;
            noeud.column = headColumn - 1;
            break;
        case 2:
            noeud.row = headRow + 1;
            noeud.column = headColumn;
            break;
        case 3:
            noeud.row = headRow;
            noeud.column = headColumn + 1;
            break;
        default:
            break;
    }
    return noeud;
}