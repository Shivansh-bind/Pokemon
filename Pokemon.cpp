#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

struct PokemonSpecies {
    string name;
    int baseHP;
    int baseAttack;
    int baseDefense;
    int baseSpecial;
    int baseSpeed;

};

struct ivs{
    int HP;
    int attack;
    int defense;
    int special;
    int speed;
};

PokemonSpecies PIKACHU = {
    "Pikachu",
    35,
    55,
    40,
    50,
    90
};

PokemonSpecies MEW = {
    "Mew",
    100,
    100,
    100,
    100,
    100
};


// Class Pokemon
//
//
class pokemon{
    public:
    const PokemonSpecies& species;
    pokemon(const PokemonSpecies& sp,string nickname ,int lvl);
    ivs iv;
    string nickname;
    int currentHP;
    int level;
    int getMaxHP() const;
    int getAttack() const;
    int getDefense() const;
    int getSpecial() const;
    int getSpeed() const;
    void summary();
    void showstats(void);
};

// class player
//
//

class player{
    string name;
    //TODO: Limit team to 6 pokemon
    vector<pokemon> team;
    vector<pokemon>PCstorage;
    public:
        player(string tag);
        void addpokemon(pokemon p);
        void showteam();
        void showPC();
};

player::player(string tag){
    name = tag;
}

void player::addpokemon(pokemon p){
    if (team.size() < 6 )
        team.push_back(p);
    else
        PCstorage.push_back(p);
}

void player::showteam(){
    cout << endl << "X---X---Player Stats---X---X" << endl;
    cout << "Player Name: " << name << endl;
    for(int i = 0; i < team.size(); i++){
        cout << "[" << (i + 1 ) << "]";
        team[i].summary();
    }
    cout << endl<< "X---X---X------X---X---X---X" << endl;
}
void player::showPC(){
    cout << endl << "WELCOME TO THE PC" << endl;
    for(int i = 0; i < PCstorage.size(); i++){
        cout << "[" << (i+1) << "]";
        PCstorage[i].summary();
    }    
    cout << endl << "Thanks you for using the PC" << endl;
}

//POKEMON constructor

pokemon::pokemon(const PokemonSpecies& sp,string nickname ,int lvl)
: species(sp), level(lvl), nickname(nickname)
{
    iv.HP = rand() % 32;
    iv.attack = rand() % 32;
    iv.defense = rand() % 32;
    iv.speed = rand() % 32;
    iv.special = rand() % 32;
    currentHP = getMaxHP();
}

// All the getter functions

int pokemon::getMaxHP() const {
    int result = (species.baseHP + iv.HP) * level / 10 + 10;
    return result;
}

int pokemon::getAttack() const {
    int result = (species.baseAttack + iv.attack) * level / 10 + 10;
    return result;
}

int pokemon::getDefense() const {
    int result = (species.baseDefense + iv.defense) * level / 10 + 10;
    return result;
}

int pokemon::getSpecial() const {
    int result = (species.baseSpecial + iv.special) * level / 10 + 10;
    return result;
}

int pokemon::getSpeed() const {
    int result = (species.baseSpeed + iv.speed) * level / 10 + 10;
    return result;
}

void pokemon::summary() {
    cout << species.name << " -> " << nickname
    << " (Lv " << level << ", HP: " 
    << currentHP << "/" << getMaxHP() << ")" << endl;
}

void pokemon::showstats(void){
    cout << endl << "---------pokemon---------" <<endl;
    cout << endl << "Nickname: "<< "\t" << nickname << endl 
    << "SpeciesName: "<< "\t" << species.name << endl
    << "Level: " << level  << "/100" << endl << endl 
    << "Health: \t" << currentHP << "/" << getMaxHP() << endl
    << "Attack: \t" << getAttack() << endl
    << "Defense: \t" << getDefense() << endl
    << "Special: \t" << getSpecial() << endl
    << "speed: \t\t" << getSpeed() << endl << endl

    << "IV.HP: "<< iv.HP 
    << " IV.ATK: " << iv.attack 
    << " IV.DEF: " << iv.defense 
    << " IV.SPC: " << iv.special 
    << " IV.SPE: " << iv.speed << endl;
    
    //cout << "-------gotta catch 'em all-------" <<endl;
}

// ======================
// MAIN
// ======================

int main() {

    srand(time(nullptr));
    player  ash("ash");
    pokemon pikachu(PIKACHU,"Pew", 5);
    pokemon mew(MEW,"Father", 5);
    pikachu.showstats();
    mew.showstats();

    ash.addpokemon(mew);
    ash.addpokemon(pikachu);
    ash.showteam();
    ash.showPC();


}