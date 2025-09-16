// main.cpp

#include "game.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <chrono>
#include <thread>

extern int playerX;
extern int playerY;
extern Player mainPlayer;

int main() {
    srand(time(0));
    std::vector<std::vector<char>> gameMap = loadMap();
    char input;
    
    std::cout << "Pressione 'w', 'a', 's', 'd' para se mover. 'q' para sair." << std::endl;

    while (true) {
        drawMap(gameMap, playerX, playerY);
        std::cout << "O que voce faz? ";
        std::cin >> input;

        int newX = playerX;
        int newY = playerY;

        switch (input) {
            case 'w': newY--; break;
            case 's': newY++; break;
            case 'a': newX--; break;
            case 'd': newX++; break;
            case 'q': return 0;
            default: continue;
        }

        if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT && gameMap[newY][newX] != '#') {
            playerX = newX;
            playerY = newY;
            
            if ((playerX == 19) && (playerY == 1 || playerY == 2)) {
                limpar_tela();
                std::cout << "VOCE SALVOU A PRINCESA!" << std::endl;
                std::cout << "Fim de jogo." << std::endl;
                return 0;
            }

            if (checkRandomEncounter()) {
                printSlowly("Um inimigo selvagem apareceu!", 75);
                std::cout << "Pressione ENTER para continuar..." << std::endl;
                
                std::cin.ignore(10000, '\n');
                std::cin.get();
                
                startCombat(mainPlayer);
            }
        }
        limpar_tela();
    }

    return 0;
}