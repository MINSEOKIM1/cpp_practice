#include <iostream>
#include <utility>
#include <stddef.h>
#include <pthread.h>
#include <cstdio>
#include <random>


#include "alive_container.h"

using namespace std;

void* googoodan_worker(void* args) {
    long arg = (long)args;
    for (int i = 1; i <= 9; i++) {
        printf("%ld x %d = %ld\n", arg, i, arg * i);
    }
    return nullptr;
}

// 1단부터 n단까지 출력
void googoodan(int n, bool detach) {
    pthread_t threads[n];

    for (long i = 1; i <= n; i++) {
        pthread_create(&threads[i-1], nullptr, googoodan_worker, (void*)i);

        if (detach) pthread_detach(threads[i-1]);
        else pthread_join(threads[i-1], nullptr);
    }
}



struct WorkerArgs {
    Character* self;
    Character* const* all;
    std::size_t total;
};

void* client_worker(void* args) {
    WorkerArgs* ctx = static_cast<WorkerArgs*>(args);
    Character* my_character = ctx->self;
    Character* const* characters = ctx->all;
    std::size_t total = ctx->total;

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> dis(0, static_cast<int>(total - 1));
    uniform_int_distribution<int> dmg_dis(1, 15);
    
    int random = -1;
    // 데드락 주의 :
        // 서로 공격 시?
        // A -> B, B -> C, C -> A 일 때라면
        // 히트 중에는 cond_wait?
    
    pthread_mutex_lock(&my_character->lock);

    // 죽었으면 나가기
    if (!my_character->isAlive()) {
        pthread_mutex_unlock(&my_character->lock);
        return nullptr;
    }

    pthread_mutex_unlock(&my_character->lock);

    while (true) {
        do {
            random = dis(gen);
        } while (random == my_character->get_index());
        Character* target = *(characters + random);

        // 순서 지키기 (락 과정)
        if (random < my_character->get_index()) {
            pthread_mutex_lock(&target->lock);
            pthread_mutex_lock(&my_character->lock);
        } else {
            pthread_mutex_lock(&my_character->lock);
            pthread_mutex_lock(&target->lock);
        }

        // 만약 내가 죽어있다면 그냥 나가기
        if (!my_character->isAlive()) {
            pthread_mutex_unlock(&my_character->lock);
            pthread_mutex_unlock(&target->lock);
            return nullptr;
        }

        // 만약 적이 죽어있다면 다시 돌리기
        if (!target->isAlive()) {
            pthread_mutex_unlock(&my_character->lock);
            pthread_mutex_unlock(&target->lock);
            continue;
        }

        // 둘 다 살아있다면 때려버리기
        my_character->myskill(*target, dmg_dis(gen));

        pthread_mutex_unlock(&my_character->lock);
        pthread_mutex_unlock(&target->lock);
        break;      
    }

    return nullptr;
}

int main() {
    printf("==================\n");
    printf("Quest 1-2. multiplications with multi-threading\n");
    printf("==================\n");

    printf("==================\n");
    printf("NON-DETACH VERSION\n");
    printf("==================\n");
    googoodan(5, false);

    printf("==================\n");
    printf("DETACH VERSION\n");
    printf("==================\n");
    googoodan(5, true);

    printf("==================\n");
    printf("Quest 1-3. My Characters\n");
    printf("==================\n");

    MyVector<Character*> characters;
    AliveContainer alive_container;

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> dis(0, 2);

    // random 하게 생성하여 myvector 에 넣어주자
    for (int i = 0; i < 100; i++) {
        int random = dis(gen);
        Character* c = nullptr;
        switch (random){
            case 0:
                c = (Character*) (new Warrior(100, i));
                break;
            case 1:
                c = (Character*) (new Mage(100, i));
                break;
            case 2:
                c = (Character*) (new Archer(100, i));
                break;
            default:
                c = (Character*) (new Character(100, i));
                break;
        }
        characters.push_back(c);
        alive_container.add(c);
    }

    // 고유 스킬 사용시키기
    for (int i = 0; i < 100; i++) {
        characters[i]->myskill();
    }

    printf("==================\n");
    printf("Quest 1-4. Turn-based battle system with multi-threading\n");
    printf("==================\n");

    // TODO: MyVector, MyUM 활용 -> 현재 살아있는 캐릭터들 목록 확인할 수 있는 클래스 구현
    // TODO: client_worker 도 main thread loop 도 그렇게 바꾸자 위 클래스를 사용하도록
    // 현재는 그냥 MyVector 만 되어 있고 죽은 애들, 살아있는 애들 전부 다 있음
        // 문제 : 매번 100개의 스레드 생성, 100개의 전부 확인? 그건 굉장히 낭비

    int turn = 1;
    while(true) {
        printf("==================\n");
        printf("turn %d start!\n", turn);
        printf("==================\n");

        std::size_t alive_count = alive_container.size();
        if (alive_count <= 1) break;

        pthread_t battle_threads[alive_count];
        WorkerArgs args[alive_count];

        Character* const* all_chars = characters.data();
        const MyVector<Character*>& alive_list = alive_container.alive();

        for (std::size_t i = 0; i < alive_count; i++) {
            args[i].self = alive_list[i];
            args[i].all = all_chars;
            args[i].total = characters.size();
            pthread_create(&battle_threads[i], nullptr, client_worker, (void*)(&args[i]));
        }

        for (std::size_t i = 0; i < alive_count; i++) {
            pthread_join(battle_threads[i], nullptr);
        }
    
        std::size_t i = 0;

        // TODO: Iterator 구현 시 더 쉽게 될 듯
        while (i < alive_container.size()) {
            Character* c = alive_container.alive()[i];
            if (!c->isAlive()) {
                alive_container.remove(c);
                continue;
            }
            printf("%s alive!\n", c->get_name().c_str());
            i++;
        }

        turn++;

        if (alive_container.size() <= 1) break;
    }
}
