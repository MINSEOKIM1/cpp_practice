#include <string>
#include <iostream>
#include <pthread.h>

class Character {
private:
    int _hp;
    int _index;
    int _damage;

    bool is_name_made = false;

protected:
    std::string _name;

public:
    pthread_mutex_t lock;
    pthread_cond_t cond;

    int target_index;

    Character() : Character(100, -1, 5) { }
    Character(int hp, int index) : Character(hp, index, 5){ }
    Character(int hp, int index, int damage) : _hp(hp), _index(index), _damage(damage) { 
        pthread_mutex_init(&lock, nullptr);
        pthread_cond_init(&cond, nullptr);

        _name = std::string("일반인") + std::to_string(index);
    }

    std::string get_name() const {
        return _name;
    } 

    int get_hp() const {
        return _hp;
    }

    int get_index() const {
        return _index;
    }

    void introduce() const {
        printf("저는 %s입니다.\n", get_name().c_str());
    }

    virtual void myskill() const {
        printf("일반인이라 스킬이 없어\n");
    }

    virtual void myskill(Character& target, int dmg) const {
        printf("일반인이라 스킬이 없어\n");
    }

    virtual void takeDamage(int dmg) {
        _hp -= dmg;
        printf("%s 이(가) %d 의 데미지를 받습니다.\n", get_name().c_str(), dmg);
        if (_hp <= 0) {
            _hp = 0;
            printf("%s 이(가) 죽었습니다.\n", get_name().c_str());
        }
    }

    bool isAlive() const {
        return _hp > 0;
    }
};

class Warrior : Character {
public:
    Warrior(int hp, int index) : Character(hp, index) {
        _name = std::string("전사") + std::to_string(index);
    }

    void myskill() const override {
        swingSword();
    }

    void myskill(Character& target, int dmg) const override {
        swingSword(target, dmg);
    }

    void swingSword() const {
        printf("%s 이(가) 검을 휘두릅니다!\n", get_name().c_str());
    }

    void swingSword(Character& target, int dmg) const {
        // naive 하게 해놓기
        // 레이스 조건 고려해야 함
        swingSword();
        target.takeDamage(dmg);
    }
};

class Mage : Character {
public:
    Mage(int hp, int index) : Character(hp, index) {
        _name = std::string("마법사") + std::to_string(index);
    }

    void myskill() const override {
        castSpell();
    }

    void myskill(Character& target, int dmg) const override {
        castSpell(target, dmg);
    }

    void castSpell() const {
        printf("%s 이(가) 마법을 시전합니다!\n", get_name().c_str());
    }

    void castSpell(Character& target, int dmg) const {
        castSpell();
        target.takeDamage(dmg);
    }
};


class Archer : Character {
public:
    Archer(int hp, int index) : Character(hp, index) {
        _name = std::string("궁수") + std::to_string(index);
    }

    void myskill() const override {
        shootArrow();
    }

    void myskill(Character& target, int dmg) const override {
        shootArrow(target, dmg);
    }

    void shootArrow() const {
        printf("%s 이(가) 활을 쏩니다!\n", get_name().c_str());
    }

    void shootArrow(Character& target, int dmg) const {
        shootArrow();
        target.takeDamage(dmg);
    }
};
