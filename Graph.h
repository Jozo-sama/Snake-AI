#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
#include <vector>
#include <SDL.h>
#include <random>
#include <algorithm>
#include <unordered_map>

    struct Vertex{
        int ID;//pour identifier chaque sommet
        std::vector <int> nextVertex;//contient les ID des prochains vertex
        int row;//la ligne ou se trouve le vertex
        int column;//la colonne ou se trouve le vertex
    };

    class Graph{
        public:
            void initialise_graph(int numRow, int numColumn, int gridSize);//constructeur de la classe qui prend en paramètres le nombre de lignes et de colonne de la grille
            void reinitialise();
            void drawGraph(SDL_Renderer *renderer);//cette méthode va se charger de dessiner les sommets avec les arrêtes
            bool foundHamiltonCycle(SDL_Renderer *renderer, bool whatToUse);//cette méthode va calculer le cycle hamiltonien
            std::vector<struct Vertex> HamCycle(SDL_Renderer *renderer);
            void DeleteVertexWithSurplus(int limit);//cette méthode supprimer les sommets de degre 3 et 4
            void DeleteVertex();
            std::vector<int> foundSubGraph(int beginVertex);//cette méthode va retrouver tous les sous graphes
            int createAllSubGraph();
            int getVertexToDeletePosition(int currentVertexID);//verifie si on pet supprimer le vertex en question de la liste des suivants
            int foundConnector(int x, int y);//cette méthode trouve le lieu de connexion entre 2 sous graphes
            void destroyer();//trouver les chemins
        private:
            std::vector<struct Vertex> vertex;//le vecteur de vertexs
            int gridSize, margin = 0, numCol, numRow;
            std::vector<std::vector<int>> subGraph;//il va contenir les sous graphes qu'on a obtenu après avoir supprimés les sommets de degré 3 et 4
            bool stop = false;
            int max_iter = 1000;//pour limiter le nombre d'itérations
    };

#endif