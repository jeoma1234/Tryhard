#define NOMINMAX
#include <windows.h>
#include <richedit.h>
#include <commctrl.h>
#include <cwctype>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include "Lessons.h"
#include "Fx.h"
#include "Grading.h"
#include "Exam.h"
#include "QuestionBank.h"
#include "EngineClient.h"
#include <thread>
#include <memory>
#include <random>
#include <array>
#include "MiniApps.h"
#include "Studio.h"
static HWND heading,body,editor,status,check,hint,sidebar,feedback;
static HFONT titleFont,codeFont,uiFont;
static HBRUSH bg,field;
static bool finished=false, coloring=false;
static size_t unlocked=0;
static std::wstring savePath;
static HWND moduleLabel,runButton,modulePicker,searchBox,playButton;
static bool playground=false,dashboard=false;
static bool largeText=false, lightTheme=false;
static COLORREF ink(){return lightTheme?RGB(25,32,45):RGB(232,235,245);}
static COLORREF panel(){return lightTheme?RGB(255,255,255):RGB(36,43,56);}
static COLORREF canvas(){return lightTheme?RGB(242,245,249):RGB(24,29,39);}
static HWND homeButton,functionsBox,progressBar;
static WNDPROC oldEditorProc;
static HWND suggestions;
static HWND lineInfo;
static long prefixStart=0,prefixEnd=0;
static bool inserting=false;
static const wchar_t* functions[]={L"If(condition, then, else)",L"Switch(value, match, result)",L"Set(variable, value)",L"With(record, formula)",L"Filter(table, condition)",L"LookUp(table, condition)",L"Sort(table, formula)",L"Collect(collection, item)",L"ClearCollect(collection, item)",L"Patch(source, record, changes)",L"CountRows(table)",L"Sum(table, formula)",L"Text(value, format)",L"Value(text)",L"IsBlank(value)",L"Coalesce(value, fallback)",L"Notify(message, type)",L"Navigate(screen)",L"Round(number, digits)",L"Concat(table, formula)",L"Average(table, formula)",L"Min(table, formula)",L"Max(table, formula)",L"Left(text, count)",L"Right(text, count)",L"Mid(text, start, count)",L"Len(text)",L"Trim(text)",L"Lower(text)",L"Upper(text)",L"Today()",L"Now()",L"Date(year, month, day)",L"DateAdd(date, amount, unit)",L"IsEmpty(table)",L"First(table)",L"Last(table)",L"Distinct(table, formula)",L"AddColumns(table, name, formula)",L"ShowColumns(table, column)",L"ForAll(table, formula)",L"IfError(value, fallback)",L"Remove(source, record)",L"UpdateIf(source, condition, changes)",L"Reset(control)",L"SubmitForm(form)",L"NewForm(form)",L"EditForm(form)",L"Back()",L"Sequence(count)",L"StartsWith(text, prefix)",L"EndsWith(text, suffix)",L"Split(text, separator)",L"Substitute(text, old, new)",L"CountIf(table, condition)",L"SortByColumns(table, column)",L"DateDiff(start, end)",L"IsMatch(text, pattern)",L"Not(value)",L"Abs(number)",L"Mod(number, divisor)",L"Power(base, exponent)"};
static std::vector<size_t> visibleLessons;
static std::vector<std::wstring> drafts;
static const wchar_t* modules[]={L"Basis",L"Rekenen",L"Tekst",L"Logica",L"Variabelen",L"Controls",L"Datatypes",L"Datum en tijd",L"Records",L"Tabellen",L"Collecties",L"Filteren",L"Sorteren",L"Transformaties",L"Iteraties",L"Galleries",L"Formulieren",L"Validatie",L"Patch",L"Navigatie",L"Fouten",L"SharePoint",L"Dataverse",L"Delegation",L"Componenten",L"Named formulas",L"Performance",L"Architectuur",L"Projecten",L"Eindproject"};
static constexpr UINT EngineDone=WM_APP+1, GradeDone=WM_APP+2;
struct GradeResult{size_t lesson;bool correct;std::wstring message;};
static bool grading=false;
static std::array<size_t,5> examQuestions{};
static unsigned attempts=0,correctAttempts=0;
static HWND miniButton;
static std::array<unsigned,330> mistakes{};
static bool review=false;
static unsigned streak=0,bestStreak=0;
static ExamSession exam;
static size_t examIndex=static_cast<size_t>(-1);

static void save(){WritePrivateProfileStringW(L"Stats",L"Streak",std::to_wstring(streak).c_str(),savePath.c_str());WritePrivateProfileStringW(L"Stats",L"BestStreak",std::to_wstring(bestStreak).c_str(),savePath.c_str());for(size_t i=0;i<mistakes.size();++i)if(mistakes[i])WritePrivateProfileStringW(L"Review",std::to_wstring(i).c_str(),std::to_wstring(mistakes[i]).c_str(),savePath.c_str());WritePrivateProfileStringW(L"Stats",L"Attempts",std::to_wstring(attempts).c_str(),savePath.c_str());WritePrivateProfileStringW(L"Stats",L"Correct",std::to_wstring(correctAttempts).c_str(),savePath.c_str());WritePrivateProfileStringW(L"Progress",L"Lesson",std::to_wstring(unlocked).c_str(),savePath.c_str());WritePrivateProfileStringW(L"Progress",L"Finished",finished?L"1":L"0",savePath.c_str());}
static void highlight(){if(coloring)return;coloring=true;CHARRANGE old{};SendMessageW(editor,EM_EXGETSEL,0,(LPARAM)&old);int n=GetWindowTextLengthW(editor);std::wstring s(n+1,L'\0');GetWindowTextW(editor,s.data(),n+1);s.resize(n);SendMessageW(editor,WM_SETREDRAW,FALSE,0);auto paint=[](long a,long b,COLORREF color){CHARRANGE r{a,b};SendMessageW(editor,EM_EXSETSEL,0,(LPARAM)&r);CHARFORMAT2W cf{};cf.cbSize=sizeof(cf);cf.dwMask=CFM_COLOR;cf.crTextColor=color;SendMessageW(editor,EM_SETCHARFORMAT,SCF_SELECTION,(LPARAM)&cf);};paint(0,n,ink());for(int i=0;i<n;){int a=i;if(s[i]==L'"'){++i;while(i<n){if(s[i++]==L'"'){if(i<n&&s[i]==L'"'){++i;continue;}break;}}paint(a,i,lightTheme?RGB(0,110,45):RGB(155,220,150));}else if(iswdigit(s[i])){while(i<n&&(iswdigit(s[i])||s[i]==L'.'))++i;paint(a,i,lightTheme?RGB(150,75,0):RGB(245,190,115));}else if(iswalpha(s[i])||s[i]==L'_'){while(i<n&&(iswalnum(s[i])||s[i]==L'_'))++i;int j=i;while(j<n&&iswspace(s[j]))++j;if(j<n&&s[j]==L'(')paint(a,i,lightTheme?RGB(25,65,170):RGB(145,180,255));}else ++i;}SendMessageW(editor,EM_EXSETSEL,0,(LPARAM)&old);SendMessageW(editor,WM_SETREDRAW,TRUE,0);InvalidateRect(editor,nullptr,TRUE);coloring=false;}
static size_t indexLesson=0;
static bool isExam(){return indexLesson%11==10;}
static size_t examQuestion(){return examQuestions[exam.answered];}
static void shuffleExam(){std::array<size_t,10> pool{};auto module=indexLesson/11;pool[0]=Lessons().size()+module;for(size_t i=1;i<10;++i)pool[i]=Lessons().size()+30+module*9+i-1;std::mt19937 rng(std::random_device{}());std::shuffle(pool.begin(),pool.end(),rng);std::copy_n(pool.begin(),5,examQuestions.begin());}
static const Lesson& currentExamQuestion(){auto i=examQuestion();return i<Lessons().size()?Lessons()[i]:ExtraQuestions()[i-Lessons().size()];}
static void examView(){if(examIndex!=indexLesson||exam.complete()){exam.reset();examIndex=indexLesson;shuffleExam();}auto& q=currentExamQuestion();auto title=L"Examen "+std::to_wstring(indexLesson/11+1)+L" - Vraag "+std::to_wstring(exam.answered+1)+L"/5";SetWindowTextW(heading,title.c_str());SetWindowTextW(body,(L"Beantwoord zelfstandig. Minimaal 4 van 5 correct.\r\n\r\n"+q.task).c_str());SetWindowTextW(editor,L"");EnableWindow(hint,FALSE);EnableWindow(runButton,FALSE);SetWindowTextW(check,L"Antwoord indienen");}
static std::wstring readText(HWND h){int n=GetWindowTextLengthW(h);std::wstring s(n+1,L'\0');GetWindowTextW(h,s.data(),n+1);s.resize(n);return s;}
static void suggest(){
 if(!suggestions||inserting||coloring||dashboard||(!playground&&isExam()))return;
 CHARRANGE sel{};SendMessageW(editor,EM_EXGETSEL,0,(LPARAM)&sel);auto s=readText(editor);
 if(sel.cpMin!=sel.cpMax||sel.cpMin<0||size_t(sel.cpMin)>s.size()){ShowWindow(suggestions,SW_HIDE);return;}
 prefixEnd=sel.cpMin;prefixStart=prefixEnd;while(prefixStart>0&&(iswalnum(s[prefixStart-1])||s[prefixStart-1]==L'_'))--prefixStart;
 bool quoted=false;for(long j=0;j<prefixStart;++j)if(s[j]==L'"')quoted=!quoted;if(quoted){ShowWindow(suggestions,SW_HIDE);return;}
 auto prefix=s.substr(prefixStart,prefixEnd-prefixStart);for(auto& ch:prefix)ch=towlower(ch);
 SendMessageW(suggestions,LB_RESETCONTENT,0,0);
 if(prefix.empty()){ShowWindow(suggestions,SW_HIDE);return;}
 for(auto fn:functions){std::wstring name=fn;name=name.substr(0,name.find(L'('));for(auto& ch:name)ch=towlower(ch);if(name.rfind(prefix,0)==0)SendMessageW(suggestions,LB_ADDSTRING,0,(LPARAM)fn);}
 for(auto literal:{L"true",L"false",L"Blank()",L"ThisItem",L"ThisRecord",L"Parent",L"Self",L"varCount",L"taskCount",L"txtPrijs",L"varActiveSection",L"varOmgevingID",L"Owners",L"Products",L"Tasks"}){std::wstring lower=literal;for(auto& ch:lower)ch=towlower(ch);if(lower.rfind(prefix,0)==0)SendMessageW(suggestions,LB_ADDSTRING,0,(LPARAM)literal);}
 // Discover identifiers declared by Set and collection functions in the current formula.
 for(size_t p=0;p<s.size();){if(s[p]==L'"'){++p;while(p<s.size()){if(s[p++]==L'"'){if(p<s.size()&&s[p]==L'"'){++p;continue;}break;}}continue;}if(!iswalpha(s[p])){++p;continue;}size_t a=p++;while(p<s.size()&&(iswalnum(s[p])||s[p]==L'_'))++p;auto fn=s.substr(a,p-a);for(auto& ch:fn)ch=towlower(ch);if(fn!=L"set"&&fn!=L"collect"&&fn!=L"clearcollect")continue;while(p<s.size()&&iswspace(s[p]))++p;if(p==s.size()||s[p]!=L'(')continue;++p;while(p<s.size()&&iswspace(s[p]))++p;size_t start=p;while(p<s.size()&&(iswalnum(s[p])||s[p]==L'_'))++p;if(start==p)continue;auto name=s.substr(start,p-start);auto lower=name;for(auto& ch:lower)ch=towlower(ch);if(lower.rfind(prefix,0)==0&&SendMessageW(suggestions,LB_FINDSTRINGEXACT,-1,(LPARAM)name.c_str())==LB_ERR)SendMessageW(suggestions,LB_ADDSTRING,0,(LPARAM)name.c_str());}
 if(SendMessageW(suggestions,LB_GETCOUNT,0,0)>0){SendMessageW(suggestions,LB_SETCURSEL,0,0);POINTL caret{};SendMessageW(editor,EM_POSFROMCHAR,(WPARAM)&caret,sel.cpMin);
 HWND parent=GetParent(editor);POINT pos{caret.x,caret.y};MapWindowPoints(editor,parent,&pos,1);
 RECT bounds{};GetClientRect(parent,&bounds);
 HDC dc=GetDC(editor);int lineHeight=24;if(dc){auto font=SendMessageW(editor,WM_GETFONT,0,0);auto previous=font?SelectObject(dc,(HGDIOBJ)font):nullptr;TEXTMETRICW tm{};if(GetTextMetricsW(dc,&tm))lineHeight=tm.tmHeight+tm.tmExternalLeading;if(previous)SelectObject(dc,previous);ReleaseDC(editor,dc);}
 int popupWidth=std::min(440,(int)bounds.right),popupHeight=std::min(125,(int)bounds.bottom);
 int x=std::clamp((int)pos.x,0,std::max(0,(int)bounds.right-popupWidth));
 int y=pos.y+lineHeight;if(y+popupHeight>bounds.bottom)y=pos.y-popupHeight;
 y=std::clamp(y,0,std::max(0,(int)bounds.bottom-popupHeight));
 SetWindowPos(suggestions,HWND_TOP,x,y,popupWidth,popupHeight,SWP_NOACTIVATE|SWP_SHOWWINDOW);InvalidateRect(suggestions,nullptr,TRUE);}else ShowWindow(suggestions,SW_HIDE);
}
static void acceptSuggestion(){auto i=SendMessageW(suggestions,LB_GETCURSEL,0,0);if(i==LB_ERR)return;auto n=SendMessageW(suggestions,LB_GETTEXTLEN,i,0);std::wstring sig(n+1,L'\0');SendMessageW(suggestions,LB_GETTEXT,i,(LPARAM)sig.data());sig.resize(n);auto name=sig.find(L'(')==std::wstring::npos?sig:sig.substr(0,sig.find(L'('))+L"(";CHARRANGE r{prefixStart,prefixEnd};inserting=true;SendMessageW(editor,EM_EXSETSEL,0,(LPARAM)&r);SendMessageW(editor,EM_REPLACESEL,TRUE,(LPARAM)name.c_str());inserting=false;ShowWindow(suggestions,SW_HIDE);SetWindowTextW(feedback,sig.c_str());SetFocus(editor);}
static void updateLineInfo(){if(!lineInfo||!editor)return;CHARRANGE r{};SendMessageW(editor,EM_EXGETSEL,0,(LPARAM)&r);auto line=SendMessageW(editor,EM_EXLINEFROMCHAR,0,r.cpMin);auto start=SendMessageW(editor,EM_LINEINDEX,line,0);auto label=L"Regel "+std::to_wstring(line+1)+L" | Kolom "+std::to_wstring(r.cpMin-start+1);SetWindowTextW(lineInfo,label.c_str());}
static LRESULT CALLBACK editorProc(HWND h,UINT m,WPARAM wp,LPARAM lp){
 if(m==WM_KEYDOWN&&suggestions&&IsWindowVisible(suggestions)){auto i=SendMessageW(suggestions,LB_GETCURSEL,0,0);auto n=SendMessageW(suggestions,LB_GETCOUNT,0,0);if(wp==VK_DOWN||wp==VK_UP){SendMessageW(suggestions,LB_SETCURSEL,std::clamp<LRESULT>(i+(wp==VK_DOWN?1:-1),0,n-1),0);return 0;}if(wp==VK_TAB||wp==VK_RETURN){acceptSuggestion();return 0;}if(wp==VK_ESCAPE){ShowWindow(suggestions,SW_HIDE);return 0;}}
 auto result=CallWindowProcW(oldEditorProc,h,m,wp,lp);if(m==WM_KEYUP||m==WM_LBUTTONUP||m==WM_CHAR)updateLineInfo();return result;
}
static void saveDraft(){if(!playground&&!dashboard&&!isExam()&&indexLesson<drafts.size()){drafts[indexLesson]=readText(editor);auto path=std::filesystem::path(savePath).parent_path()/(L"lesson-"+std::to_wstring(indexLesson)+L".fx");std::ofstream out(path,std::ios::binary|std::ios::trunc);auto& value=drafts[indexLesson];out.write(reinterpret_cast<const char*>(value.data()),value.size()*sizeof(wchar_t));}}
static void fillSidebar(){SendMessageW(sidebar,LB_RESETCONTENT,0,0);visibleLessons.clear();auto q=readText(searchBox);for(auto& ch:q)ch=towlower(ch);auto mod=SendMessageW(modulePicker,CB_GETCURSEL,0,0);for(size_t i=0;i<Lessons().size();++i){if(mod>0&&i/11!=(size_t)(mod-1))continue;auto name=Lessons()[i].title;auto lower=name;for(auto& ch:lower)ch=towlower(ch);if(!q.empty()&&lower.find(q)==std::wstring::npos)continue;visibleLessons.push_back(i);auto label=(i<unlocked||finished?L"":i>unlocked?L"[Slot] ":L"> ")+name+(i<unlocked||finished?L"  Done":L"");SendMessageW(sidebar,LB_ADDSTRING,0,(LPARAM)label.c_str());if(i==indexLesson)SendMessageW(sidebar,LB_SETCURSEL,visibleLessons.size()-1,0);}}
static void relayout(){if(!editor)return;auto w=GetParent(editor);RECT r{};GetClientRect(w,&r);SendMessageW(w,WM_SIZE,SIZE_RESTORED,MAKELPARAM(r.right,r.bottom));}
static void render(){
 if(suggestions)ShowWindow(suggestions,SW_HIDE);inserting=true;
 playground=false;dashboard=false;relayout();ShowWindow(editor,SW_SHOW);ShowWindow(lineInfo,SW_SHOW);ShowWindow(functionsBox,SW_SHOW);EnableWindow(runButton,TRUE);EnableWindow(check,!grading);SetWindowTextW(homeButton,L"Dashboard");SetWindowTextW(playButton,L"Playground");
 auto& l=Lessons()[indexLesson];
 SetWindowTextW(heading,l.title.c_str());
 fillSidebar();
 SetWindowTextW(feedback,L"Schrijf je formule en klik op Controleer. Gebruik de hint als je vastloopt.");
 auto t=l.theory+L"\r\n\r\nLeerdoel: begrijp de functie of eigenschap, schrijf de formule zelfstandig en controleer het resultaat.\r\n\r\nOpdracht: "+l.task+L"\r\nGebruik Engelse functienamen, komma\u2019s en puntdecimalen. Test je formule met Uitvoeren wanneer de opdracht geen Canvas-controls vereist.";
 SetWindowTextW(body,t.c_str());SetWindowTextW(editor,drafts[indexLesson].c_str());
 size_t done=finished?Lessons().size():unlocked;size_t exams=done/11;auto rank=exams>=30?L"Master":exams>=25?L"Diamond":exams>=20?L"Platinum":exams>=15?L"Gold":exams>=10?L"Silver":exams>=5?L"Bronze":L"Unranked";
 auto s=std::wstring(rank)+L" | XP: "+std::to_wstring((done-exams)*100+exams*300)+L" | Lessen: "+std::to_wstring(done-exams)+L"/300 | Examens: "+std::to_wstring(exams)+L"/30";SetWindowTextW(moduleLabel,(L"Module "+std::to_wstring(indexLesson/11+1)).c_str());
 SetWindowTextW(status,s.c_str());SendMessageW(progressBar,PBM_SETPOS,done,0);EnableWindow(hint,!l.tip.empty());SetWindowTextW(check,L"Controleer formule");EnableWindow(functionsBox,!isExam());if(isExam())examView();inserting=false;
}
static void showDashboard(){if(suggestions)ShowWindow(suggestions,SW_HIDE);saveDraft();dashboard=true;playground=false;relayout();size_t done=finished?Lessons().size():unlocked;auto exams=done/11;auto msg=L"Welkom bij Power Fx Academy!\r\n\r\nLessen voltooid: "+std::to_wstring(done-exams)+L" / 300\r\nExamens behaald: "+std::to_wstring(exams)+L" / 30\r\n\r\nPogingen: "+std::to_wstring(attempts)+L" | Correct: "+std::to_wstring(correctAttempts)+L"\r\nTrofeeën: "+std::wstring(done>=1?L"Eerste stap  ":L"")+std::wstring(bestStreak>=10?L"Perfecte reeks  ":L"")+std::wstring(exams>=5?L"Brons  ":L"")+std::wstring(finished?L"Master":L"")+L"\r\nBeste reeks: "+std::to_wstring(bestStreak)+L"\r\nLevel: "+std::to_wstring(1+done/5)+L"\r\n\r\nVolgende les: "+(finished?std::wstring(L"Alle modules voltooid!"):Lessons()[unlocked].title)+L"\r\nKies Verder leren om te hervatten, of selecteer een vrijgespeelde les.";SetWindowTextW(heading,L"Jouw dashboard");SetWindowTextW(body,msg.c_str());ShowWindow(editor,SW_HIDE);ShowWindow(lineInfo,SW_HIDE);ShowWindow(functionsBox,SW_HIDE);EnableWindow(check,FALSE);EnableWindow(hint,FALSE);EnableWindow(runButton,FALSE);SetWindowTextW(homeButton,L"Verder leren");SetWindowTextW(feedback,L"");}
static MiniApps mini;
static HWND miniValue,miniInput,miniList,miniFormula,miniResult,miniPrice,miniProject;
static bool miniApply=false;
static void saveProjectFormula(){
 auto index=SendMessageW(miniProject,CB_GETCURSEL,0,0);if(index<0||index>=10)return;
 auto path=std::filesystem::path(savePath).parent_path()/(L"project-"+std::to_wstring(index)+L".fx");
 auto value=readText(miniFormula);std::ofstream out(path,std::ios::binary|std::ios::trunc);out.write(reinterpret_cast<const char*>(value.data()),value.size()*sizeof(wchar_t));
}
static void loadProjectFormula(int index){
 auto path=std::filesystem::path(savePath).parent_path()/(L"project-"+std::to_wstring(index)+L".fx");
 std::error_code e;auto bytes=std::filesystem::file_size(path,e);if(e||bytes>16000||bytes%sizeof(wchar_t))return;
 std::wstring value(bytes/sizeof(wchar_t),L'\0');std::ifstream in(path,std::ios::binary);if(in.read(reinterpret_cast<char*>(value.data()),bytes))SetWindowTextW(miniFormula,value.c_str());
}
static int activeProject=0;

static constexpr UINT MiniDone=WM_APP+12;
static LRESULT CALLBACK miniProc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 if(m==WM_CREATE){auto add=[&](const wchar_t* cls,const wchar_t* label,int x,int y,int width,int height,int id,DWORD style=0){return CreateWindowW(cls,label,WS_CHILD|WS_VISIBLE|style,x,y,width,height,w,(HMENU)(INT_PTR)id,GetModuleHandleW(nullptr),nullptr);};
 add(L"STATIC",L"Teller - Set(varCount, varCount + 1)",20,15,440,25,0);miniValue=add(L"STATIC",L"0",20,45,200,30,0);add(L"BUTTON",L"+ 1",20,80,100,35,1);add(L"BUTTON",L"Reset",130,80,100,35,2);
 add(L"STATIC",L"Takenlijst - Collect en UpdateIf",20,140,440,25,0);miniInput=add(L"EDIT",L"",20,170,290,30,0,WS_BORDER|ES_AUTOHSCROLL);add(L"BUTTON",L"Toevoegen",320,170,120,30,3);miniList=add(L"LISTBOX",L"",20,210,420,150,0,WS_BORDER|WS_VSCROLL);add(L"BUTTON",L"Wissel voltooid",20,370,180,35,4);miniProject=add(L"COMBOBOX",L"",20,410,440,150,6,CBS_DROPDOWNLIST);for(auto name:{L"Teller: bereken met varCount",L"BTW: bereken met txtPrijs.Text",L"Taken: bereken met taskCount",L"Productcatalogus: filter op prijs",L"Voorraad: tel producten",L"Klanten: zoek eigenaar",L"Goedkeuring: controleer bedrag",L"Dashboard: gemiddelde prijs",L"Omgevingen: filter eigenaars",L"Eindproject: valideer invoer"})SendMessageW(miniProject,CB_ADDSTRING,0,(LPARAM)name);SendMessageW(miniProject,CB_SETCURSEL,0,0);miniPrice=add(L"EDIT",L"100",20,545,290,28,7,WS_BORDER|ES_AUTOHSCROLL);add(L"STATIC",L"Prijsinvoer",320,545,120,28,0);add(L"BUTTON",L"Resultaat naar teller",20,580,220,30,8);miniFormula=add(L"EDIT",L"varCount + 1",20,445,290,30,0,WS_BORDER|ES_AUTOHSCROLL);add(L"BUTTON",L"Uitvoeren",320,445,120,30,5);miniResult=add(L"STATIC",L"",20,485,440,65,0);activeProject=0;loadProjectFormula(0);return 0;}
 if(m==WM_CLOSE){saveProjectFormula();DestroyWindow(w);return 0;}
 if(m==MiniDone){std::unique_ptr<EngineResult> r(reinterpret_cast<EngineResult*>(lp));SetWindowTextW(miniResult,r->text.c_str());if(miniApply&&r->ok){try{size_t used=0;int value=std::stoi(r->text,&used);if(used==r->text.size()){mini.counter=value;SetWindowTextW(miniValue,std::to_wstring(value).c_str());}else SetWindowTextW(miniResult,L"Gebruik een geheel getal voor de teller.");}catch(...){SetWindowTextW(miniResult,L"Gebruik een geldig geheel getal voor de teller.");}}EnableWindow(GetDlgItem(w,5),TRUE);EnableWindow(GetDlgItem(w,8),TRUE);return 0;}
 if(m==WM_COMMAND){if(LOWORD(wp)==6&&HIWORD(wp)==CBN_SELCHANGE){auto i=SendMessageW(miniProject,CB_GETCURSEL,0,0);static const wchar_t* examples[]={L"varCount+1",L"Round(Value(txtPrijs.Text)*1.21,2)",L"taskCount",L"Filter(Products,Price>Value(txtPrijs.Text))",L"CountRows(Products)",L"LookUp(Owners,ID=1,Naam)",L"If(Value(txtPrijs.Text)>100,\"Goedkeuring nodig\",\"Goedgekeurd\")",L"Average(Products,Price)",L"Filter(Owners,OmgevingID=1)",L"If(IsBlank(Trim(txtPrijs.Text)),\"Verplicht\",\"OK\")"};if(i>=0&&i<10){SendMessageW(miniProject,CB_SETCURSEL,activeProject,0);saveProjectFormula();SendMessageW(miniProject,CB_SETCURSEL,i,0);activeProject=(int)i;SetWindowTextW(miniFormula,examples[i]);loadProjectFormula(activeProject);}return 0;}if(LOWORD(wp)==5||LOWORD(wp)==8){miniApply=LOWORD(wp)==8;EnableWindow(GetDlgItem(w,8),FALSE);auto price=readText(miniPrice);std::wstring escaped;for(auto ch:price){escaped+=ch;if(ch==L'"')escaped+=ch;}auto formula=L"With({varCount:"+std::to_wstring(mini.counter)+L",taskCount:"+std::to_wstring(mini.tasks.size())+L",txtPrijs:{Text:\""+escaped+L"\"}}, "+readText(miniFormula)+L")";EnableWindow(GetDlgItem(w,5),FALSE);std::thread([w,formula]{auto r=std::make_unique<EngineResult>(EvaluateFormula(formula));if(PostMessageW(w,MiniDone,0,(LPARAM)r.get()))r.release();}).detach();return 0;}switch(LOWORD(wp)){case 1:mini.increment();break;case 2:mini.reset();break;case 3:if(!readText(miniInput).empty())mini.add(readText(miniInput));SetWindowTextW(miniInput,L"");break;case 4:{auto i=SendMessageW(miniList,LB_GETCURSEL,0,0);if(i!=LB_ERR)mini.toggle(i);break;}}SetWindowTextW(miniValue,std::to_wstring(mini.counter).c_str());SendMessageW(miniList,LB_RESETCONTENT,0,0);for(auto& t:mini.tasks){auto label=(t.done?L"[OK] ":L"[ ] ")+t.title;SendMessageW(miniList,LB_ADDSTRING,0,(LPARAM)label.c_str());}return 0;}return DefWindowProcW(w,m,wp,lp);}
static void openMini(HWND owner){WNDCLASSW wc{};wc.lpfnWndProc=miniProc;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"AcademyMini";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&wc);mini=MiniApps{};auto w=CreateWindowW(wc.lpszClassName,L"Mini-apps - gedragsdemonstratie",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU, CW_USEDEFAULT,CW_USEDEFAULT,490,690,owner,nullptr,wc.hInstance,nullptr);if(w){EnableWindow(owner,FALSE);ShowWindow(w,SW_SHOW);MSG msg;while(IsWindow(w)&&GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}EnableWindow(owner,TRUE);SetActiveWindow(owner);}}
static HWND control(HWND parent,const wchar_t* cls,const wchar_t* title,DWORD style,int x,int y,int w,int h,int id=0){
 if(lstrcmpiW(cls,L"BUTTON")==0)style|=BS_OWNERDRAW;
 auto c=CreateWindowW(cls,title,WS_CHILD|WS_VISIBLE|style,x,y,w,h,parent,(HMENU)(INT_PTR)id,GetModuleHandleW(nullptr),nullptr);
 SendMessageW(c,WM_SETFONT,(WPARAM)uiFont,TRUE);return c;
}
static LRESULT CALLBACK proc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_CREATE:{
 bg=CreateSolidBrush(RGB(24,29,39));field=CreateSolidBrush(RGB(36,43,56));
 uiFont=CreateFontW(-17,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 titleFont=CreateFontW(-27,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 codeFont=CreateFontW(-19,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Consolas");
 homeButton=control(w,L"BUTTON",L"Dashboard",WS_TABSTOP,24,18,240,32,9);
 control(w,L"BUTTON",L"App Studio",WS_TABSTOP,24,110,240,30,16);
 miniButton=control(w,L"BUTTON",L"Mini-apps",WS_TABSTOP,24,52,115,28,12);control(w,L"BUTTON",L"Herhalen",WS_TABSTOP,144,52,120,28,13);
 control(w,L"BUTTON",L"Tekst +/-",WS_TABSTOP,24,80,115,26,14);control(w,L"BUTTON",L"Thema",WS_TABSTOP,144,80,120,26,15);
 moduleLabel=control(w,L"STATIC",L"Module",0,24,80,0,0);
 modulePicker=control(w,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_VSCROLL|WS_TABSTOP,24,148,240,350,6);SendMessageW(modulePicker,CB_ADDSTRING,0,(LPARAM)L"Alle modules");for(auto m:modules)SendMessageW(modulePicker,CB_ADDSTRING,0,(LPARAM)m);SendMessageW(modulePicker,CB_SETCURSEL,0,0);
 searchBox=control(w,L"EDIT",L"",WS_BORDER|WS_TABSTOP|ES_AUTOHSCROLL,24,185,240,28,7);SendMessageW(searchBox,EM_SETCUEBANNER,TRUE,(LPARAM)L"Zoek les...");
 sidebar=control(w,L"LISTBOX",L"",LBS_NOINTEGRALHEIGHT|LBS_NOTIFY|LBS_OWNERDRAWFIXED|LBS_HASSTRINGS|WS_VSCROLL|WS_TABSTOP,24,223,240,327,3);

 heading=control(w,L"STATIC",L"",0,290,18,670,40);
 SendMessageW(heading,WM_SETFONT,(WPARAM)titleFont,TRUE);
 body=control(w,L"EDIT",L"",ES_MULTILINE|ES_READONLY|WS_VSCROLL,290,75,670,150);
 functionsBox=control(w,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_VSCROLL|WS_TABSTOP,290,235,670,300,10);SendMessageW(functionsBox,CB_ADDSTRING,0,(LPARAM)L"Functiebibliotheek - kies een functie");for(auto fn:functions)SendMessageW(functionsBox,CB_ADDSTRING,0,(LPARAM)fn);SendMessageW(functionsBox,CB_SETCURSEL,0,0);
 editor=control(w,MSFTEDIT_CLASS,L"",ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL|WS_BORDER|WS_TABSTOP,290,302,670,158,4);
 lineInfo=control(w,L"STATIC",L"Regel 1 | Kolom 1",0,290,275,300,22);
 SendMessageW(body,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(12,12));SendMessageW(editor,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(12,12));SendMessageW(editor,EM_SETBKGNDCOLOR,0,RGB(36,43,56));SendMessageW(editor,EM_SETEVENTMASK,0,ENM_CHANGE);
 SendMessageW(editor,WM_SETFONT,(WPARAM)codeFont,TRUE);
 suggestions=control(w,L"LISTBOX",L"",WS_BORDER|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT,300,300,440,125,11);ShowWindow(suggestions,SW_HIDE);oldEditorProc=(WNDPROC)SetWindowLongPtrW(editor,GWLP_WNDPROC,(LONG_PTR)editorProc);
 check=control(w,L"BUTTON",L"Controleer formule",WS_TABSTOP,290,475,190,38,1);
 hint=control(w,L"BUTTON",L"Toon tip",WS_TABSTOP,495,475,130,38,2);
 runButton=control(w,L"BUTTON",L"Uitvoeren",WS_TABSTOP,640,475,140,38,5);
 playButton=control(w,L"BUTTON",L"Playground",WS_TABSTOP,795,475,140,38,8);
 feedback=control(w,L"STATIC",L"",0,290,525,670,50);
 progressBar=control(w,PROGRESS_CLASSW,L"",0,24,555,930,10);SendMessageW(progressBar,PBM_SETRANGE32,0,330);
 status=control(w,L"STATIC",L"",0,24,570,930,35);
 wchar_t local[32768]{};DWORD len=GetEnvironmentVariableW(L"LOCALAPPDATA",local,32768);std::filesystem::path dir=(len&&len<32768)?std::filesystem::path(local)/L"PowerFxAcademy":std::filesystem::current_path();std::error_code ec;std::filesystem::create_directories(dir,ec);savePath=(dir/L"progress.ini").wstring();unlocked=std::min<size_t>(GetPrivateProfileIntW(L"Progress",L"Lesson",0,savePath.c_str()),Lessons().size()-1);indexLesson=unlocked;finished=GetPrivateProfileIntW(L"Progress",L"Finished",0,savePath.c_str())!=0;
 for(size_t i=0;i<mistakes.size();++i)mistakes[i]=GetPrivateProfileIntW(L"Review",std::to_wstring(i).c_str(),0,savePath.c_str());streak=GetPrivateProfileIntW(L"Stats",L"Streak",0,savePath.c_str());bestStreak=GetPrivateProfileIntW(L"Stats",L"BestStreak",0,savePath.c_str());attempts=GetPrivateProfileIntW(L"Stats",L"Attempts",0,savePath.c_str());correctAttempts=GetPrivateProfileIntW(L"Stats",L"Correct",0,savePath.c_str());drafts.resize(Lessons().size());for(size_t i=0;i<drafts.size();++i){auto path=std::filesystem::path(savePath).parent_path()/(L"lesson-"+std::to_wstring(i)+L".fx");std::error_code e;auto bytes=std::filesystem::file_size(path,e);if(!e&&bytes<=16000&&bytes%sizeof(wchar_t)==0){std::ifstream in(path,std::ios::binary);drafts[i].resize(bytes/sizeof(wchar_t));if(!in.read(reinterpret_cast<char*>(drafts[i].data()),bytes))drafts[i].clear();}}if(GetPrivateProfileIntW(L"Settings",L"LightTheme",0,savePath.c_str()))SendMessageW(w,WM_COMMAND,15,0);if(GetPrivateProfileIntW(L"Settings",L"LargeText",0,savePath.c_str()))SendMessageW(w,WM_COMMAND,14,0);render();showDashboard();return 0;}
 case WM_MEASUREITEM:{auto d=(MEASUREITEMSTRUCT*)lp;if(d->CtlID==3){d->itemHeight=34;return TRUE;}break;}
 case WM_DRAWITEM:{auto d=(DRAWITEMSTRUCT*)lp;if(d->CtlType==ODT_BUTTON){auto dc=d->hDC;RECT r=d->rcItem;FillRect(dc,&r,bg);bool disabled=(d->itemState&ODS_DISABLED)!=0,pressed=(d->itemState&ODS_SELECTED)!=0;bool primary=d->CtlID==1||d->CtlID==9;COLORREF fill=disabled?panel():primary?(pressed?RGB(63,91,147):RGB(82,111,170)):(pressed?(lightTheme?RGB(210,220,235):RGB(58,69,87)):(lightTheme?RGB(224,231,241):RGB(47,56,72)));auto b=CreateSolidBrush(fill);auto p=CreatePen(PS_SOLID,1,fill);auto ob=SelectObject(dc,b);auto op=SelectObject(dc,p);RoundRect(dc,r.left,r.top,r.right,r.bottom,12,12);SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(b);DeleteObject(p);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,disabled?(lightTheme?RGB(140,148,160):RGB(125,135,150)):primary?RGB(255,255,255):ink());auto label=readText(d->hwndItem);DrawTextW(dc,label.c_str(),-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);if(d->itemState&ODS_FOCUS){InflateRect(&r,-4,-4);DrawFocusRect(dc,&r);}return TRUE;}if(d->CtlID!=3||d->itemID==(UINT)-1||d->itemID>=visibleLessons.size())break;auto i=visibleLessons[d->itemID];bool done=finished||i<unlocked;bool selected=(d->itemState&ODS_SELECTED)!=0;COLORREF color=done?RGB(35,132,83):selected?RGB(65,91,137):panel();auto brush=CreateSolidBrush(color);FillRect(d->hDC,&d->rcItem,brush);DeleteObject(brush);SetBkMode(d->hDC,TRANSPARENT);SetTextColor(d->hDC,done||selected?RGB(255,255,255):i>unlocked?(lightTheme?RGB(100,110,125):RGB(155,165,185)):ink());auto label=Lessons()[i].title+(done?L"  Done":i>unlocked?L"  [Slot]":L"");RECT r=d->rcItem;r.left+=8;r.right-=6;DrawTextW(d->hDC,label.c_str(),-1,&r,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS|DT_NOPREFIX);if(selected)DrawFocusRect(d->hDC,&d->rcItem);return TRUE;}
 case WM_CTLCOLORSTATIC:
 case WM_CTLCOLOREDIT:
 case WM_CTLCOLORLISTBOX:{
 HDC dc=(HDC)wp;SetTextColor(dc,ink());
 bool input=(HWND)lp==editor||(HWND)lp==body||(HWND)lp==sidebar||(HWND)lp==searchBox||(HWND)lp==suggestions;
 SetBkColor(dc,input?panel():canvas());
 return (LRESULT)(input?field:bg);}
 case WM_GETMINMAXINFO:{auto p=(MINMAXINFO*)lp;p->ptMinTrackSize={1050,760};return 0;}
 case WM_SIZE:{if(suggestions)ShowWindow(suggestions,SW_HIDE);if(!editor||wp==SIZE_MINIMIZED)return 0;int width=LOWORD(lp),height=HIWORD(lp),right=width-314;MoveWindow(sidebar,24,223,240,height-283,TRUE);MoveWindow(heading,290,18,right,40,TRUE);int theoryHeight=dashboard?height-235:std::clamp(height/3,190,300);int toolbarY=75+theoryHeight+14;int editorY=toolbarY+65;MoveWindow(body,290,75,right,theoryHeight,TRUE);MoveWindow(lineInfo,290,toolbarY+36,right,22,TRUE);MoveWindow(editor,290,editorY,right,std::max(80,height-160-editorY),TRUE);MoveWindow(check,290,height-145,190,38,TRUE);MoveWindow(hint,495,height-145,130,38,TRUE);MoveWindow(runButton,640,height-145,140,38,TRUE);MoveWindow(playButton,795,height-145,140,38,TRUE);MoveWindow(feedback,290,height-100,right,55,TRUE);MoveWindow(progressBar,24,height-52,width-48,8,TRUE);MoveWindow(status,24,height-40,width-48,30,TRUE);MoveWindow(functionsBox,290,toolbarY,right,300,TRUE);return 0;}
 case WM_ERASEBKGND:{RECT r;GetClientRect(w,&r);FillRect((HDC)wp,&r,bg);return 1;}
 case GradeDone:{std::unique_ptr<GradeResult> r(reinterpret_cast<GradeResult*>(lp));grading=false;EnableWindow(check,!playground&&!dashboard);if(playground||dashboard||indexLesson!=r->lesson)return 0;++attempts;if(r->correct){++streak;bestStreak=std::max(bestStreak,streak);++correctAttempts;if(mistakes[indexLesson])--mistakes[indexLesson];}else {streak=0;++mistakes[indexLesson];}WritePrivateProfileStringW(L"Review",std::to_wstring(indexLesson).c_str(),std::to_wstring(mistakes[indexLesson]).c_str(),savePath.c_str());save();if(isExam()){exam.submit(r->correct);if(!exam.complete()){examView();SetWindowTextW(feedback,L"Antwoord geregistreerd.");return 0;}auto score=std::to_wstring(exam.correct)+L"/5";if(!exam.passed()){MessageBoxW(w,(L"Score: "+score+L". Oefen opnieuw en probeer nogmaals.").c_str(),L"Examen niet behaald",MB_OK);exam.reset();shuffleExam();examView();return 0;}MessageBoxW(w,(L"Score: "+score).c_str(),L"Examen behaald",MB_OK);}else if(!r->correct){SetWindowTextW(feedback,r->message.c_str());return 0;}if(indexLesson==unlocked&&!finished){if(indexLesson+1==Lessons().size()){finished=true;auto path=std::filesystem::path(savePath).parent_path()/L"certificaat.txt";std::ofstream cert(path);cert<<"POWER FX ACADEMY\nOpleidingscertificaat\n300 lessen en 30 examens voltooid.\nLokaal bewijs van voortgang; geen officieel Microsoft-certificaat.\n";}else ++unlocked;save();}if(indexLesson+1<Lessons().size())++indexLesson;render();SetWindowTextW(feedback,L"Correct! Voortgang opgeslagen.");return 0;}
 case EngineDone:{std::unique_ptr<EngineResult> result(reinterpret_cast<EngineResult*>(lp));EnableWindow(runButton,TRUE);auto msg=(result->ok?L"Resultaat: ":L"Engine: ")+result->text;SetWindowTextW(feedback,msg.c_str());return 0;}
 case WM_COMMAND:
 if(LOWORD(wp)==15){lightTheme=!lightTheme;auto newBg=CreateSolidBrush(canvas()),newField=CreateSolidBrush(panel());if(!newBg||!newField){if(newBg)DeleteObject(newBg);if(newField)DeleteObject(newField);lightTheme=!lightTheme;return 0;}DeleteObject(bg);DeleteObject(field);bg=newBg;field=newField;SendMessageW(editor,EM_SETBKGNDCOLOR,0,panel());highlight();RedrawWindow(w,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);WritePrivateProfileStringW(L"Settings",L"LightTheme",lightTheme?L"1":L"0",savePath.c_str());return 0;}
 if(LOWORD(wp)==14){largeText=!largeText;auto old=codeFont;codeFont=CreateFontW(largeText?-25:-19,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Consolas");if(!codeFont){codeFont=old;largeText=!largeText;return 0;}SendMessageW(editor,WM_SETFONT,(WPARAM)codeFont,TRUE);DeleteObject(old);WritePrivateProfileStringW(L"Settings",L"LargeText",largeText?L"1":L"0",savePath.c_str());return 0;}
 if(LOWORD(wp)==16){if(!grading&&!isExam())Studio::open(w,std::filesystem::path(savePath).parent_path()/L"studio.bin");return 0;}
 if(LOWORD(wp)==12){if(!grading&&!isExam())openMini(w);return 0;}
 if(grading&&(LOWORD(wp)==3||LOWORD(wp)==8||LOWORD(wp)==9||LOWORD(wp)==12||LOWORD(wp)==13))return 0;
 if(LOWORD(wp)==13){if(grading)return 0;saveDraft();size_t best=0;unsigned score=0;for(size_t i=0;i<=unlocked;++i)if(i%11!=10&&mistakes[i]>score){best=i;score=mistakes[i];}if(!score){MessageBoxW(w,L"Nog geen lessen om gericht te herhalen.",L"Herhaling",MB_OK);return 0;}indexLesson=best;render();return 0;}
 if(LOWORD(wp)==9){if(dashboard){indexLesson=unlocked;render();}else showDashboard();return 0;}
 if(LOWORD(wp)==10&&HIWORD(wp)==CBN_SELCHANGE){auto i=SendMessageW(functionsBox,CB_GETCURSEL,0,0);if(i>0&&i<=static_cast<LRESULT>(std::size(functions))&&(playground||!isExam())){std::wstring sig=functions[i-1];auto name=sig.substr(0,sig.find(L'('))+L"(";SendMessageW(editor,EM_REPLACESEL,TRUE,(LPARAM)name.c_str());SetFocus(editor);SetWindowTextW(feedback,sig.c_str());}SendMessageW(functionsBox,CB_SETCURSEL,0,0);return 0;}
 if((LOWORD(wp)==6&&HIWORD(wp)==CBN_SELCHANGE)||(LOWORD(wp)==7&&HIWORD(wp)==EN_CHANGE)){if(sidebar)fillSidebar();return 0;}
 if(LOWORD(wp)==8){ShowWindow(suggestions,SW_HIDE);if(playground){render();return 0;}saveDraft();dashboard=false;relayout();ShowWindow(editor,SW_SHOW);ShowWindow(lineInfo,SW_SHOW);ShowWindow(functionsBox,SW_SHOW);EnableWindow(functionsBox,TRUE);EnableWindow(runButton,TRUE);SetWindowTextW(homeButton,L"Dashboard");playground=true;SetWindowTextW(heading,L"Power Fx Playground");SetWindowTextW(body,L"Experimenteer vrij met Power Fx. Probeer Set(varScore, 10); Set(varScore, varScore + 5); varScore. RESET_SESSION wist de sessie. UpdateContext gebruikt voorlopig dezelfde lokale enginesessie. Deze modus geeft geen XP.");SetWindowTextW(editor,L"");EnableWindow(check,FALSE);EnableWindow(hint,FALSE);SetWindowTextW(playButton,L"Terug naar les");return 0;}
 if(LOWORD(wp)==5){if(!playground&&(isExam()||dashboard))return 0;int n=GetWindowTextLengthW(editor);std::wstring code(n+1,L'\0');GetWindowTextW(editor,code.data(),n+1);code.resize(n);EnableWindow(runButton,FALSE);SetWindowTextW(feedback,L"Formule wordt uitgevoerd...");std::thread([w,code]{auto result=std::make_unique<EngineResult>(EvaluateFormula(code));if(PostMessageW(w,EngineDone,0,reinterpret_cast<LPARAM>(result.get())))result.release();}).detach();return 0;}
 if(LOWORD(wp)==4&&HIWORD(wp)==EN_CHANGE){if(!coloring){highlight();suggest();updateLineInfo();}return 0;}
 if(LOWORD(wp)==11&&HIWORD(wp)==LBN_DBLCLK){acceptSuggestion();return 0;}
 if(LOWORD(wp)==3&&HIWORD(wp)==LBN_SELCHANGE){auto sel=SendMessageW(sidebar,LB_GETCURSEL,0,0);if(sel>=0&&(size_t)sel<visibleLessons.size()&&(finished||visibleLessons[sel]<=unlocked)){saveDraft();indexLesson=visibleLessons[sel];render();}else fillSidebar();return 0;}
 if(LOWORD(wp)==2){if(isExam()||dashboard||playground)return 0;MessageBoxW(w,Lessons()[indexLesson].tip.c_str(),L"Tip",MB_OK);return 0;}
 if(LOWORD(wp)==1){ShowWindow(suggestions,SW_HIDE);
 if(playground||dashboard||grading)return 0;saveDraft();auto code=readText(editor);auto expected=isExam()?currentExamQuestion().answer:Lessons()[indexLesson].answer;auto lesson=indexLesson;grading=true;EnableWindow(check,FALSE);SetWindowTextW(feedback,L"Antwoord wordt gecontroleerd...");
 std::thread([w,code,expected,lesson]{auto r=std::make_unique<GradeResult>();r->lesson=lesson;r->correct=CheckFormula(code,expected);if(!r->correct){
 // Result equivalence is limited to introductory pure expressions. Later tasks require context or specific operations.
 if(CanCompareResults(lesson,expected)&&RequiredFunctionMatches(code,expected)){auto actual=EvaluateFormula(L"TYPE\t"+code),target=EvaluateFormula(L"TYPE\t"+expected);r->correct=actual.ok&&target.ok&&actual.text==target.text;r->message=!actual.ok?actual.text:!target.ok?L"Deze opdracht kan nog niet automatisch worden uitgevoerd. Gebruik de gevraagde formule.":L"Het resultaat of gegevenstype wijkt af van het verwachte antwoord.";}
 else r->message=L"Controleer de gevraagde functie en syntax. Bij contextafhankelijke opdrachten wordt het voorbeeldantwoord gebruikt.";
 }if(PostMessageW(w,GradeDone,0,reinterpret_cast<LPARAM>(r.get())))r.release();}).detach();return 0;}

 break;
 case WM_CLOSE:if(grading||!IsWindowEnabled(runButton)&&!dashboard&&!isExam()){MessageBoxW(w,L"Wacht tot de formulecontrole klaar is.",L"Power Fx Academy",MB_OK);return 0;}saveDraft();DestroyWindow(w);return 0;
 case WM_DESTROY:DeleteObject(bg);DeleteObject(field);DeleteObject(uiFont);DeleteObject(titleFont);DeleteObject(codeFont);PostQuitMessage(0);return 0;
 }return DefWindowProcW(w,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){
 // Let Windows scale legacy GDI controls without changing logical layout coordinates.
 using SetDpiContext=BOOL(WINAPI*)(HANDLE);
 if(auto setDpi=reinterpret_cast<SetDpiContext>(GetProcAddress(GetModuleHandleW(L"user32.dll"),"SetProcessDpiAwarenessContext")))setDpi(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-5)));
 INITCOMMONCONTROLSEX ic{sizeof(ic),ICC_PROGRESS_CLASS};InitCommonControlsEx(&ic);
 if(!LoadLibraryW(L"Msftedit.dll"))return 2;
 WNDCLASSW wc{};wc.lpfnWndProc=proc;wc.hInstance=h;wc.lpszClassName=L"PowerFxAcademy";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&wc);
 HWND w=CreateWindowW(wc.lpszClassName,L"Power Fx Academy",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1050,760,nullptr,nullptr,h,nullptr);
 if(!w)return 1;ShowWindow(w,show);MSG msg{};BOOL messageResult;while((messageResult=GetMessageW(&msg,nullptr,0,0))>0){if(!IsDialogMessageW(w,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}}return messageResult==-1?1:static_cast<int>(msg.wParam);
}
