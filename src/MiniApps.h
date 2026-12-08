#pragma once
#include <string>
#include <vector>
struct MiniTask {std::wstring title;bool done=false;};
struct MiniApps {
 double a=0,b=0; int counter=0;
 std::vector<MiniTask> tasks;
 double sum() const{return a+b;}
 void increment(){++counter;}
 void reset(){counter=0;}
 void add(std::wstring title){if(!title.empty())tasks.push_back({title,false});}
 void toggle(size_t i){if(i<tasks.size())tasks[i].done=!tasks[i].done;}
};
