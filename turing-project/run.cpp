#include "turningmachine.h"
#include <iostream>
#include <string>
#include <vector>

void turningmachine:: run()
{
    while(run_step())
    {
        ;
    }
    print_tape();
}
void turningmachine:: verbase_run()
{
    std::cout<<"Input: "<< Input <<'\n';
    std:: cout<<"==================== RUN ===================="<<'\n';
    print_verbase();  
    while(run_step())
    {
        print_verbase();
    }
    std::cout<<"Result: ";
    print_tape();
    std::cout<<"==================== END ===================="<<'\n';
}