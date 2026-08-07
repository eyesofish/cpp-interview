#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Shape
{
public:
    virtual void draw() = 0;
    virtual ~Shape() = default;
};
class Circle : public Shape
{
public:
    void draw() override
    {
        cout << "Draw Circle" << endl;
    }
};
class Rectangle : public Shape
{
public:
    void draw() override
    {
        cout << "Draw Rectangle" << endl;
    }
};

class ShapeFactory
{
public:
    static unique_ptr<Shape> createShape(const string &type)
    {
        if (type == "circle")
        {
            return make_unique<Circle>();
        }
        else if (type == "rectangle")
        {
            return make_unique<Rectangle>();
        }
        return nullptr;
    }
};
int main()
{
    auto s1 = ShapeFactory::createShape("circle");
    auto s2 = ShapeFactory::createShape("rectangle");
    if (s1)
        s1->draw();
    if (s2)
        s2->draw();
    return 0;
}
