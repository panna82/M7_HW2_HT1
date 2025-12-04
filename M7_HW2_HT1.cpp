
#include <iostream>
#include <chrono>
#include <thread>
#include "Windows.h"
#include <atomic>
//#include "Timer.h"

std::atomic<int> k = 2;
/*void some()
{
    auto start = std::chrono::steady_clock::now();


    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed_seconds = end - start;
    std::cout << "elapsed time: " << elapsed_seconds.count() << "s\n";
}
*/

void client()
{
    while (k < 8)
    {
        k.fetch_add(1);
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "Очередь увеличилась на одного клиента. Всего клиентов - " << k << std::endl;
    }
}

void operators()
{
    while (k > 0)
    {
        k.fetch_sub(1);
        std::this_thread::sleep_for(std::chrono::seconds(2));
        std::cout << "Очередь убавилась на одного клиента. Всего клиентов - " << k << std::endl;
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    std::thread t1(client);
    std::thread t2(operators);
    t1.join();
    t2.join();
    /*  unsigned int n = std::thread::hardware_concurrency();
      std::cout << n << " concurrent threads are supported.\n";
      */
    return 0;


}
