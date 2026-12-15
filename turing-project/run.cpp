#include "turingmachine.h"
#include <iostream>
#include <string>
#include <vector>

void turingmachine:: run()
{
    while(run_step())
    {
        ;
    }
    print_tape();
}
void turingmachine:: verbose_run()
{
    std::cout<<"Input: "<< Input <<'\n';
    std:: cout<<"==================== RUN ===================="<<'\n';
    print_verbose();  
    while(run_step())
    {
        print_verbose();
    }
    std::cout<<"Result: ";
    print_tape();
    std::cout<<"==================== END ===================="<<'\n';
}