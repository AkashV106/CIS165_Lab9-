#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIZE = 10;  
const int MIN = 1;    
const int MAX = 100;   

int main()
{
    unsigned seed = static_cast<unsigned int>(time(nullptr));
    srand(seed);

    int numbers[SIZE];
    int temp;

    
    for (int i = 0; i < SIZE; i++) {
        numbers[i] = rand() % (MAX - MIN + 1) + MIN;
    }

    
    cout << "Original: ";
    for (int i = 0; i < SIZE; i++) {
        cout << numbers[i] << " ";
    }
    cout << endl;

    
    for (int i = 0; i < SIZE / 2; i++) {
        temp = numbers[i];
        numbers[i] = numbers[SIZE - 1 - i];
        numbers[SIZE - 1 - i] = temp;
    }

    
    cout << "Reversed:  ";
    for (int i = 0; i < SIZE; i++) {
        cout << numbers[i] << " ";
    }
    cout << endl;

    return 0;
}
