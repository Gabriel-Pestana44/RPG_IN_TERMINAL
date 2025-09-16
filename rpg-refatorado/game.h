// game.h

#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>

// Classes e Estruturas
// -------------------

// Estrutura para os tipos de prêmios
enum PrizeType {
    HEALTH,
    MANA,
    GOLD
};

class Player {
public:
    // Construtor
    Player(int hp, int mp, int attack, int magicAttack, int defense)
        : hp(hp), mp(mp), level(1), exp(0), gold(0), attack(attack),
          magicAttack(magicAttack), defense(defense) {}

    // Métodos (ações do jogador)
    void takeDamage(int damage);
    void gainExperience(int expAmount);
    void recoverHealth(int amount);
    void recoverMana(int amount);
    void gainGold(int amount);

    // Getters para acessar os atributos
    int getHp() const { return hp; }
    int getMp() const { return mp; }
    int getLevel() const { return level; }
    int getGold() const { return gold; }
    int getAttack() const { return attack; }
    int getMagicAttack() const { return magicAttack; }
    int getDefense() const { return defense; }

private:
    int hp;
    int mp;
    int level;
    int exp;
    int gold;
    int attack;
    int magicAttack;
    int defense;
};

class Enemy {
public:
    // Construtor
    Enemy(const std::string& name, int hp, int attack, int defense, int expReward, const std::string& asciiArt)
        : name(name), hp(hp), attack(attack), defense(defense), expReward(expReward), asciiArt(asciiArt) {}

    // Métodos
    void takeDamage(int damage);
    int getHp() const { return hp; }
    int getAttack() const { return attack; }
    int getDefense() const { return defense; }
    int getExpReward() const { return expReward; }
    std::string getName() const { return name; }
    std::string getAsciiArt() const { return asciiArt; }

private:
    std::string name;
    int hp;
    int attack;
    int defense;
    int expReward;
    std::string asciiArt;
};

// Funções de Jogo
// --------------
void limpar_tela();
void printSlowly(const std::string& text, int delay_ms);
void startCombat(Player& player);
PrizeType getRandomPrize();

// Funções de Mapa
// ---------------
std::vector<std::vector<char>> loadMap();
void drawMap(const std::vector<std::vector<char>>& map, int playerX, int playerY);
bool checkRandomEncounter();

// Variáveis e Constantes
// ----------------------
extern int playerX;
extern int playerY;
extern Player mainPlayer; // Instância da classe Player

const std::string MAP_DESIGN[] = {
    "####################",
    "#........#.........P",
    "#........#.........P",
    "#..####..#####.....#",
    "#..#..#......#.....#",
    "#..#..#......#.....#",
    "#..#..#......#.....#",
    "#..#..#......#.....#",
    "#..................#",
    "####################"
};

const int MAP_HEIGHT = 10;
const int MAP_WIDTH = 20;

#endif