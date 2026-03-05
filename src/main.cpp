#include <iostream>
#include <utility>
#include <stddef.h>
#include <pthread.h>
#include <cstdio>
#include <random>

#include "vector.h"
#include "unordered_map.h"
#include "character.h"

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



void* client_worker(void* args) {
    Character* my_character = *((Character **)args);

    // characters 배열 내의 index 로 character 의 index 가 되어있음을 가정함.
    // 이게 아니라면 큰일;;
    Character** characters = ((Character **)args - my_character->get_index());


    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> dis(0, 99);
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

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> dis(0, 2);

    // random 하게 생성하여 myvector 에 넣어주자
    for (int i = 0; i < 100; i++) {
        int random = dis(gen);
        switch (random){
            case 0:
                characters.push_back((Character*) (new Warrior(100, i)));
                break;
            case 1:
                characters.push_back((Character*) (new Mage(100, i)));
                break;
            case 2:
                characters.push_back((Character*) (new Archer(100, i)));
                break;
            default:
                characters.push_back((Character*) (new Character(100, i)));
                break;
        }
    }

    // 고유 스킬 사용시키기
    for (int i = 0; i < 100; i++) {
        characters[i]->myskill();
    }

    printf("==================\n");
    printf("Quest 1-4. Turn-based battle system with multi-threading\n");
    printf("==================\n");

    int turn = 1;
    pthread_t battle_threads[100];
    while(true) {
        printf("==================\n");
        printf("turn %d start!\n", turn);
        printf("==================\n");

        for (int i = 0; i < 100; i++) {
            pthread_create(&battle_threads[i], nullptr, client_worker, (void*)(&characters[i]));
        }

        for (int i = 0; i < 100; i++) {
            pthread_join(battle_threads[i], nullptr);
        }

        int alive = 0;
        for (int i = 0; i < 100; i++) {
            if (characters[i]->isAlive()) {
                alive = alive + 1;
                printf("%s alive!\n", characters[i]->get_name().c_str());
            }
        }

        turn++;

        if (alive <= 1) break;
    }
}