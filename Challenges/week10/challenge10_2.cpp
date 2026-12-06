#include <iostream>
#include <memory>
#include <string>

class Foo {
    std::string id;
public:
    Foo(std::string id) : id{id} { std::cout << id << ": ctor\n"; }
    ~Foo() { std::cout << id << ": dtor\n"; }
    void bar() { std::cout << id << ": bar called\n"; }
};

void do_stuff_function(Foo *a)
{
    a->bar();
}

void do_stuff_function_2(std::unique_ptr<Foo>& a)
{
    a->bar();
}

void do_stuff_function_3(std::unique_ptr<Foo> a)
{
    a->bar();
}

int main()
{
    Foo *f = new Foo("f");

    do_stuff_function(f);

    std::unique_ptr<Foo> g = std::make_unique<Foo>("g");

    do_stuff_function_2(g);
    do_stuff_function_3(std::move(g));

    delete f;

    std::cout << "All done\n";
}
