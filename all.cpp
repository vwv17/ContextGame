#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Базовый класс Npc
class Npc 
{
protected:
    string name;
    unsigned int health;
    float damage;
    unsigned short lvl = 1;

public:
    Npc() : name(""), health(0), damage(0) {}
    
    virtual void GetInfo() 
    {
        cout << "Имя - " << name << endl;
        cout << "Здоровье - " << health << endl;
        cout << "Урон - " << damage << endl;
        cout << "Уровень - " << lvl << endl;
    }
    
    virtual void Create() = 0;
    
    virtual ~Npc() {}
};

class Warrior : virtual public Npc
{
protected:
    unsigned short strenght = 25;
    string weapons[4] = { "меч", "топор", "лук", "арбалет" };

public:
    Warrior()
    {
        name = "воин";
        health = 30;
        damage = 20;
    }

    void GetWeapons()
    {
        cout << name << " выбирает " << weapons[lvl - 1] << endl;
    }

    void GetInfo() override
    {
        Npc::GetInfo();
        cout << "Сила - " << strenght << endl;
        cout << "Доступное оружие - ";
        for (int i = 0; i < lvl; i++)
        {
            cout << weapons[i] << " ";
        }
        cout << endl;
    }

    void Create() override
    {
        cout << "Вы создали воина" << endl;
        cout << "Введите имя персонажа\t";
        cin >> name;
        GetInfo();
        GetWeapons();
    }

    ~Warrior()
    {
        cout << name << " пал в бою" << endl;
    }
};

class Wizard : protected virtual Npc
{
protected:
    unsigned short intellect = 27;
    string spell[4] = { "вспышка", "магическая стрела", "огненный шар", "метеоритный дождь" };
public:
    Wizard()
    {
        name = "волшебник";
        health = 23;
        damage = 15;
    }
    Wizard(string name, unsigned int health, float damage)
    {
        cout << "кастомный конструктор волшебника" << endl;
        this->name = name;
        this->health = health;
        this->damage = damage;
    }
    void GetInfo() override
    {
        Npc::GetInfo();
        cout << "Интеллект - " << intellect << endl;
        cout << "Доступные заклинания в книге заклинаний - ";
        for (int i = 0; i < lvl; i++)
        {
            cout << spell[i] << " ";
        }
        cout << endl;
    }
    void CastSpell()
    {
        cout << name << " применяет " << spell[lvl - 1] << endl;
    }
    void Create() override
    {
        cout << "Вы создали волшебника" << endl;
        cout << "Введите имя персонажа\t";
        cin >> name;
        GetInfo();
        CastSpell();
    }
    ~Wizard()
    {
        cout << name << " испустил дух" << endl;
    }
};

class Paladin : public Warrior, public Wizard
{
public:
    Paladin()
    {
        name = "паладин";
        health = 25;
        damage = 12;
        strenght = 27;
    }
    void GetInfo() override
    {
        Warrior::GetInfo();
        cout << "Интеллект - " << intellect << endl;
        cout << "Доступные заклинания в книге заклинаний - ";
        for (int i = 0; i < lvl; i++)
        {
            cout << spell[i] << " ";
        }
        cout << endl;
    }
    void Create() override
    {
        cout << "Вы создали паладина" << endl;
        cout << "Введите имя персонажа\t";
        cin >> name;
        GetInfo();
        CastSpell();
        GetWeapons();
    }
};

class Player
{
public:
    void Create(Npc* player)
    {
        player->Create();
    }
};

// УНИКАЛЬНАЯ ФУНКЦИЯ ДЛЯ ПРОВЕРКИ УСЛОВИЙ
int getValidChoice(const string& prompt, int minChoice, int maxChoice) {
    int choice;
    bool isValid = false;
    
    while (!isValid) {
        cout << prompt;
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Пожалуйста, введите число от " << minChoice << " до " << maxChoice << ".\n";
}
        else if (choice < minChoice || choice > maxChoice) {
            cout << "Неверный выбор! Пожалуйста, введите число от " << minChoice << " до " << maxChoice << ".\n";
        }
        else {
            isValid = true;
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    return choice;
}

// Функция для выбора класса персонажа
int selectCharacterClass() {
    cout << "\nРасскажи о своих навыках:\n";
    cout << "\t1 - Воин\n";
    cout << "\t2 - Волшебник\n";
    cout << "\t3 - Паладин\n";
    
    return getValidChoice("Твой выбор: ", 1, 3);
}

// Функция для создания персонажа по выбору
void createCharacter(int choice, Player* player) {
    switch (choice) {
    case 1: {
        Warrior* warrior = new Warrior();
        player->Create(warrior);
        delete warrior;
        break;
    }
    case 2: {
        Wizard* wizard = new Wizard();
        player->Create(wizard);
        delete wizard