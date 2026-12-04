#include <mutex>
#include <thread>
#include <iostream>
#include <string>
#include <chrono>

// If you use an atomic variable and its operations, then you might not
// even need a mutex lock: 
//
// #include <atomic> 
// std::atomic<int> counter = 10; 
//
// The += and -= operators are overloaded for atomic variables, so this
// is all you need for this simple program.

int counter = 10;
bool done = false;
std::mutex counterMutex;

void printloop() {
    std::string line;
	
    while(std::getline(std::cin, line)) {
        counterMutex.lock();
        counter += 2;
        counterMutex.unlock();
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
        counterMutex.lock();
        counter -= 1;
        counterMutex.unlock();
		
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
