#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

int shared_data = 0;
bool ready = false;

std::mutex mtx;
std::condition_variable cv;

void producer() {
    std::this_thread::sleep_for(std::chrono::seconds(1)); // Simulate delay

    {
        std::lock_guard<std::mutex> lock(mtx);
        shared_data = 42;
        ready = true;
        std::cout << "Producer: Data produced.\n";
    }

    cv.notify_one(); // Wake up the consumer
}

void consumer() {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [] { return ready; }); // Wait until 'ready' is true

    std::cout << "Consumer: Got data = " << shared_data << std::endl;
}

int main() {
    std::thread t1(producer);
    std::thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}
