/*Union: is a user-defined data type in which all members share the same memory location.*/
#include <iostream>

union Temp {//size of union is the largest size of its member, here, int(size = 4 bytes)
    char ch;
    int num;
};

int main() {

    Temp s;
    s.ch = 'a';
    s.num = 98;

    //here changing the value of largest size member changed the value of other member too
    std::cout << "Integer value = " << s.num << "\n";
    std::cout << "Character value = " << s.ch << "\n";
    //NOTE: Union is very less used, only to store one varible, its better to use normal variable than Union.
    return 0;
}