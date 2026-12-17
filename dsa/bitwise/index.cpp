#include <iostream>

/*
 Bitwise operations translate same as those in logic gates ,adding
 column by column and for the following:
 AND(&) -> only 1 if both are 1
 OR(|) -> 1 if either is 1
 XOR(^) -> only 1 if there are different
 NOT(~) -> the bits are inverted

 LEFT SHIFTING(<<) -> this shifts the bits left based on a number k
such that for 0b0011 becomes ob1100 therefore mathematocally what
happens is that the original number is multiplied by 2^k.

RIGHT SHIFTING(>>) -> its the inverse of the above ,meaning we will divide
the original by 2^k

The main usecase of the above opertaions is packing booleans
 */

int main(){
    unsigned flags = 0; //has the value 0000(all the switches are off)

    //the u after one is to show its unsigned
    constexpr unsigned kRead = 1u << 0; //0001
    constexpr unsigned kWrite = 1u << 1;//0010
    constexpr unsigned kExec = 1u << 2;//0100

    flags |= kRead; //sets the switch on,flags becomes 0001  (Read: ON,  Write: OFF, Exec: OFF) -> 0000 | 0001
    flags &= ~kWrite;//clears the switch,flags stays   0001  (Read: ON,  Write: OFF, Exec: OFF) -> 0001 & 1101
    flags ^= kExec; //this toggles the switch,flags becomes 0101  (Read: ON,  Write: OFF, Exec: ON) -> 0001 ^ 0100

    bool canRead = (flags & kRead) != 0;

    std::cout << "Can perform a read operation: " << canRead << '\n';

    return 0;
}
