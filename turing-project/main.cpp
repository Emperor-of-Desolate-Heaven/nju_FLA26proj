#include <iostream>
#include <string>
#include "turningmachine.h"
using namespace std;
int main(int argc, char* argv[]){
    turningmachine TM;
    if(argc==4)
    {
        string tm_file=argv[2];
        string input=argv[3];
        std::string flag = argv[1];
        if (flag != "-v" && flag != "--verbose")
        {
            return 1;
        }
        if(!TM.get_turningmachine(tm_file))
        {
            return 1;
        }
        int errindex=TM.reset(input);
        if(errindex>=0)
        {
            cout << "Input: " << input <<'\n';
            cout<<"==================== ERR ===================="<<'\n';
            cout<<"error: " << "'" << input[errindex] << "'" << " was not declared in the set of input symbols" <<'\n';
            cout << "Input: " << input <<'\n';
            for(int i=0;i<7+errindex;i++)
            {
                cout<<" ";
            }
            cout<<"^"<<'\n';
            cout<<"==================== END ===================="<<'\n';
            return 0;
        }
        else
        {
            TM.verbase_run();
            return 0;
        }
    }
    else if(argc==3)
    {
        string tm_file=argv[1];
        string input=argv[2];
        if(!TM.get_turningmachine(tm_file))
        {
            return 1;
        }
        int errindex=TM.reset(input);
        if(errindex>=0)
        {
            cout<<"illegal_input"<<"\n";
            return 0;
        }
        else 
        {
            TM.run();
            return 0;
        }
    }
    else
    {
        return 1;
    }
}
