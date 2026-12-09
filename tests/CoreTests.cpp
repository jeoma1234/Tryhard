#include "Lessons.h"
#include "Fx.h"
#include "Grading.h"
#include "QuestionBank.h"
#include "Exam.h"
#include "MiniApps.h"
#include <iostream>
int main(){
 int failures=0;
 auto test=[&](bool ok,const char* name){if(!ok){std::cerr<<name<<" failed\n";++failures;}};
 const auto& lessons=Lessons();test(lessons.size()==330,"lesson count");
 for(size_t i=0;i<lessons.size();++i){auto& l=lessons[i];test(!l.title.empty()&&!l.task.empty()&&!l.answer.empty(),"required lesson fields");test(CheckFormula(l.answer,l.answer),"reference answer");test((l.title.find(L"Examen")==0)==(i%11==10),"exam placement");}
 test(!CheckFormula(L"1 2",L"12"),"split number rejected");
 test(!CheckFormula(L"tr ue",L"true"),"split identifier rejected");
 test(!CheckFormula(L"1 < = 2",L"1 <= 2"),"split operator rejected");
 test(CheckFormula(L" ROUND( 1, 2 ) ",L"Round(1,2)"),"normalization");
 test(!CheckFormula(L"\"Hallo\"",L"\"hallo\""),"string case");
 test(ExtraQuestions().size()==300,"independent exam count");
 test(RequiredFunctionMatches(L" round(1,2)",L"Round(1,2)"),"required function");
 test(!RequiredFunctionMatches(L"1",L"Round(1,2)"),"required function missing");
 for(auto i:{2,3,5,6})test(!CanCompareResults(i,L"1+2"),"operator exercise cannot be bypassed by literal result");
 test(!CanCompareResults(7,L"Set(x,1)"),"behavior excluded");
 for(const auto& q:ExtraQuestions())test(!q.task.empty()&&!q.answer.empty(),"exam question fields");
 test(RequiredFunctionMatches(L"round(2,0)",L"Round(1,0)"),"required function");
 test(!RequiredFunctionMatches(L"2",L"Round(1,0)"),"required function cannot be skipped");
 ExamSession exam;for(int i=0;i<5;++i)exam.submit(i<4);test(exam.passed(),"passing score");exam.reset();for(int i=0;i<5;++i)exam.submit(i<3);test(!exam.passed(),"failing score");
 MiniApps apps;apps.increment();test(apps.counter==1,"counter");apps.reset();test(apps.counter==0,"reset");apps.add(L"Test");apps.toggle(0);test(apps.tasks.size()==1&&apps.tasks[0].done,"tasks");
 return failures?1:0;
}
