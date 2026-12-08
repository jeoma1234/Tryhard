#include <windows.h>
#include <algorithm>
#include <string>
#include "Lessons.h"
#include "Fx.h"
static HWND heading,body,editor,status,check,hint;
static size_t indexLesson=0;
static void render(){
 auto& l=Lessons()[indexLesson];
 SetWindowTextW(heading,l.title.c_str());
 auto t=l.theory+L"\r\n\r\nOpdracht: "+l.task;
 SetWindowTextW(body,t.c_str());SetWindowTextW(editor,L"");
 auto rank=indexLesson==0?L"Unranked":L"Bronze";
 auto s=std::wstring(rank)+L" | XP: "+std::to_wstring(indexLesson*100)+L" | "+std::to_wstring(indexLesson)+L"/11";
 SetWindowTextW(status,s.c_str());EnableWindow(hint,!l.tip.empty());
}
static HWND control(HWND parent,const wchar_t* cls,const wchar_t* title,DWORD style,int x,int y,int w,int h,int id=0){
 auto c=CreateWindowW(cls,title,WS_CHILD|WS_VISIBLE|style,x,y,w,h,parent,(HMENU)(INT_PTR)id,GetModuleHandleW(nullptr),nullptr);
 SendMessageW(c,WM_SETFONT,(WPARAM)GetStockObject(DEFAULT_GUI_FONT),TRUE);return c;
}
static LRESULT CALLBACK proc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_CREATE:
 heading=control(w,L"STATIC",L"",0,24,20,700,30);
 body=control(w,L"EDIT",L"",ES_MULTILINE|ES_READONLY|WS_VSCROLL,24,60,700,150);
 editor=control(w,L"EDIT",L"",ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL|WS_BORDER|WS_TABSTOP,24,225,700,190);
 check=control(w,L"BUTTON",L"Controleer",WS_TABSTOP,24,430,150,35,1);
 hint=control(w,L"BUTTON",L"Tip",WS_TABSTOP,190,430,100,35,2);
 status=control(w,L"STATIC",L"",0,24,480,700,35);
 indexLesson=std::min<size_t>(GetPrivateProfileIntW(L"Progress",L"Lesson",0,L".\\PowerFxAcademy.ini"),Lessons().size()-1);
 render();return 0;
 case WM_COMMAND:
 if(LOWORD(wp)==2){MessageBoxW(w,Lessons()[indexLesson].tip.c_str(),L"Tip",MB_OK);return 0;}
 if(LOWORD(wp)==1){
 int n=GetWindowTextLengthW(editor);std::wstring code(n+1,L'\0');GetWindowTextW(editor,code.data(),n+1);code.resize(n);
 if(!CheckFormula(code,Lessons()[indexLesson].answer)){MessageBoxW(w,L"Nog niet correct. Controleer de gevraagde formule.",L"Feedback",MB_OK);return 0;}
 if(indexLesson+1==Lessons().size()){SetWindowTextW(status,L"Examen behaald | 1100 XP");MessageBoxW(w,L"Module voltooid!",L"Academy",MB_OK);return 0;}
 ++indexLesson;WritePrivateProfileStringW(L"Progress",L"Lesson",std::to_wstring(indexLesson).c_str(),L".\\PowerFxAcademy.ini");render();return 0;}
 break;
 case WM_DESTROY:PostQuitMessage(0);return 0;
 }return DefWindowProcW(w,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){
 WNDCLASSW wc{};wc.lpfnWndProc=proc;wc.hInstance=h;wc.lpszClassName=L"PowerFxAcademy";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&wc);
 HWND w=CreateWindowW(wc.lpszClassName,L"Power Fx Academy",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,770,580,nullptr,nullptr,h,nullptr);
 if(!w)return 1;ShowWindow(w,show);MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){if(!IsDialogMessageW(w,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}}return 0;
}
