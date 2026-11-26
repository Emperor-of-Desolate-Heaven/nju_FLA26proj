#ifndef TURNINGMACHINE_H
#define TURNINGMACHINE_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <array>

struct transition {
    int current_state = -1 ;
    std::string current_symbol ;
    std::string next_symbol ;
    std::string direction ;// 'L' for left, 'R' for right
    int next_state = -1 ;
};
typedef struct transition transition;

class turningmachine
{
    public:
        turningmachine();//完成
        ~turningmachine();//完成
        void verbase_run();
        void run();
        bool init_turningmachine();//完成
        bool run_step();//完成·
        int reset(const std::string& input);//完成
        int get_input(const std::string &input);//-1表示正确，否则为出错下标
        bool get_turningmachine(const std::string &filename); //完成
    private:

        int step;
        int current_state;

        std::vector<int> startstates;
        std::vector<std::string> states;  
        std::vector<int> finalstates;
        std::unordered_map<std::string, int> id;
        bool get_states(std::string &input);  //完成
        bool get_finalstates(std::string &input);//完成
        bool get_startstates(std::string &input);//完成

        std::vector<std::vector<int>> by_state;
        std::vector<transition> delta;
        bool insert_delta(std::string &input);//完成

        std::array<bool, 256> in_sigma{};  // 输入符号集 
        std::array<bool, 256> in_gamma{};  // 纸带符号集
        bool get_sigma(std::string &input);//完成
        bool get_gamma(std::string &input);//完成

        std::vector<std::string> tape;
        std::vector<std::string> back_tape;
        std::vector<int> tape_index;
        int tapesize;
        std::string Input;
        //index>=0的时候在tape上，index<0的时候在back_tape上
        bool get_tapesize(std::string &input);//完成
        void init_tape();//完成
        void print_tape();//完成
        void print_verbase();//完成

        void set_cell(int t, char c) ;//写所选纸带当前读写头的符号完成
        char cell(int t) const ;//读所选纸带当前读写头的符号完成
        int find_l(int k);//找到最左非空白字符完成
        int find_r(int k);//找到最右非空白字符完成
        void print3(int true_l, int true_r,int k);//打印三元组
        char at(int t, int pos);//打印当前位置的字符
};      
#endif // TURNINGMACHINE_H