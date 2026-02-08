#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

std::mutex coutMutex;

void countUpTo20() {
    for (int i = 0; i <= 20; i++) {
        {
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cout << "Thread 1 count up: " << i << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void countDownTo0() {
    for (int j = 20; j >= 0; j--) {
        {
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cout << "Thread 2 count down: " << j << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    // Thread 1 counts up to 20
    std::thread t1(countUpTo20);
    t1.join(); // wait until thread 1 finishes

    // After thread 1 reaches 20, thread 2 counts down to 0
    std::thread t2(countDownTo0);
    t2.join(); // wait until thread 2 finishes

    std::cout << "Done." << std::endl;
    return 0;
}
