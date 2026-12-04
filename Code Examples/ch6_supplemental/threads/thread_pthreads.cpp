#include "pthread.h"
#include "unistd.h"
#include <iostream>
#include <string>
#include <chrono>

int counter = 10;
bool done = false;

void* printloop(void *) {
    std::string line;
	
    while(std::getline(std::cin, line)) {
        counter = counter + 2;
    }
	
    done = true;
	
    return NULL;
}

int main() {
    struct timespec ts;
    int score = 0;
    pthread_t id;
	
    std::cout << "This is a silly game. Your score depends on how long you can keep the" << std::endl;
    std::cout << "numbers from getting to zero by pressing Enter. (Holding it down is" << std::endl;
    std::cout << "cheating!)" << std::endl;
	
    ts.tv_sec = 0;
    ts.tv_nsec = 100000000;
	
    pthread_create(&id, NULL, printloop, NULL);
    pthread_detach(id);
	
    while(done == false) {
        counter = counter - 1;
        score = score + 1;
		
        std::cout << "counter is: " << counter << std::endl;
		
        nanosleep(&ts, NULL);
		
        if (counter <= 0) {
            done = true;
        }
    }
	
    std::cout << "score: " << score << std::endl;
	
    return 0;
}
