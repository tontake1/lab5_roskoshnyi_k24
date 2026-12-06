#include <iostream>
#include <syncstream>
#include <future>
#include <chrono>
#include <thread>
#include <string>
using namespace std;
using namespace chrono;

void slow(const string& name) {
    this_thread::sleep_for(seconds(7));
    osyncstream(cout) << name << endl;
}

void quick(const string& name) {
    this_thread::sleep_for(seconds(1));
    osyncstream(cout) << name << endl;
}

void work() {
    auto start = steady_clock::now();
    promise<void> b23;                          // точка синхронізації: B2 і B3 готові
    auto f_b23 = b23.get_future();
    auto side = async(launch::async, [&b23] {   // єдиний додатковий потік
        quick("B2");
        quick("B3");
        b23.set_value();
        slow("C2");
    });
    quick("A");                                 // головний потік
    slow("B1");
    f_b23.wait();                               // чекаємо B2, B3
    quick("C1");
    side.wait();                                // чекаємо C2
    quick("D");
    osyncstream(cout) << duration<double>(steady_clock::now() - start).count()
                      << " s\nWork is done!" << endl;
}

int main() { work(); }
