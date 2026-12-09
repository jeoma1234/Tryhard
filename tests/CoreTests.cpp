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
 // Exhaust every possible five-answer exam sequence and verify bounds.
 for(unsigned mask=0;mask<32;++mask){ExamSession e;unsigned correct=0;for(unsigned i=0;i<5;++i){bool ok=(mask&(1u<<i))!=0;correct+=ok;e.submit(ok);test(e.answered==i+1,"exam answer count");test(e.correct==correct,"exam correct count");test(e.complete()==(i==4),"exam completion boundary");test(e.passed()==(i==4&&correct>=4),"exam passing boundary");}e.submit(true);test(e.answered==5&&e.correct==correct,"exam extra submission ignored");e.reset();test(!e.complete()&&!e.passed()&&e.correct==0&&e.answered==0,"exam reset");}
 for(const auto& q:ExtraQuestions()){test(CheckFormula(q.answer,q.answer),"exam reference equality");test(!CheckFormula(L"",q.answer),"empty exam answer rejected");}
 for(const auto& l:lessons){test(!CheckFormula(L"",l.answer),"empty lesson answer rejected");test(CheckFormula(L" "+l.answer+L" ",l.answer),"lesson outer whitespace");}
 test(!CheckFormula(L"1 . 2",L"1.2"),"split decimal rejected");
 test(!CheckFormula(L"true & & false",L"true && false"),"split logical operator rejected");
 test(!CheckFormula(L"\"A B\"",L"\"AB\""),"string whitespace preserved");
 MiniApps edge;edge.toggle(0);edge.add(L"");test(edge.tasks.empty(),"empty task rejected");edge.add(L"One");edge.toggle(99);test(!edge.tasks[0].done,"invalid task index ignored");edge.toggle(0);edge.toggle(0);test(!edge.tasks[0].done,"task double toggle");
 return failures?1:0;
}
