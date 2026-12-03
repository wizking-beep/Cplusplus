#include <iostream>
#include <chrono>
#include <cstdint>
#include <thread>
#include <mutex>

/*
Find the sum of all even numbers from 1 to 1900000000 and also sum of odd for the same interval
*/

//reduced this to a condition that allows for a data race to occur
uint64_t LAST_NUMBER = 100000;

//this is a shared variable(in a race condition without the lock there might happen to be an instant when the two
// threads pdate the value at the same time and therefore might lead to overwrting of one of the thread's work)
uint64_t totalSum =0;
std::mutex total_mutex;


void findEven(uint64_t &sum){
    uint64_t localSum = 0;
    for(uint64_t i=0;i<LAST_NUMBER;i++) {
        if((i&1) == 0){
            localSum+=i;
        }
    }
    sum = localSum;
    std::lock_guard<std::mutex> lock(total_mutex);
    totalSum += localSum;
}

void findOdd(uint64_t &sum) {
     uint64_t localSum = 0;
    for(uint64_t i=0; i<LAST_NUMBER; i++){
        if((i&1)==1){
            localSum+=i;
        }
    }

    sum = localSum;

    //locking just before mutating the shared variable
    std::lock_guard<std::mutex> lock(total_mutex);
    totalSum += localSum;

}

int main () {
    uint64_t evenSum = 0, oddSum = 0;

    //single threaded block
    auto start = std::chrono::high_resolution_clock::now();
    findEven(evenSum);
    findOdd(oddSum);
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "Time for single threaded: " << std::chrono::duration<double>(end -start).count() << "s\n";

    //resetting the total sum so we use it cleanly in the multithreaded part
    totalSum = 0;

    //multithreaded block
    start = std::chrono::high_resolution_clock::now();
    std::thread threadA(findEven,std::ref(evenSum));
    std::thread threadB(findOdd,std::ref(oddSum));
    threadA.join();
    threadB.join();
    end = std::chrono::high_resolution_clock::now();
    std::cout << "Time for multi-threaded: " << std::chrono::duration<double>(end -start).count() << "s\n";


    std::cout << "This is the even sum: " << evenSum << std::endl << "This is the odd sum: " << oddSum << std::endl;
    std::cout << "This is the total sum upadted by each of the threads on a lock: " << totalSum << std::endl;
    return 0;
}
