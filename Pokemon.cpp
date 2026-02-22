#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

enum class Type {
    None,
    Normal,
    Fire,
    Water,
    Electric,
    Grass,
    Ice,
    Fighting,
    Poison,
    Ground,
    Flying,
    Psychic,
    Bug,
    Rock,
    Ghost,
    Dragon,
    Dark,
    Steel,
    Fairy
};

string typeToString(Type t) {
    switch (t) {
        case Type::None: return "None";
        case Type::Normal: return "Normal";
        case Type::Fire: return "Fire";
        case Type::Water: return "Water";
        case Type::Electric: return "Electric";
        case Type::Grass: return "Grass";
        case Type::Ice: return "Ice";
        case Type::Fighting: return "Fighting";
        case Type::Poison: return "Poison";
        case Type::Ground: return "Ground";
        case Type::Flying: return "Flying";
        case Type::Psychic: return "Psychic";
        case Type::Bug: return "Bug";
        case Type::Rock: return "Rock";
        case Type::Ghost: return "Ghost";
        case Type::Dragon: return "Dragon";
        case Type::Dark: return "Dark";
        case Type::Steel: return "Steel";
        case Type::Fairy: return "Fairy";
        default: return "Unknown";
    }
    return "Unknown";
}

double getTypeEffectiveness(Type attack, Type defend) {
    if (defend == Type::None) return 1.0;
    if (attack == Type::Electric && defend == Type::Ground) return 0.0;
    if (attack == Type::Ground && defend == Type::Flying) return 0.0;
    if (attack == Type::Normal && defend == Type::Ghost) return 0.0;
    if (attack == Type::Fighting && defend == Type::Ghost) return 0.0;
    if (attack == Type::Psychic && defend == Type::Dark) return 0.0;
    if (attack == Type::Dragon && defend == Type::Fairy) return 0.0;
    if (attack == Type::Ghost && defend == Type::Normal) return 0.0;
    if (attack == Type::Poison && defend == Type::Steel) return 0.0;
    switch (attack) {
        case Type::Fire:
            if (defend == Type::Grass || defend == Type::Ice || defend == Type::Bug || defend == Type::Steel) return 2.0;
            if (defend == Type::Fire || defend == Type::Water || defend == Type::Rock || defend == Type::Dragon) return 0.5;
            break;
        case Type::Water:
            if (defend == Type::Fire || defend == Type::Ground || defend == Type::Rock) return 2.0;
            if (defend == Type::Water || defend == Type::Grass || defend == Type::Dragon) return 0.5;
            break;
        case Type::Electric:
            if (defend == Type::Water || defend == Type::Flying) return 2.0;
            if (defend == Type::Electric || defend == Type::Grass || defend == Type::Dragon) return 0.5;
            break;
        case Type::Grass:
            if (defend == Type::Water || defend == Type::Ground || defend == Type::Rock) return 2.0;
            if (defend == Type::Fire || defend == Type::Grass || defend == Type::Poison || defend == Type::Flying || defend == Type::Bug || defend == Type::Dragon || defend == Type::Steel) return 0.5;
            break;
        case Type::Ice:
            if (defend == Type::Grass || defend == Type::Ground || defend == Type::Flying || defend == Type::Dragon) return 2.0;
            if (defend == Type::Fire || defend == Type::Water || defend == Type::Ice || defend == Type::Steel) return 0.5;
            break;
        case Type::Fighting:
            if (defend == Type::Normal || defend == Type::Ice || defend == Type::Rock || defend == Type::Dark || defend == Type::Steel) return 2.0;
            if (defend == Type::Poison || defend == Type::Flying || defend == Type::Psychic || defend == Type::Bug || defend == Type::Fairy) return 0.5;
            break;
        case Type::Poison:
            if (defend == Type::Grass || defend == Type::Fairy) return 2.0;
            if (defend == Type::Poison || defend == Type::Ground || defend == Type::Rock || defend == Type::Steel) return 0.5;
            break;
        case Type::Ground:
            if (defend == Type::Fire || defend == Type::Electric || defend == Type::Poison || defend == Type::Rock || defend == Type::Steel) return 2.0;
            if (defend == Type::Grass || defend == Type::Bug) return 0.5;
            break;
        case Type::Flying:
            if (defend == Type::Grass || defend == Type::Fighting || defend == Type::Bug) return 2.0;
            if (defend == Type::Electric || defend == Type::Rock || defend == Type::Steel) return 0.5;
            break;
        case Type::Psychic:
            if (defend == Type::Fighting || defend == Type::Poison) return 2.0;
            if (defend == Type::Psychic || defend == Type::Steel || defend == Type::Dark) return 0.5;
            break;
        case Type::Bug:
            if (defend == Type::Grass || defend == Type::Psychic || defend == Type::Dark) return 2.0;
            if (defend == Type::Fire || defend == Type::Fighting || defend == Type::Poison || defend == Type::Flying || defend == Type::Ghost || defend == Type::Steel) return 0.5;
            break;
        case Type::Rock:
            if (defend == Type::Fire || defend == Type::Ice || defend == Type::Flying || defend == Type::Bug) return 2.0;
            if (defend == Type::Fighting || defend == Type::Ground || defend == Type::Steel) return 0.5;
            break;
        case Type::Ghost:
            if (defend == Type::Psychic || defend == Type::Ghost) return 2.0;
            if (defend == Type::Dark) return 0.5;
            break;
        case Type::Dragon:
            if (defend == Type::Dragon) return 2.0;
            if (defend == Type::Steel) return 0.5;
            break;
        case Type::Dark:
            if (defend == Type::Psychic || defend == Type::Ghost) return 2.0;
            if (defend == Type::Fighting || defend == Type::Dark || defend == Type::Fairy) return 0.5;
            break;
        case Type::Steel:
            if (defend == Type::Ice || defend == Type::Rock || defend == Type::Fairy) return 2.0;
            if (defend == Type::Fire || defend == Type::Water || defend == Type::Electric || defend == Type::Steel) return 0.5;
            break;
        case Type::Fairy:
            if (defend == Type::Fighting || defend == Type::Dragon || defend == Type::Dark) return 2.0;
            if (defend == Type::Fire || defend == Type::Poison || defend == Type::Steel) return 0.5;
            break;
        case Type::Normal:
            if (defend == Type::Rock || defend == Type::Steel) return 0.5;
            break;
        case Type::None:
        default:
            break;
    }

    return 1.0;
}

enum class Category {
    Physical,
    Special,
    Status
};

struct Move {
    string name;
    Type type;
    Category category;
    int power;
    int accuracy;
};

Move TACKLE = { "Tackle", Type::Normal, Category::Physical, 40, 100 };
Move THUNDERBOLT = { "Thunderbolt", Type::Electric, Category::Special, 90, 100 };
Move FLAMETHROWER = { "Flamethrower", Type::Fire, Category::Special, 90, 100 };

struct PokemonSpecies {
    string name;
    Type type1;
    Type type2;

    int baseHP;
    int baseAttack;
    int baseDefense;
    int baseSpAttack;
    int baseSpDefense;
    int baseSpeed;

};

struct ivs{
    int HP;
    int attack;
    int defense;
    int spdefense;
    int spattack;
    int speed;
};

//type != None, type2 == None if pokemon is singular type

PokemonSpecies PIKACHU = {
    "Pikachu",
    Type::Electric,
    Type::None,
    35,
    55,
    40,
    50,
    90
};

PokemonSpecies MEW = {
    "Mew",
    Type::Psychic,
    Type::None,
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
    vector<Move> moves;
    public:
    const PokemonSpecies& species;
    pokemon(const PokemonSpecies& sp,string nickname ,int lvl );
    
    ivs iv;
    string nickname;
    int currentHP;
    int level;
    int getCurrentHP() const { return currentHP; }
    int getMaxHP() const;
    int getAttack() const;
    int getDefense() const;
    int getSpecialDefense() const;
    int getSpecialAttack() const;
    int getSpeed() const;
    void addMove(const Move& m);
    const Move& getMove(int index) const;
    int getMoveCount() const;
    void summary();
    void showstats(void);
    void takedamage(int amount);
    bool isFainted() const;
};

void pokemon::takedamage(int amount){
    currentHP -= amount;
    if (currentHP < 0) currentHP = 0;
}

bool pokemon::isFainted() const {
    return currentHP == 0;
}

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
        void addpokemon(const pokemon& p);
        void showteam();
        void showPC();
};

player::player(string tag){
    name = tag;
}

void player::addpokemon(const pokemon& p){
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
    iv.spdefense = rand() % 32;
    iv.spattack = rand() % 32;
    currentHP = getMaxHP();

}

void pokemon::addMove(const Move& m) {
    moves.push_back(m);
}

const Move& pokemon::getMove(int idx) const {
    // no bounds checks for beginner-level clarity; keep simple
    return moves[idx];
}
    
    int pokemon::getMoveCount() const {
        return static_cast<int>(moves.size());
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

int pokemon::getSpecialAttack() const {
    int result = (species.baseSpAttack + iv.spattack) * level / 10 + 10;
    return result;
}

int pokemon::getSpecialDefense() const {
    int result = (species.baseSpDefense + iv.spdefense) * level / 10 + 10;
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
    << "SpeciesName: "<< "\t" << species.name << endl;
    if(species.type1 !=Type::None) {
        cout << "Type: " << "\t\t" << typeToString(species.type1);
    }

    if (species.type2 != Type::None && species.type2 != species.type1) {
        cout << "/"<< typeToString(species.type2) << endl;
    }
    cout<< endl << "Level: " << level  << "/100" << endl << endl 
    << "Health: \t" << currentHP << "/" << getMaxHP() << endl
    << "Attack: \t" << getAttack() << endl
    << "Defense: \t" << getDefense() << endl
    << "Sp.ATK: \t" << getSpecialAttack() << endl
    << "Sp.DEF: \t" << getSpecialDefense() << endl
    << "Speed: \t\t" << getSpeed() << endl << endl

    //IV Printing for debug purpose
    << "IV.HP: "<< iv.HP 
    << " IV.ATK: " << iv.attack 
    << " IV.DEF: " << iv.defense 
    << " IV.Sp.ATK: " << iv.spattack
    << " IV.Sp.DEF: " << iv.spdefense
    << " IV.SPE: " << iv.speed << endl;
    
    //cout << "-------gotta catch 'em all-------" <<endl;
}

class Battle{
    pokemon& p1;
    pokemon& p2;
    int turn = 1;

    void performAttack(pokemon& attacker, pokemon& defender, const Move& move) {
        int roll = rand() % 100 + 1;
        if (roll > move.accuracy) {
            cout << attacker.nickname << "'s attack missed!" << endl;
            cout << endl;
            return;
        }

        int attackStat = (move.category == Category::Physical) ? attacker.getAttack() : attacker.getSpecialAttack();
        int defenseStat = (move.category == Category::Physical) ? defender.getDefense() : defender.getSpecialDefense();

        int baseDamage = (((2 * attacker.level / 5 + 2) * move.power * attackStat / defenseStat) / 50) + 2;

        double stab = 1.0;
        if (move.type == attacker.species.type1 || move.type == attacker.species.type2) stab = 1.5;

        // type modifier: consider both defender types
        double typeModifier = getTypeEffectiveness(move.type, defender.species.type1);
        if (defender.species.type2 != Type::None) typeModifier *= getTypeEffectiveness(move.type, defender.species.type2);

        cout << attacker.nickname << " used " << move.name << "!" << endl;

        bool crit = (rand() % 16 == 0);
        double critMultiplier = crit ? 1.5 : 1.0;
        double randomFactor = (rand() % 16 + 85) / 100.0;  // 0.85–1.00

        int damage = static_cast<int>(baseDamage * stab * typeModifier * critMultiplier * randomFactor + 0.5);
        if (damage < 0) damage = 0;

        if (typeModifier > 1.0) cout << "It's super effective!" << endl;
        else if (typeModifier > 0.0 && typeModifier < 1.0) cout << "It's not very effective..." << endl;
        else if (typeModifier == 0.0) cout << "It had no effect!" << endl;

        if (crit) cout << "A critical hit!" << endl;

        if (damage > 0) {
            defender.takedamage(damage);
            cout << defender.nickname << " took " << damage << " damage." << endl;
            cout << "Remaining HP: " << defender.getCurrentHP() << "/" << defender.getMaxHP() << endl;
        }

        if (defender.isFainted()) {
            cout << defender.nickname << " has fainted!" << endl;
        }

        cout << endl;
    }

    public: 
        Battle(pokemon& p1, pokemon& p2);

        bool isOver() const{
            return p1.isFainted() || p2.isFainted();
        }

        void runTurn(){
            pokemon* first;
            pokemon* second;

            if (p1.getSpeed() >= p2.getSpeed()) {
                first = &p1;
                second = &p2;
            } else {
                first = &p2;
                second = &p1;
            }
            
            cout << "Turn " << turn++ << ":" << endl;
            const Move& move1 = first->getMove(0);
            performAttack(*first, *second, move1);

            if(!second->isFainted()) {
                const Move& move2 = second->getMove(0);
                performAttack(*second, *first, move2);
            }
        }


};

Battle::Battle(pokemon& a, pokemon& b)
: p1(a), p2(b) 
{
    cout << endl 
    << "A battle has started between " 
    << p1.nickname << " and " 
    << p2.nickname << "!" << endl;
    // Battle logic goes here
}

// ======================
// MAIN
// ======================

int main() {

    srand(time(nullptr));
    player  ash("ash");
    pokemon pikachu(PIKACHU,"Pew", 5);
    pokemon mew(MEW,"Father", 5);
    pikachu.addMove(THUNDERBOLT);
    pikachu.addMove(TACKLE);

    mew.addMove(FLAMETHROWER);
    mew.addMove(TACKLE);

    pikachu.showstats();
    mew.showstats();
    
    Battle battle(pikachu, mew);
    while (!battle.isOver()) {
    battle.runTurn();
    }
    
    ash.addpokemon(mew);
    ash.addpokemon(pikachu);
    ash.showteam();
    ash.showPC();


}