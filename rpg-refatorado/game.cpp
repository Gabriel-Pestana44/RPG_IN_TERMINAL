// game.cpp

#include "game.h"
#include <cstdlib>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
#include <random>

// Definição das variáveis globais
int playerX = 1;
int playerY = 1;
Player mainPlayer(100, 50, 10, 15, 5); // Instância global do jogador

// Implementação dos métodos da classe Player
void Player::takeDamage(int damage) {
    hp -= damage;
    if (hp < 0) hp = 0;
}

void Player::gainExperience(int expAmount) {
    exp += expAmount;
    // Lógica para subir de nível pode ser adicionada aqui
}

void Player::recoverHealth(int amount) {
    hp += amount;
    if (hp > 100) hp = 100;
}

void Player::recoverMana(int amount) {
    mp += amount;
    if (mp > 50) mp = 50;
}

void Player::gainGold(int amount) {
    gold += amount;
}

// Implementação dos métodos da classe Enemy
void Enemy::takeDamage(int damage) {
    hp -= damage;
    if (hp < 0) hp = 0;
}

// Funções de Jogo
void displayCombatStats(const Player& player, const Enemy& enemy) {
    limpar_tela();
    std::cout << enemy.getAsciiArt() << std::endl;
    std::cout << "-----------------------------------" << std::endl;
    std::cout << enemy.getName() << std::endl;
    std::cout << "HP: " << enemy.getHp() << std::endl;
    std::cout << "-----------------------------------" << std::endl;
    std::cout << "SUAS STATS:" << std::endl;
    std::cout << "HP: " << player.getHp() << " | MP: " << player.getMp() << std::endl;
    std::cout << "Nivel: " << player.getLevel() << std::endl;
    std::cout << "-----------------------------------" << std::endl;
}

void startCombat(Player& player) {
    // Cria uma instância do inimigo usando o construtor
    Enemy enemy("Goblin", 30, 8, 3, 20, "   /\\_/\\  \n  ( o.o ) \n   > ^ <  ");

    bool playerTurn = true;
    while (player.getHp() > 0 && enemy.getHp() > 0) {
        displayCombatStats(player, enemy);
        if (playerTurn) {
            // Lógica do turno do jogador
            std::cout << "O que voce faz?" << std::endl;
            std::cout << "1. Atacar" << std::endl;
            char choice;
            std::cin >> choice;

            if (choice == '1') {
                std::cout << "Escolha o tipo de ataque:" << std::endl;
                std::cout << "1. Magia (consome MP)" << std::endl;
                std::cout << "2. Esgrima (nao consome MP)" << std::endl;
                char attackChoice;
                std::cin >> attackChoice;

                int damage = 0;
                if (attackChoice == '1' && player.getMp() >= 10) {
                    damage = player.getMagicAttack() - enemy.getDefense();
                    player.recoverMana(-10); // Reduz MP
                    printSlowly("Voce usou magia! O inimigo sofreu " + std::to_string(damage) + " de dano.", 50);
                } else if (attackChoice == '2') {
                    damage = player.getAttack() - enemy.getDefense();
                    printSlowly("Voce usou esgrima! O inimigo sofreu " + std::to_string(damage) + " de dano.", 50);
                } else {
                    printSlowly("MP insuficiente para magia ou escolha invalida. Voce perdeu a vez.", 50);
                    damage = 0;
                }
                
                if (damage > 0) {
                    enemy.takeDamage(damage);
                }
            } else {
                printSlowly("Opcao invalida.", 50);
            }
        } else { // Turno do inimigo
            int damage = enemy.getAttack() - player.getDefense();
            if (damage < 0) damage = 0;
            player.takeDamage(damage);
            printSlowly("O " + enemy.getName() + " atacou! Voce sofreu " + std::to_string(damage) + " de dano.", 50);
        }
        playerTurn = !playerTurn;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    if (player.getHp() <= 0) {
        limpar_tela();
        printSlowly("GAME OVER!", 100);
        std::cout << "Pressione ENTER para sair." << std::endl;
        std::cin.ignore(10000, '\n');
        std::cin.get();
        exit(0);
    } else {
        limpar_tela();
        printSlowly("Voce derrotou o " + enemy.getName() + "!", 50);
        player.gainExperience(enemy.getExpReward());
        
        // Sorteio do prêmio
        PrizeType prize = getRandomPrize();
        if (prize == HEALTH) {
            int healthRecovered = rand() % 20 + 10;
            player.recoverHealth(healthRecovered);
            printSlowly("Voce encontrou um Frango e recuperou " + std::to_string(healthRecovered) + " de HP!", 50);
        } else if (prize == MANA) {
            int manaRecovered = rand() % 15 + 5;
            player.recoverMana(manaRecovered);
            printSlowly("Voce encontrou uma Pocao e recuperou " + std::to_string(manaRecovered) + " de MP!", 50);
        } else {
            int goldEarned = rand() % 50 + 20;
            player.gainGold(goldEarned);
            printSlowly("Voce encontrou Ouro e ganhou " + std::to_string(goldEarned) + " de gold!", 50);
        }

        std::cout << "Pressione ENTER para continuar..." << std::endl;
        std::cin.ignore(10000, '\n');
        std::cin.get();
    }
}

// Funções do mapa e utilitários
// ... (Mantenha as funções loadMap, drawMap, limpar_tela, checkRandomEncounter e getRandomPrize) ...
std::vector<std::vector<char>> loadMap() {
    std::vector<std::vector<char>> map(MAP_HEIGHT, std::vector<char>(MAP_WIDTH));
    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            map[y][x] = MAP_DESIGN[y][x];
        }
    }
    return map;
}

void drawMap(const std::vector<std::vector<char>>& map, int playerX, int playerY) {
    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            if (x == playerX && y == playerY) {
                std::cout << '@';
            } else {
                std::cout << map[y][x];
            }
            std::cout << " ";
        }
        std::cout << std::endl;
    }
}

void limpar_tela() {
    for (int i = 0; i < 50; ++i) std::cout << std::endl;
}

bool checkRandomEncounter() {
    return (rand() % 100) < 20;
}

void printSlowly(const std::string& text, int delay_ms) {
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
    }
    std::cout << std::endl;
}

PrizeType getRandomPrize() {
    int chance = rand() % 100;
    if (chance < 15) {
        return MANA;
    } else if (chance < 70) {
        return HEALTH;
    } else {
        return GOLD;
    }
}