/*Structure(struct): is a user-defined data type that allows us to group different types of variables under a single name. Structure is like a blueprint or prototype.*/
#include <iostream>
#include <string>

struct Student {//defines the Student struct blueprint
    //member variables storing the sttudent's name and age
    std::string name;
    int age;
};
//using function to use stucture blueprint repetetively
void initialise(Student* s, std::string name, int age);

int main() {

    Student s1, s2;
    //Student s1 = { "Suraj", 20 };//creating a Student object named s1
    //s1.name = "Suraj";
    //s1.age = 20;
    initialise(&s1, "Suraj", 20);
    initialise(&s2, "Cat", 10);

    std::cout << "Name = " << s1.name << "\t" << "Age = " << s1.age << "\n";
    std::cout << "Name = " << s2.name << "\t" << "Age = " << s2.age << "\n";

    //storing 10 students details using Structure and array
    int size;
    std::cout << "Enter the number of students: ";
    std::cin >> size;
    std::cin.ignore();

    Student arr[size];//creating array of Student data type

    for (int i = 0; i < size; i++) {
        std::cout << "Enter student " << i + 1 << " name: ";
        std::getline(std::cin, arr[i].name);

        std::cout << "Enter student " << i + 1 << " age: ";
        std::cin >> arr[i].age;
        std::cin.ignore();

    }

    //printing 10 students details
    std::cout << "-----Student Details-----\n";
    for (int i = 0; i < size; i++) {
        std::cout << "Student " << i + 1 << " name: " << arr[i].name << "\t" << "Student " << i + 1 << " age: " << arr[i].age << "\n";
    }
    return 0;
}
//defining initialise function
void initialise(Student* s, std::string name, int age) {
    s->name = name;//this is similar to (*s).name
    s->age = age;
}