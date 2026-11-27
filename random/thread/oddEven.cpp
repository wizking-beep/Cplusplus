#include <iostream>
#include <chrono>
#include <cstdint>
#include <thread>

/*
Find the sum of all even numbers from 1 to 1900000000 and also sum of odd for the same interval
*/

uint64_t LAST_NUMBER = 1900000000;

void findEven(uint64_t &sum){
    uint64_t localSum = 0;
    for(uint64_t i=0;i<LAST_NUMBER;i++) {
        if((i&1) == 0){
            localSum+=i;
        }
    }
    sum = localSum;
}

void findOdd(uint64_t &sum) {
     uint64_t localSum = 0;
    for(uint64_t i=0; i<LAST_NUMBER; i++){
        if((i&1)==1){
            localSum+=i;
        }
    }

    sum = localSum;

}

int main () {
    uint64_t evenSum = 0, oddSum = 0;

    //single threaded block
    auto start = std::chrono::high_resolution_clock::now();
    findEven(evenSum);
    findOdd(oddSum);
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "Time for single threaded: " << std::chrono::duration<double>(end -start).count() << "s\n";


    //multithreaded block
    start = std::chrono::high_resolution_clock::now();
    std::thread threadA(findEven,std::ref(evenSum));
    std::thread threadB(findOdd,std::ref(oddSum));
    threadA.join();
    threadB.join();
    end = std::chrono::high_resolution_clock::now();
    std::cout << "Time for multi-threaded: " << std::chrono::duration<double>(end -start).count() << "s\n";


    std::cout << "This is the even sum: " << evenSum << std::endl << "This is the odd sum: " << oddSum << std::endl;
    return 0;
}
