/*Enumerations(enums): is a collection of named integer(only integer) constants.
==enum vs enum class==
1. enum is C-style and enum class is modern c++ style.
2. in enum variables are global scope(cannot be overwritten) and in enum class variable are scoped(can be overwritten).
3. enum is not type safe but enum class is type safe.
4. implicit int conversion in enum and explicit type casting in enum class.*/
#include <iostream>

//C-style enum
enum Day {
    SUN, MON, TUE//by default first named constant is 0 and successive values increase by 1.
};

//Modern C++ enum class
enum class Days {
    SUN, MON, TUE
};
enum class Temp {
    SUN = 5, MON, TUE
};

int main() {

    //this is C-style enum
    Day num = TUE;//implicit int conversion
    std::cout << num << "\n";

    //Modern C++ enum class
    int nums = (int)(Days::TUE);//explicit type conversion
    std::cout << nums << "\n";
    int nums1 = (int)(Temp::TUE);//value of TUE here is scoped(can be overwritten) due to enum class
    std::cout << nums1 << "\n";

    //learning typedef and using
    //typedef int i;//this is C-style alias(nickname)
    using i = int;//using is modern replacement of typedef(alias)
    i number = 10;
    std::cout << number << "\n";

    return 0;
}