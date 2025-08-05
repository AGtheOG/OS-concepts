#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

int counter = 0;
std::mutex mtx;

void increment_numbers() {
    for (int i = 1; i <= 5; ++i) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            ++counter;
            std::cout << "Thread 1 - Number: " << i << ", Counter: " << counter << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void increment_letters() {
    char letters[] = {'A', 'B', 'C', 'D', 'E'};
    for (char letter : letters) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            ++counter;
            std::cout << "Thread 2 - Letter: " << letter << ", Counter: " << counter << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    std::thread t1(increment_numbers);
    std::thread t2(increment_letters);

    t1.join();
    t2.join();

    std::cout << "Final Counter Value: " << counter << std::endl;
    return 0;
}
