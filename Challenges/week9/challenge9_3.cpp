/* Challenge9_3: Destructors */

#include <iostream>
// no private size field, will use dynamic allocation only
class MyData { 
    private: 
        int* data;
    public: 
        MyData(int size) { 
            data = new int[size]; 
            std::cout << "=== CTOR: size " << size << "\n";
            for (int i = 0; i < size; i++) { 
                data[i] = i * 10;
            }
        }
        ~MyData() { 
            delete[] data; 
            std::cout << "=== DTOR\n";
            data = nullptr;
        }
        int& at(int i) { 
            return data[i];
        }
};

int main() { 
    MyData d1(5);
    MyData d2 = d1;
    d2.at(3) = 999;
    std::cout << d2.at(3) << '\n';
}