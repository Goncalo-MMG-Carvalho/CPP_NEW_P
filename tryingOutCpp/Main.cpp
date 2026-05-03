#include <iostream>
#include <string>

using std::cout;
using std::cin;
using std::string;


class City {
    public:
        string name = "";
        int citizens = 0;

    
    City(string name, int citizens) {
        this->name     = name;
        this->citizens = citizens;
    }

    void show() {
        cout << name << " has " << citizens << " citizens.\n";
    }
};

int main() {
    City city1("Lisboa",  575740);
    City city2("Paris",  2050000);
    City city3("London", 9090000);

    city1.show();
    city2.show();
    city3.show();
}



// ^----------------------------------------------------------------------------------------------------------------
/*
enum gender {M = 'M', F = 'F', O = 'O'};

struct student {
    gender g;
    double average;
    string name;
};

void printStudent(student x) {
    printf("Student : %s, Gender: %c, Has an average of %.1f/20\n", x.name.c_str(), x.g, x.average);
}
int main() {
    student x, y;
    x.name = "João Silva";
    x.average = 10.3;
    x.g = M;

    y.name = "Joana Silva";
    y.average = 12.2;
    y.g = F;

    printStudent(x);
    printStudent(y);
}*/
// ^----------------------------------------------------------------------------------------------------------------
/*
template <typename T, typename U>
auto max(T x, U y) {
    return x > y ? x : y;
} 
int main() { //Template test

    cout << "Max = " << max(99.9, 100) << "\n\n";
}*/
// ^----------------------------------------------------------------------------------------------------------------
/*
int main() { //simple dynamic Memory
    size_t size = 0;

    cout << "Set the size of the array: ";
    cin >> size;

    char *p_char = NULL;
    p_char = new char[size];

    for (size_t i = 0; i < size; i++) {
        cout << "Letter #" << i + 1 << "/" << size << ": ";
        cin >> p_char[i];
    }
    
    string str = p_char;

    cout << "Here's what you wrote" << str << '\n';


    delete[] p_char;
    return 0;

}*/
