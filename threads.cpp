#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

// Function for thread 1: Print numbers
void print_numbers() {
    for (int i = 1; i <= 5; ++i) {
        cout << "Number: " << i << endl;
        std::this_thread::sleep_for(std::chrono::seconds(1)); // Simulate work
    }
}

// Function for thread 2: Print letters
void print_letters() {
    char letters[] = {'A', 'B', 'C', 'D', 'E'};
    for (char letter : letters) {
        cout << "Letter: " << letter << endl;
        std::this_thread::sleep_for(std::chrono::seconds(1)); // Simulate work
    }
}

int main() {
    // Create two threads
    std::thread t1(print_numbers); // Thread for numbers
    std::thread t2(print_letters); // Thread for letters

    // Wait for both threads to finish
    t1.join();
    t2.join();

    cout << "Both threads have finished." << std::endl;
    return 0;
}
