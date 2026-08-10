#include <iostream>
#include <string>
using namespace std;
class Person
{
public:
    string name;
    int age;
    string city;

    void show() const
    {
        cout << "name: " << name
             << ", age: " << age
             << ", city: " << city << endl;
    }
};

class PersonBuilder
{
private:
    Person person;

public:
    PersonBuilder &setName(const string &n)
    {
        person.name = n;
        return *this;
    }
    PersonBuilder &setAge(int a)
    {
        person.age = a;
        return *this;
    }

    PersonBuilder &setCity(const string &c)
    {
        person.city = c;
        return *this;
    }
    Person build()
    {
        return person;
    }
};
int main()
{
    Person p = PersonBuilder().setName("Alice").setAge(20).setCity("Beijing").build();
    p.show();
}