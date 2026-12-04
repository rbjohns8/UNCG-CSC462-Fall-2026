#include <atomic>
#include <thread>
#include <iostream>
#include <string>
#include <chrono>

int counter = 10;
//std::atomic<int> counter = 10;
bool done = false;

void printloop() {
    std::string line;
	
    while(std::getline(std::cin, line)) {
        counter += 2;
    }
	
    done = true;
}

int main() {
    int score = 0;

    std::cout << "This is a silly game. Your score depends on how long you can keep the" << std::endl;
    std::cout << "numbers from getting to zero by pressing Enter. (Holding it down is" << std::endl;
    std::cout << "cheating!)" << std::endl;

    std::thread t(printloop);
    t.detach();
	
    while(done == false) {
        counter -= 1;
        score = score + 1;
		
        std::cout << "counter is: " << counter << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
		
        if (counter <= 0) {
            done = true;
        }
    }
	
    std::cout << "score: " << score << std::endl;

    return 0;
}
