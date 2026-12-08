#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <vector>
#include <string>
#include "Lessons.h"
#include "Fx.h"
static HWND heading,body,editor,status,check,hint,sidebar,feedback;
static HFONT titleFont,codeFont,uiFont;
static HBRUSH bg,field;
static bool finished=false;
static size_t indexLesson=0;
static void render(){
 auto& l=Lessons()[indexLesson];
 SetWindowTextW(heading,l.title.c_str());
 SendMessageW(sidebar,LB_SETCURSEL,indexLesson,0);
 SetWindowTextW(feedback,L"Schrijf je formule en klik op Controleer.");
 auto t=l.theory+L"\r\n\r\nOpdracht: "+l.task;
 SetWindowTextW(body,t.c_str());SetWindowTextW(editor,L"");
 auto rank=finished?L"Bronze":L"Unranked";
 auto s=std::wstring(rank)+L" | XP: "+std::to_wstring(indexLesson*100)+L" | "+std::to_wstring(indexLesson)+L"/11";
 SetWindowTextW(status,s.c_str());EnableWindow(hint,!l.tip.empty());
}
static HWND control(HWND parent,const wchar_t* cls,const wchar_t* title,DWORD style,int x,int y,int w,int h,int id=0){
 auto c=CreateWindowW(cls,title,WS_CHILD|WS_VISIBLE|style,x,y,w,h,parent,(HMENU)(INT_PTR)id,GetModuleHandleW(nullptr),nullptr);
 SendMessageW(c,WM_SETFONT,(WPARAM)uiFont,TRUE);return c;
}
static LRESULT CALLBACK proc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_CREATE:
 bg=CreateSolidBrush(RGB(22,25,38));field=CreateSolidBrush(RGB(35,40,58));
 uiFont=CreateFontW(-17,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 titleFont=CreateFontW(-27,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 codeFont=CreateFontW(-19,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Consolas");
 control(w,L"STATIC",L"POWER FX ACADEMY",0,24,18,240,30);
 control(w,L"STATIC",L"Module 01  |  Basis",0,24,65,240,28);
 sidebar=control(w,L"LISTBOX",L"",LBS_NOINTEGRALHEIGHT|WS_VSCROLL,24,100,240,450);
 for(auto& lesson:Lessons())SendMessageW(sidebar,LB_ADDSTRING,0,(LPARAM)lesson.title.c_str());
 EnableWindow(sidebar,FALSE);
 heading=control(w,L"STATIC",L"",0,290,18,670,40);
 SendMessageW(heading,WM_SETFONT,(WPARAM)titleFont,TRUE);
 body=control(w,L"EDIT",L"",ES_MULTILINE|ES_READONLY|WS_VSCROLL,290,75,670,150);
 control(w,L"STATIC",L"Jouw formule  |  US QWERTY",0,290,240,670,26);
 editor=control(w,L"EDIT",L"",ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL|WS_BORDER|WS_TABSTOP,290,270,670,190);
 SendMessageW(editor,WM_SETFONT,(WPARAM)codeFont,TRUE);
 check=control(w,L"BUTTON",L"Controleer formule",WS_TABSTOP,290,475,190,38,1);
 hint=control(w,L"BUTTON",L"Toon tip",WS_TABSTOP,495,475,130,38,2);
 feedback=control(w,L"STATIC",L"",0,290,525,670,50);
 status=control(w,L"STATIC",L"",0,24,570,930,35);
 indexLesson=std::min<size_t>(GetPrivateProfileIntW(L"Progress",L"Lesson",0,L".\\PowerFxAcademy.ini"),Lessons().size()-1);
 finished=GetPrivateProfileIntW(L"Progress",L"Finished",0,L".\\PowerFxAcademy.ini")!=0;
 render();return 0;
 case WM_CTLCOLORSTATIC:
 case WM_CTLCOLOREDIT:
 case WM_CTLCOLORLISTBOX:{
 HDC dc=(HDC)wp;SetTextColor(dc,RGB(232,235,245));
 bool input=(HWND)lp==editor||(HWND)lp==body||(HWND)lp==sidebar;
 SetBkColor(dc,input?RGB(35,40,58):RGB(22,25,38));
 return (LRESULT)(input?field:bg);}
 case WM_ERASEBKGND:{RECT r;GetClientRect(w,&r);FillRect((HDC)wp,&r,bg);return 1;}
 case WM_COMMAND:
 if(LOWORD(wp)==2){MessageBoxW(w,Lessons()[indexLesson].tip.c_str(),L"Tip",MB_OK);return 0;}
 if(LOWORD(wp)==1){
 int n=GetWindowTextLengthW(editor);std::wstring code(n+1,L'\0');GetWindowTextW(editor,code.data(),n+1);code.resize(n);
 if(!CheckFormula(code,Lessons()[indexLesson].answer)){SetWindowTextW(feedback,L"Nog niet correct. Controleer de syntax of gebruik een tip.");return 0;}
 if(indexLesson+1==Lessons().size()){finished=true;WritePrivateProfileStringW(L"Progress",L"Finished",L"1",L".\\PowerFxAcademy.ini");SetWindowTextW(status,L"Bronze | Examen behaald | 1100 XP");MessageBoxW(w,L"Module voltooid!",L"Academy",MB_OK);return 0;}
 ++indexLesson;WritePrivateProfileStringW(L"Progress",L"Lesson",std::to_wstring(indexLesson).c_str(),L".\\PowerFxAcademy.ini");render();return 0;}
 break;
 case WM_DESTROY:DeleteObject(bg);DeleteObject(field);DeleteObject(uiFont);DeleteObject(titleFont);DeleteObject(codeFont);PostQuitMessage(0);return 0;
 }return DefWindowProcW(w,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){
 WNDCLASSW wc{};wc.lpfnWndProc=proc;wc.hInstance=h;wc.lpszClassName=L"PowerFxAcademy";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&wc);
 HWND w=CreateWindowW(wc.lpszClassName,L"Power Fx Academy",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,1010,660,nullptr,nullptr,h,nullptr);
 if(!w)return 1;ShowWindow(w,show);MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){if(!IsDialogMessageW(w,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}}return 0;
}
