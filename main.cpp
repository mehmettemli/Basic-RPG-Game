#include <iostream>
#include <string>
#include <unistd.h>
#include <ctime>
#include <cstdlib>

class Player {
public:
    std::string name;
    int health;
    int maxHealth;
    int gold;
    bool hasIronSword;
    bool hasLeatherArmor;
    int level;
    int xp;

    Player() {
        health = 100;
        maxHealth = 100;
        gold = 30;
        level = 1;
        xp = 0;
        hasIronSword = false;
        hasLeatherArmor = false;
    }

    void takeDamage(int damage) {
        health -= damage;
        if (health < 0) health = 0;
    }

    void heal(int amount) {
        health += amount;
        if (health > maxHealth) health = maxHealth;
    }

    int gainXp() {
        int miktar = std::rand() % 21 + 30; 
        xp += miktar;

        if (xp >= 100) {
            level++;
            maxHealth += 20;
            health = maxHealth; 
            xp -= 100;
            std::cout << "\n*** LEVEL UP! You are now Level " << level << " ***\n";
            sleep(1);
        }
        return miktar;
    }
};

class Monster {
public:
    std::string name;
    int health;
    int maxDamage;
    int minDamage;

    Monster(std::string n, int h, int minD, int maxD) {
        name = n;
        health = h;
        minDamage = minD;
        maxDamage = maxD;
    }

    void takeDamage(int damage) {
        health -= damage;
        if (health < 0) health = 0;
    }
};

Player player1;

void HUD();
void startCombat();
void market();

int main() {
    std::srand(std::time(0));
    system("clear");
    std::cout << "Welcome to the Legend of C++ !!!\n";
    sleep(2);
    system("clear");
    std::cout << "Enter your hero's name: ";
    std::cin >> player1.name;
    sleep(1);
    
    HUD();
     
    return 0;
}

void HUD() {
    int request = 0;
    int diceExplore = 0; 

    while (request != 5) { 
        if (player1.health <= 0) {
            system("clear");
            std::cout << "GAME OVER! " << player1.name << " has fallen...\n";
            sleep(3);
            break;
        }

        system("clear");
        std::cout << "--- " << player1.name << " (Lv." << player1.level << ") --- HP: " 
                  << player1.health << "/" << player1.maxHealth 
                  << " --- Gold: " << player1.gold << " --- XP: " << player1.xp << "/100 ---\n";
        
        std::cout << "\n1. Explore the map\n";
        std::cout << "4. Visit Market\n";
        std::cout << "5. Save and Quit\n";
        std::cout << "\nEnter choice: ";
        std::cin >> request;

        if (request == 5) break; 

        switch (request) {
            case 1:
                system("clear");
                std::cout << "Exploring the wild...\n";
                sleep(1);
                diceExplore = std::rand() % 3 + 1; 

                switch (diceExplore) {
                    case 1:
                        std::cout << "You found a glowing potion! (+15 HP)\n";
                        player1.heal(15);
                        break;
                    case 2:
                        std::cout << "You found a lost pouch! (+10 Gold)\n";
                        player1.gold += 10;
                        break;
                    case 3:
                        std::cout << "Something moves in the shadows...\n";
                        sleep(1);
                        startCombat();
                        break;
                }
                sleep(2); 
                break;
            case 4:
                market();
                break;
            default:
                break;
        }
    }
}

void startCombat() {
    int monsterType = std::rand() % 3 + 1;
    Monster* currentMonster;

    if (monsterType == 1) currentMonster = new Monster("Goblin", 30, 3, 7);
    else if (monsterType == 2) currentMonster = new Monster("Orc Warrior", 60, 8, 15);
    else currentMonster = new Monster("Ancient Dragon", 120, 15, 25);

    std::cout << "A wild " << currentMonster->name << " appeared!\n";
    sleep(2);

    while (currentMonster->health > 0 && player1.health > 0) {
        system("clear");
        std::cout << "Hero: " << player1.health << " HP | " << currentMonster->name << ": " << currentMonster->health << " HP\n";
        std::cout << "\n1. Punch\n2. Iron Sword\n";
        std::cout << "\nChoose your attack: ";
        int combatInput;
        std::cin >> combatInput;

        int baseDamage = 0;
        bool validAttack = false;

        if (combatInput == 1) {
            baseDamage = std::rand() % 5 + 2;
            validAttack = true;
        } else if (combatInput == 2 && player1.hasIronSword) {
            baseDamage = std::rand() % 10 + 10;
            validAttack = true;
        } else {
            std::cout << "Invalid move or missing sword!\n";
            sleep(1);
        }

        if (validAttack) {
            if (std::rand() % 10 == 0) { 
                baseDamage *= 2;
                std::cout << "CRITICAL STRIKE!\n";
            }
            currentMonster->takeDamage(baseDamage);
            std::cout << "You dealt " << baseDamage << " damage!\n";
            sleep(1);
        }

        if (currentMonster->health > 0) {
            int mDamage = std::rand() % (currentMonster->maxDamage - currentMonster->minDamage + 1) + currentMonster->minDamage;
            player1.takeDamage(mDamage);
            std::cout << currentMonster->name << " attacks for " << mDamage << " damage!\n";
            sleep(2);
        }
    }

    if (player1.health > 0) {
        int g = std::rand() % 15 + 10;
        player1.gold += g;
        std::cout << "\nVictory! Gained " << g << " Gold and " << player1.gainXp() << " XP.\n";
    }
    
    delete currentMonster; 
    sleep(2);
}

void market() {
    int shopInput = 0;
    system("clear");
    std::cout << "--- MARKET --- Gold: " << player1.gold << "\n";
    std::cout << "1. Iron Sword (High Damage) - 20 Gold\n";
    std::cout << "2. Leather Armor (+20 Max HP) - 30 Gold\n";
    std::cout << "5. Leave\n";
    std::cout << "\nPurchase: ";
    std::cin >> shopInput;

    if (shopInput == 1) {
        if (!player1.hasIronSword && player1.gold >= 20) {
            player1.hasIronSword = true;
            player1.gold -= 20;
            std::cout << "Equipped Iron Sword!\n";
        } else std::cout << "Cannot buy that.\n";
    } else if (shopInput == 2) {
        if (!player1.hasLeatherArmor && player1.gold >= 30) {
            player1.hasLeatherArmor = true;
            player1.maxHealth += 20;
            player1.health = player1.maxHealth;
            player1.gold -= 30;
            std::cout << "Equipped Leather Armor!\n";
        } else std::cout << "Cannot buy that.\n";
    }
    sleep(2);
}