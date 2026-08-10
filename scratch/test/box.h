#ifndef BOX_H
#define BOX_H

#include <iostream>

template <typename T>
class Box
{
public:
    T value;
    Box(T v);
    
    // 实现放在头文件中
    void display() {
        std::cout << "Box value: " << value << std::endl;
    }
};

// 模板构造函数的实现也应放在头文件中
template <typename T>
Box<T>::Box(T v) : value(v) {}

#endif // BOX_H