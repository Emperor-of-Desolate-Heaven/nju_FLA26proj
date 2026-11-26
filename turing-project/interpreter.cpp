
#include "turningmachine.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <array>
#include <sstream>
#include <fstream>
bool is_space(char c) {
    return c == ' '  || c == '\t' || c == '\n' ||
           c == '\r' || c == '\v' || c == '\f';
}
//去除开头和尾部的空格
std::string trim(const std::string &s) {
    auto start = std::find_if_not(s.begin(), s.end(), is_space);
    auto end = std::find_if_not(s.rbegin(), s.rend(), is_space).base();
    return (start < end) ? std::string(start, end) : std::string();
}
//得到有效的一行完整内容
bool clean_line(std::string &line) {
    if (line.compare(0, 3, "\xEF\xBB\xBF") == 0)
        line.erase(0, 3);
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
    if (auto semi = line.find(';'); semi != std::string::npos)
        line.erase(semi);
    line = trim(line);
    return !line.empty();
}
//将字符串按指定分隔符分割为字符串向量
std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> out;
    std::istringstream in(s);
    std::string cur;
    while (std::getline(in, cur, sep))
        out.push_back(cur);
    return out;
}
bool turningmachine::get_states(std::string &input) {
    int length = input.length();
    if (length < 2 || input[1]!='Q') {
        return false;
    }
    auto l=input.find('{');
    auto r=input.find('}');
    std::string line=input.substr(l+1,r-l-1);
    std::vector<std::string> state_strings = split(line, ',');
    for(int i=0;i<state_strings.size();i++){
        std::string s = trim(state_strings[i]);   
        if (s.empty()) continue;                  
        id[s] = i;
        states.push_back(s);
    }
    by_state.assign(states.size(), {});
    return true;
}
bool turningmachine::get_startstates(std::string &input) {
    int length = input.length();
    if (length < 3 || (input[1]!='q' || input[2]!='0')) {
        return false;
    }
    auto l=input.find('=');
    if (l == std::string::npos) return false;
    std::string line=trim(input.substr(l+1));
    auto it = id.find(line);
    if (it == id.end()) return false;
    startstates.push_back(it->second);
    return true;
}
bool turningmachine::get_finalstates(std::string &input) {
    int length = input.length();
    if (length < 2 || input[1]!='F') {
        return false;
    }
    auto l=input.find('{');
    auto r=input.find('}');
    std::string line=input.substr(l+1,r-l-1);
    std::vector<std::string> f_state_strings = split(line, ',');
    for (int i = 0; i < (int)f_state_strings.size(); ++i) {
        std::string s = trim(f_state_strings[i]); 
        if (s.empty()) continue;
        auto it = id.find(s);
        if (it == id.end()) return false;
        finalstates.push_back(it->second);
    }
    return true;
}
bool turningmachine::get_sigma(std::string &input) {
    int length = input.length();
    if (length < 2 || input[1]!='S') {
        return false;
    }
    auto l=input.find('{');
    auto r=input.find('}');
    std::string line=input.substr(l+1,r-l-1);
    std::vector<std::string> symbols = split(line, ',');
    for(std::string symbol : symbols){
        std::string s=trim(symbol);
        in_sigma[static_cast<unsigned char>(s[0])] = true;
    }
    return true;
}
bool turningmachine::get_gamma(std::string &input) {
    int length = input.length();
    if (length < 2 || input[1]!='G') {
        return false;
    }
    auto l=input.find('{');
    auto r=input.find('}');
    std::string line=input.substr(l+1,r-l-1);
    std::vector<std::string> symbols = split(line, ',');
    for(const std::string symbol : symbols){
        std::string s=trim(symbol);
        in_gamma[static_cast<unsigned char>(s[0])] = true;
    }
    return true;
}
bool turningmachine::get_tapesize(std::string &input) {
    if (input.rfind("#N", 0) != 0) {
        return false;
    }
    auto eq = input.find('=');
    if (eq == std::string::npos) {
        return false;
    }
    std::string value = trim(input.substr(eq + 1));
    if (value.empty() ||
        value.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    int count = std::stoi(value);
    if (count < 1) {
        return false;
    }
    tapesize = count;  
    return true;
}
void turningmachine::init_tape() {
    const std::size_t kPad = 1024;                       // 每条带预留的格子数
    tape.assign(tapesize, std::string(kPad, '_'));
    back_tape.assign(tapesize, std::string(kPad, '_'));
    tape_index.assign(tapesize, 0);
}
bool turningmachine::insert_delta(std::string &input){
    std::istringstream in(input);
    std::string from, read, write, dir, to;
    if (!(in >> from >> read >> write >> dir >> to)) return false;

    auto itf = id.find(from);
    auto itt = id.find(to);
    if (itf == id.end() || itt == id.end()) return false;

    if ((int)read.size() != tapesize ||
        (int)write.size() != tapesize ||
        (int)dir.size() != tapesize) return false;

    transition t;
    t.current_state = itf->second;
    t.current_symbol = read;
    t.next_symbol = write;
    t.direction = dir;
    t.next_state = itt->second;

    int idx = (int)delta.size();
    delta.push_back(t);
    by_state[t.current_state].push_back(idx);
    return true;
}
bool turningmachine::get_turningmachine(const std::string &filename) {
    std::ifstream fin(filename);
    if (!fin) return false; 
    std::string line;
    while (std::getline(fin, line)) {
        if (!clean_line(line)) continue;
        if (line[0] == '#') 
        {
            if (line.rfind("#Q", 0) == 0) {
                if (!get_states(line)) return false;
            } else if (line.rfind("#q0", 0) == 0) {
                if (!get_startstates(line)) return false;
            } else if (line.rfind("#F", 0) == 0) {
                if (!get_finalstates(line)) return false;
            } else if (line.rfind("#S", 0) == 0) {
                if (!get_sigma(line)) return false;
            } else if (line.rfind("#G", 0) == 0) {
                if (!get_gamma(line)) return false;
            } else if (line.rfind("#N", 0) == 0) {
                if (!get_tapesize(line)) return false;
            } else if (line.rfind("#B", 0) == 0) {
                continue; // Ignore the blank symbol line
                }
              else {
                return false; 
            }
        }   
        else 
        {
            if (!insert_delta(line)) return false;
        }
    }
    if (tapesize <= 0 || states.empty() || startstates.empty()) return false;
    init_tape();
    return true;
}