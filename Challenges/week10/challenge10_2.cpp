/* Challenge 10_2: Unique Pointers */

/*
Part 2: Make a Unique Pointer
Create a unique pointer variable of type Foo called g. Pass the string "g" to the constructor.

Write a function that's the same as do_stuff_function(), except call it this:

void do_stuff_function_2(std::unique_ptr<Foo> a)
Try calling do_stuff_function_2(g); from main() and building. Look for an error that says something about a deleted function.

In your code, write a comment with the answer to this question:

What did you try to do that is disallowed by unique pointers?
Part 3: Pass a Unique Pointer by Reference
Change do_stuff_function_2() to accept a reference to a unique pointer:

void do_stuff_function_2(std::unique_ptr<Foo>& a)
In your code, write a comment with the answer to the following questions:

When is g destroyed, according to the output? Before or after the end of main()?
Why is g destroyed there when you never called delete? Speculate on who calls delete.
Part 4: Move a Unique Pointer
Write a new function:

void do_stuff_function_3(std::unique_ptr<Foo> a)
We already saw that if we try to call this with g, it will give a compile error.

Put a call to this function after the call to do_stuff_function_2(). Compile and run.

In your code, write a comment with the answer to the following question:

Now where is g destroyed compared to where it was before? Why?
*/

#include <iostream>
#include <memory>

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

void do_stuff_function_2(std::unique_ptr<Foo> a) {
    a->bar();

}
void do_stuff_function_2(std::unique_ptr<Foo>& a) {
    a->bar();
}

void do_stuff_function_3(std::unique_ptr<Foo> a) {
    a->bar();
}

int main()
{
    std::unique_ptr<Foo> f = std::make_unique<Foo>("f");


    do_stuff_function(f.get());
    do_stuff_function_2(std::move(f));


    std::cout << "All done\n";
}

