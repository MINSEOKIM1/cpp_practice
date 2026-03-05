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

int main() {
    printf("==================\n");
    printf("NON-DETACH VERSION\n");
    printf("==================\n");
    googoodan(5, false);

    printf("==================\n");
    printf("DETACH VERSION\n");
    printf("==================\n");
    googoodan(5, true);

    printf("==================\n");
    printf("My Characters\n");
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
}