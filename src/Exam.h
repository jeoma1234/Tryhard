#pragma once
#include <cstddef>
struct ExamSession {
 static constexpr std::size_t Questions=5, Passing=4;
 std::size_t answered=0, correct=0;
 void submit(bool ok){if(answered<Questions){++answered;if(ok)++correct;}}
 bool complete() const{return answered==Questions;}
 bool passed() const{return complete()&&correct>=Passing;}
 void reset(){answered=correct=0;}
};
