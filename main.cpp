#include <iostream>

#include "WTemp_definition.hpp"


int main()
{
    WTemp wtemp;


    // Load everything from the file
    if (!wtemp.load("sample/file.wtemp"))
    {
        return 1;
    }


    // Get age
    const int* age = wtemp.get<int>("age");

    if (age != nullptr)
    {
        std::cout << "Age: " << *age << '\n';
    }


    // Get name
    const std::string* name =
        wtemp.get<std::string>("name");

    if (name != nullptr)
    {
        std::cout << "Name: " << *name << '\n';
    }


    // Get height
    const double* height =
        wtemp.get<double>("height");

    if (height != nullptr)
    {
        std::cout << "Height: " << *height << '\n';
    }


    // Get active
    const bool* active =
        wtemp.get<bool>("active");

    if (active != nullptr)
    {
        std::cout << "Active: " << *active << '\n';
    }


    // Get noAplayer
    const bool* noAplayer =
        wtemp.get<bool>("noAplayer");

    if (noAplayer != nullptr)
    {
        std::cout
            << "noAplayer: "
            << *noAplayer
            << '\n';
    }


    return 0;
}