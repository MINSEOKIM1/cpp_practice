#include <string>

class Character {
private:
    std::string _name;
    int _hp;
    int _index;

public:
    Character() : _name("default"), _hp(100), _index(0) { }
    Character(int hp, int index) : _name(get_name()), _hp(hp), _index(index) { }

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
        printf("저는 %s입니다.\n", myname().c_str());
    }

    std::string virtual myname() const {
        return "일반인" + std::to_string(get_index());
    }

    virtual void myskill() const {
        printf("일반인이라 스킬이 없어\n");
    }
};

class Warrior : Character {
public:
    Warrior(int hp, int index) : Character(hp, index) {}
    virtual std::string myname() const {
        return "전사" + std::to_string(get_index());
    }

    virtual void myskill() const {
        swingSword();
    }

    void swingSword() const {
        printf("%s 이(가) 검을 휘두릅니다!\n", myname().c_str());
    }
};

class Mage : Character {
public:
    Mage(int hp, int index) : Character(hp, index) {}
    virtual std::string myname() const {
        return "마법사" + std::to_string(get_index());
    }

    virtual void myskill() const {
        castSpell();
    }

    void castSpell() const {
        printf("%s 이(가) 마법을 시전합니다!\n", myname().c_str());
    }
};


class Archer : Character {
public:
    Archer(int hp, int index) : Character(hp, index) {}

    virtual std::string myname() const {
        return "궁수" + std::to_string(get_index());
    }

    virtual void myskill() const {
        shootArrow();
    }

    void shootArrow() const {
        printf("%s 이(가) 활을 쏩니다!\n", myname().c_str());
    }
};
