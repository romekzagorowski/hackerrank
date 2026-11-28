#include "attribute_parser.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>

int main(int argc, char* argv[])
{
    std::system("cls");

    if(argc == 1) {
        do_work(std::cin);
    }
    else {
        std::ifstream is{ argv[1] };

        if(!is)
        {
            std::cerr << "Could not open file: " << argv[1] << '\n';
            return 1;
        }

        do_work(is);
    }
}
