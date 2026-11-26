
#include "turningmachine.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <array>
#include <climits>
#include <cstdlib>
std::string trim(const std::string &s);
turningmachine::turningmachine() : tapesize(0) ,step(0) {
    in_sigma.fill(false);
    in_gamma.fill(false);
}
turningmachine::~turningmachine() {
}
int turningmachine::get_input(const std::string &input){
    Input=input;
    int length = input.length();
    for(int i=0;i<length;i++){
        if(!in_sigma[static_cast<unsigned char>(input[i])]){
            return i;
        }
    }
    const std::size_t kPad = 1024;
    tape[0].assign(input);           // 先放输入
    tape[0].append(kPad, '_'); 
    tape_index[0] = 0;
    return -1;
}
bool turningmachine:: init_turningmachine() {
    step = 0;
    current_state = startstates[0];
    return true;
}
int turningmachine::reset(const std::string& input){
    init_tape();
    int bad = get_input(input);
    if (bad >= 0) return bad;      // 非法：不改状态，直接上报
    init_turningmachine();
    return -1;
}
bool matchs(const transition& t, const std::string& sym, int tapesize)
{
    for(int i=0;i<tapesize;i++){
        if(t.current_symbol[i]=='*'){
            if(sym[i]=='_'){
                return false;
            }
        }
        else if(t.current_symbol[i]!=sym[i]){
            return false;
        }
    }
    return true;
}
char turningmachine::cell(int t) const {
    int h = tape_index[t];
    if (h >= 0) return h < (int)tape[t].size() ? tape[t][h] : '_';
    int k = -h - 1;
    return k < (int)back_tape[t].size() ? back_tape[t][k] : '_';
}

void turningmachine::set_cell(int t, char c) {
    int h = tape_index[t];
    if (h >= 0) {
        if ((int)tape[t].size() <= h) tape[t].resize(h + 1, '_');
        tape[t][h] = c;
    } else {
        int k = -h - 1;
        if ((int)back_tape[t].size() <= k) back_tape[t].resize(k + 1, '_');
        back_tape[t][k] = c;
    }
}
bool turningmachine::run_step() {
    if (current_state == -1) {
        return false;
    }
    std::string current_symbol;
    for(int i=0;i<tapesize;i++){
        current_symbol.push_back(cell(i));
    }
    for(int i=0;i<by_state[current_state].size();i++){
        transition t=delta[by_state[current_state][i]];
        if(matchs(t, current_symbol, tapesize)){
            for(int j=0;j<tapesize;j++){
                char c = (t.next_symbol[j] == '*') ? cell(j) : t.next_symbol[j];
                set_cell(j, c);
            }
            for(int j=0;j<tapesize;j++){
                if(t.direction[j]=='r'){
                    tape_index[j]++;
                }else if(t.direction[j]=='l'){
                    tape_index[j]--;
                }
                else{
                    ;
                }
            }
            current_state=t.next_state;
            step++;
            return true;
        }
    }
    return false;
}
int turningmachine::find_l(int k){
    bool find_l=false;
    int l=0;
    for(int i=back_tape[k].size()-1;i>=0;i--){
        if(back_tape[k][i]!='_'){
            find_l=true;
            l=-i-1;
            break;
        }
        else
        {
            continue;
        }
    }
    if(!find_l)
    {
        for(int i=0;i<tape[k].size();i++){
            if(tape[k][i]!='_'){
                find_l=true;
                l=i;
                break;
            }
            else
            {
                continue;
            }
        }
    }
    if(find_l){
        return l;
    }
    else{
        return INT_MIN;
    }
}
int turningmachine::find_r(int k){
    bool find_r=false;
    int r=0;
    for(int i=tape[k].size()-1;i>=0;i--){
        if(tape[k][i]!='_'){
            find_r=true;
            r=i;
            break;
        }
        else
        {
            continue;
        }
    }
    if(!find_r)
    {
        for(int i=0;i<back_tape[k].size();i++){
            if(back_tape[k][i]!='_'){
                find_r=true;
                r=-i-1;
                break;
            }
            else
            {
                continue;
            }
        }
    }
    if(find_r){
        return r;
    }
    else{
        return INT_MAX;
    }
}
void turningmachine::print_tape() {
    int l=find_l(0);
    int r=find_r(0);
    if (l == INT_MIN || r == INT_MAX) { std::cout << '\n'; return; }
    std::string out="";
    if(l<0 && r<0){
        for(int i=-l-1;i>=-r-1;i--){
            out.push_back(back_tape[0][i]);
        }
    }
    else if(l<0 && r>=0){
        for(int i=-l-1;i>=0;i--){
            out.push_back(back_tape[0][i]);
        }
        for(int i=0;i<=r;i++){
            out.push_back(tape[0][i]);
        }
    }
    else if(l>=0 && r>=0){
        for(int i=l;i<=r;i++){
            out.push_back(tape[0][i]);
        }
    }
    std::cout<<out<<'\n';
}
int has_bit(int a) { return (int)std::to_string(a).size(); }
char turningmachine::at(int t, int pos)  {
    if (pos >= 0) return pos < (int)tape[t].size() ? tape[t][pos] : '_';
    int idx = -pos - 1;
    return idx < (int)back_tape[t].size() ? back_tape[t][idx] : '_';
}
void turningmachine::print3(int true_l, int true_r,int g)
{
    int *a=new int[true_r - true_l + 1];
    int k=0;
    std::cout<< "Index"<< g <<"  : ";
    for(int j=true_l ;j<=true_r;j++) //打印格子编号
    {
        if(j>=0)
        {
            std::cout<< j << " ";
            a[k++]=j;
        }
        else
        {
            std::cout<< -j << " ";
            a[k++]=-j;
        }
    }
    std::cout<<'\n';
    std::cout<< "Tape"<< g <<"   : ";
    k=0;
    for(int j=true_l ;j<=true_r;j++) //纸带内容,应该注意到indexi 和 Tapei 的单元数目是一样的
    {
        int h=has_bit(a[k]);
        k++;
        std::cout<< at(g,j);
        for(int x= 0 ;x<h ;x++)
        {
            std::cout<<" ";
        }
    }
    std::cout<<'\n';
    std::cout<< "Head"<< g << "   : ";
    int true_index=tape_index[g] - true_l;
    for(int x=0;x<true_index;x++) //打印读写头
    {
        int space_sum=has_bit(a[x])+1;
        while(space_sum>0)
        {
            std::cout<<" ";
            space_sum--;
        }
    }
    std::cout<< "^"<<'\n';
    delete[] a;
} 
void turningmachine::print_verbase() {
    int n=tapesize;
    std::cout << "Step    : " << step <<'\n';
    std::string cur;
    for (const auto& [k, v] : id) {
        if (v == current_state) 
        {
            cur=k;
            break;
        }
    }
    std::cout << "State   : " << cur <<'\n';
    for(int i=0;i<n;i++)
    {
        int l=find_l(i);
        int r=find_r(i);
        int index=tape_index[i];
        int true_l,true_r;
        if(l==INT_MIN || r==INT_MAX) // 整条纸带为空
        {
            int disp = (tape_index[i] >= 0) ? tape_index[i] : -tape_index[i];
            std::cout << "Index" << i << "  : " << disp << '\n';
            std::cout<< "Tape"<< i <<"   : "<<"_"<<'\n';
            std::cout<< "Head"<< i << "   : "<< "^"<<'\n';
        }
        else if(l > index) // 读写头超过了非空格符最左端
        {
            true_l=index;
            true_r=r;
            print3(true_l,true_r,i);
        }
        else if(r < index ) //读写头超过了非空格符最右端
        {
            true_l=l;
            true_r=index;
            print3(true_l,true_r,i);
        }
        else
        {
            true_l=l;
            true_r=r;
            print3(true_l,true_r,i);
        }
    }
    std::cout<< "---------------------------------------------"<<'\n';

}
