#include "Graph.h"

void Graph::initialise_graph(int numRow, int numColumn, int gridSize){
    this->gridSize = gridSize;
    this->numRow = numRow;
    numCol = numColumn;
    margin = gridSize + gridSize / 2;
    //on va maintenant initialiser notre verteur de sommets
    for(int i = 0; i < numRow; i++){
        for(int j = 0; j < numColumn; j++){
            vertex.push_back({i * numColumn + j, {}, i, j});
        }
    }
    for(int i = 0; i < vertex.size(); i++){//c'est ici qu'on va initialiser les suivants de chaque vertex
        int id = vertex[i].ID;//on recupère l'ID du vertex en question
        int row = vertex[i].row;//on recupère la ligne du vertex
        int column = vertex[i].column;//on recupère également la colonne du vertex
        //on verifie qu'on ne va pas excéder la limite de la grille
        //dans l'ordre on ajoute d'abord la gauche, le haut, la droite et le bas
        if(!(column == 0)){ //le sommet ne doit pas être de la première colonne
            vertex[i].nextVertex.push_back(id - 1);//le premier sommet est celui qui se trouve à sa gauche
        }
        if(!(row == 0)){//les sommets de la première ligne n'ont pas de sommets suivants en haut
            vertex[i].nextVertex.push_back(id - numColumn);//on soustrait au nombre de colonnes pour correspondre à l'ID au dessus
        }
        if(!(column + 1 == numColumn)){//les sommets de la dernière colonne n'ont pas de sommets suivants à leur droite
            vertex[i].nextVertex.push_back(id + 1);//on soustrait au nombre de colonnes pour correspondre à l'ID au dessus
        }
        if(!(row + 1 == numRow)){//les sommets de la dernière ligne n'ont pas eux aussi de sommets suivants en bas
            vertex[i].nextVertex.push_back(id + numColumn);//on soustrait au nombre de colonnes pour correspondre à l'ID au dessus
        }
    }
}

void Graph::reinitialise(){
    vertex.clear();
    subGraph.clear();
    //on va maintenant initialiser notre verteur de sommets
    for(int i = 0; i < numRow; i++){
        for(int j = 0; j < numCol; j++){
            vertex.push_back({i * numCol + j, {}, i, j});
        }
    }
    for(int i = 0; i < vertex.size(); i++){//c'est ici qu'on va initialiser les suivants de chaque vertex
        int id = vertex[i].ID;//on recupère l'ID du vertex en question
        int row = vertex[i].row;//on recupère la ligne du vertex
        int column = vertex[i].column;//on recupère également la colonne du vertex
        //on verifie qu'on ne va pas excéder la limite de la grille
        //dans l'ordre on ajoute d'abord la gauche, le haut, la droite et le bas
        if(!(column == 0)){ //le sommet ne doit pas être de la première colonne
            vertex[i].nextVertex.push_back(id - 1);//le premier sommet est celui qui se trouve à sa gauche
        }
        if(!(row == 0)){//les sommets de la première ligne n'ont pas de sommets suivants en haut
            vertex[i].nextVertex.push_back(id - numCol);//on soustrait au nombre de colonnes pour correspondre à l'ID au dessus
        }
        if(!(column + 1 == numCol)){//les sommets de la dernière colonne n'ont pas de sommets suivants à leur droite
            vertex[i].nextVertex.push_back(id + 1);//on soustrait au nombre de colonnes pour correspondre à l'ID au dessus
        }
        if(!(row + 1 == numRow)){//les sommets de la dernière ligne n'ont pas eux aussi de sommets suivants en bas
            vertex[i].nextVertex.push_back(id + numCol);//on soustrait au nombre de colonnes pour correspondre à l'ID au dessus
        }
    }
}

void Graph::drawGraph(SDL_Renderer *renderer){//on va dessinser les sommets ainsi que les arrêtes
    //la couleur qu'on va utiliser pour dessiner les sommets
    SDL_SetRenderDrawColor(renderer, 115, 176, 201, 255);
    for(struct Vertex vert : vertex){
        int abs = vert.column * gridSize + margin - 5;
        int ord = vert.row * gridSize + margin - 5;
        SDL_Rect rect = {abs, ord, 10, 10};
        SDL_RenderFillRect(renderer, &rect);
        for(int next : vert.nextVertex){
            SDL_RenderDrawLine(renderer,vert.column * gridSize + margin, vert.row *  gridSize + margin, vertex[next].column * gridSize + margin, vertex[next].row * gridSize + margin);
        }
    }
}

int Graph:: getVertexToDeletePosition(int currentVertexID){
    bool canContinue = true;
    int position;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, 3);
    int tryCount = 0;

    do{//c'est pour éviter d'avoir des sommets isolés en ne supprimant pas dès le début les arêtes qui reliés au sommets ayant uniquement 2 voisins
        //std::cout<<"je rentre dans le do while\n";

        position = distrib(gen);//on va juste faire appel à l'aléatoire pour supprimer une arrête au hasard
        if(position >= vertex[currentVertexID].nextVertex.size()){
            continue;//on rique d'accéder à une valeur de la taille de nextvertex ce qui peut provoquer une crash
        }
  
        int vertexId = vertex[currentVertexID].nextVertex[position];
        if(vertex[vertexId].nextVertex.size() > 2){//puisqu'on supprime pour les sommets de degré 3 et 4
            canContinue = false;
        }
        //std::cout<<"la valeur de position: "<<position<<"\n";

        tryCount++;
 
    }while(canContinue && tryCount < max_iter);
    return position;
}

void Graph::DeleteVertexWithSurplus(int limit){
    // Pour chaque sommet concerné
    for (struct Vertex& vert : vertex) {
        if(vert.nextVertex.size() > limit){
            // Réduire à 2 voisins
            while (vert.nextVertex.size() > 2){

                int vertexToDelete = getVertexToDeletePosition(vert.ID);

                // Vérifier l'indice
                if (vertexToDelete < 0 || vertexToDelete >= vert.nextVertex.size()){
                    vertexToDelete = getVertexToDeletePosition(vert.ID); // si mauvais index, on réessaie
                }
                int vertexToDeleteId = vert.nextVertex[vertexToDelete];

                // Supprimer du vecteur du sommet courant
                for(int k = vert.nextVertex.size() - 1; k >=0; k--){
                    if(k == vertexToDelete){
                        vert.nextVertex.erase(vert.nextVertex.begin() + k);
                    }
                }
                // Supprimer le sommet courant de la liste du sommet voisin
                if (vertexToDeleteId >= 0 && vertexToDeleteId < vertex.size()) {
                    auto& neighborVec = vertex[vertexToDeleteId].nextVertex;neighborVec.erase(std::remove(neighborVec.begin(), neighborVec.end(), vert.ID),neighborVec.end());
                }
            }
        }
    }
}

void Graph::DeleteVertex(){
    // Pour chaque sommet concerné
    for (struct Vertex& vert : vertex) {//on parcourt les vertex
        int count = 0;
        while(vert.nextVertex.size() > 2 && count < 100){//tant que ne nombre de suivant de ce vertex sera supérieur à 2
            for(int i = 0; i < vert.nextVertex.size(); i++){//on parcourt la liste de suivant du vertex actuel
                int vertexId = vert.nextVertex[i];//ça c'est l'ID du vertex qu'on cherche à supprimer
                if(vertex[vertexId].nextVertex.size() == 2){//si ce vertex suivant à uniquement 2 suivants on ne le supprime on continue au prochain suivant
                    continue;
                }
                else{
                    //dans le cas contraire on a le bon ID qu'on peut supprimer hein
                    vert.nextVertex.erase(vert.nextVertex.begin() + i);//on supprime donc ce suivant
                    vertex[vertexId].nextVertex.erase(std::remove(vertex[vertexId].nextVertex.begin(), vertex[vertexId].nextVertex.end(), vert.ID),vertex[vertexId].nextVertex.end());//on supprime aussi notre ID du tableau de suivant du vertex qu'on a supprimé
                    break;//on arrête l'exécution de la boucle tout simplement pour éviter de supprimer plus d'éléments; dans le cas ou il faut faire 2 suppressions, la boucle while va s'en charger
                }
            }
            count++;
        }
    }
}

std::vector<int> Graph::foundSubGraph(int beginVertex){
    //on commence par d'abord parcourir notre vecteur de sommets
    /*on crée d'abord le premier cycle*/
    std::vector<int> cycle;
    cycle.push_back(beginVertex);
    cycle.push_back(vertex[beginVertex].nextVertex[0]);
    int count = 0;
    bool moved = false;
    while(cycle.front() != cycle.back() && count < numCol*numRow + 10){
        for(int i = 0; i < vertex[cycle.back()].nextVertex.size(); i++ ){
            if(cycle[cycle.size() - 2] != vertex[cycle.back()].nextVertex[i]){
                cycle.push_back(vertex[cycle.back()].nextVertex[i]);
                moved = true;
                break;
            }
        }
        count++;
    }
    return cycle;
    /**/
}

int Graph :: createAllSubGraph(){
    subGraph.clear();
    subGraph.push_back(foundSubGraph(0));//on commence d'abord par créer le premier cycle
    bool isInCycle;
    for(int i = 0; i < vertex.size(); i++){
        isInCycle = false;
        //on s'assure que le vertex n'est pas déjà dans un cycle
        for(int j = 0; j < subGraph.size(); j++){
            for(int k = 0; k < subGraph[j].size(); k++){
                //on s'assure que le vertex n'est pas encore dans un cyle
                if(vertex[i].ID == subGraph[j][k]){
                    isInCycle = true;
                    break;
                } 
            }
            if(isInCycle)
                break;
        }
        if(!isInCycle){
            subGraph.push_back(foundSubGraph(vertex[i].ID));
        }
    }
    return subGraph.size();
}

void Graph:: destroyer(){
    std::vector<int> path;
    for(struct Vertex& vert : vertex){
        path.clear();//toujours reintialiser le chemin
        //il ne faut pas que le vecteur soit déjà dans la liste des sous graphes
        bool isPresent = false;
        for(int i = 0; i < subGraph.size(); i++){
            for(int j = 0; j < subGraph[i].size(); j++){
                if(subGraph[i][j] == vert.ID){
                    isPresent = true;
                    break;
                }
            }
            if(isPresent){
                break;
            }
        }
        if(isPresent){
            continue;
        }
        if(vert.nextVertex.size() == 1){//le premier élément qui a un seul suivant, bingo
            path.push_back(vert.ID);//on l'ajoute
            path.push_back(vert.nextVertex.back());//on ajoute aussi son suivant immédiatement
            while(vertex[path.back()].nextVertex.size() != 1){//tant que le dernier élément de path n'aura pas un nombres de suivants égale à 1 on continue
                for(int i = 0; i < vertex[path.back()].nextVertex.size(); i++ ){
                    if(path[path.size() - 2] != vertex[path.back()].nextVertex[i]){
                        path.push_back(vertex[path.back()].nextVertex[i]);
                        break;
                    }
                }
            }
        }
        if(!path.empty()){//si path n'est pas vide on l'ajoute aux autres sous graphes
            subGraph.push_back(path);
        }
    }
}

int Graph :: foundConnector(int x, int y){
    bool connectorFound = false;
    for(int i = 0; i< subGraph[x].size(); i++){
        for(int j = 0; j < subGraph[y].size(); j++){
            //std::cout<<"debogage 1\n";
            //le premier cas si 2 sommets du premier graphe et 2 sommets du second graphe sont parallèles verticalement
            //si on ne sort pas de la limite
            if(subGraph[x][i] + 1 == subGraph[y][j + 1] && subGraph[x][i + 1] + 1 == subGraph[y][j] && vertex[subGraph[x][i]].row == vertex[subGraph[y][j + 1]].row){
                if(!connectorFound){
                        //il existent un connecteur
                    for(int id = 0; id < vertex.size(); id++){
                        if(vertex[id].ID == subGraph[x][i]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j + 1]);
                        }
                        if(vertex[id].ID == subGraph[x][i + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j]);
                        }
                        if(vertex[id].ID == subGraph[y][j]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i + 1]);
                        }
                        if(vertex[id].ID == subGraph[y][j + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i]);
                        }
                    }
                    connectorFound = true;
                }
            }
            if(subGraph[x][i] + 1 == subGraph[y][j] && subGraph[x][i + 1] + 1 == subGraph[y][j + 1] && vertex[subGraph[x][i]].row == vertex[subGraph[y][j]].row){
                if(!connectorFound){
                        //il existent un connecteur
                    for(int id = 0; id < vertex.size(); id++){
                        if(vertex[id].ID == subGraph[x][i]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j]);
                        }
                        if(vertex[id].ID == subGraph[x][i + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j + 1]);
                        }
                        if(vertex[id].ID == subGraph[y][j]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i]);
                        }
                        if(vertex[id].ID == subGraph[y][j + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i + 1]);
                        }
                    }
                    connectorFound = true;
                }
            }
            if(subGraph[x][i] - 1 == subGraph[y][j + 1] && subGraph[x][i + 1] - 1 == subGraph[y][j] && vertex[subGraph[x][i]].row == vertex[subGraph[y][j + 1]].row){
                if(!connectorFound){
                        //il existent un connecteur
                    for(int id = 0; id < vertex.size(); id++){
                        if(vertex[id].ID == subGraph[x][i]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j + 1]);
                        }
                        if(vertex[id].ID == subGraph[x][i + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j]);
                        }
                        if(vertex[id].ID == subGraph[y][j]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i + 1]);
                        }
                        if(vertex[id].ID == subGraph[y][j + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i]);
                        }
                    }
                    connectorFound = true;
                }
            }
            
            if(subGraph[x][i] + numCol == subGraph[y][j + 1] && subGraph[x][i + 1] + numCol == subGraph[y][j]){
                if(!connectorFound){
                    for(int id = 0; id < vertex.size(); id++){
                        if(vertex[id].ID == subGraph[x][i]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j + 1]);
                        }
                        if(vertex[id].ID == subGraph[x][i + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j]);
                        }
                        if(vertex[id].ID == subGraph[y][j]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i + 1]);
                        }
                        if(vertex[id].ID == subGraph[y][j + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i]);
                        }
                    }
                    connectorFound = true;
                }
            }
            if(subGraph[x][i] - numCol == subGraph[y][j + 1] && subGraph[x][i + 1] - numCol == subGraph[y][j]){
                if(!connectorFound){
                    for(int id = 0; id < vertex.size(); id++){
                        if(vertex[id].ID == subGraph[x][i]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j + 1]);
                        }
                        if(vertex[id].ID == subGraph[x][i + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j]);
                        }
                        if(vertex[id].ID == subGraph[y][j]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i + 1]);
                        }
                        if(vertex[id].ID == subGraph[y][j + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i]);
                        }
                    }
                    connectorFound = true;
                }
            }
            if(subGraph[x][i] + numCol == subGraph[y][j] && subGraph[x][i + 1] + numCol == subGraph[y][j + 1]){
                if(!connectorFound){
                    for(int id = 0; id < vertex.size(); id++){
                        if(vertex[id].ID == subGraph[x][i]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j]);
                        }
                        if(vertex[id].ID == subGraph[x][i + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[x][i]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[y][j + 1]);
                        }
                        if(vertex[id].ID == subGraph[y][j]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j + 1]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i]);
                        }
                        if(vertex[id].ID == subGraph[y][j + 1]){
                            vertex[id].nextVertex.erase(std::remove(vertex[id].nextVertex.begin(), vertex[id].nextVertex.end(), subGraph[y][j]),vertex[id].nextVertex.end());
                            vertex[id].nextVertex.push_back(subGraph[x][i + 1]);
                        }
                    }
                    connectorFound = true;
                }
            }
        }
        //std::cout<<"debogage 2\n";
    }
    if(connectorFound){
        subGraph.clear();//on doit d'abord supprimer l'ancien subgrah
        createAllSubGraph();//puis on recrée le nouveau
    }
    return subGraph.size();//on recalcule à nouveau le sous graphe et on retourne le nombre de sous graphe qui contien subgraphe
}

bool Graph::foundHamiltonCycle(SDL_Renderer *renderer, bool whatToUse){
    if(!whatToUse)
        DeleteVertexWithSurplus(2);//suppresion des dégres 3 maintenant
    else
        DeleteVertex();
    createAllSubGraph();
    int count = 0;
    while(subGraph.size() != 1 && count < max_iter){//tant qu'on aura pas lier toutes les cycles entre elles, on ne continue pas
        for(int i = 1; i < subGraph.size(); i++){
            foundConnector(0, i );
        }
        count++;
    }
    //destroyer();
    if(subGraph.size() == 1){
        return true;
    }
    return false;
}
std::vector<struct Vertex> Graph::HamCycle(SDL_Renderer *renderer){
    int iter = 0;
    bool running = false;
    std::vector<struct Vertex> path;
    running = foundHamiltonCycle(renderer, false); 
    int count = 0;
    while(!running && count < max_iter){
        //on va utiliser la 2 option
        reinitialise();//reecre le grille
        running = foundHamiltonCycle(renderer, false);
        count++;
        std::cout<<count<<"\n";
    }

    if(subGraph.size() == 0){
        return {};//on retourne un ensemble vide si subgraph a un probblème
    }
    for(int i = 0; i < subGraph[0].size(); i++){
            for(struct Vertex vert : vertex){
                if(vert.ID == subGraph[0][i]){
                    path.push_back(vert);
                }
            }
        }
    return path;
}


