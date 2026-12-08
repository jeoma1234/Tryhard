#include "Fx.h"
#include <cwctype>
static std::wstring normalize(const std::wstring& s){
 std::wstring out; bool quoted=false;
 for(wchar_t c:s){if(c==L'"') quoted=!quoted;
 if(quoted || !iswspace(c)) out+=quoted?c:towlower(c);}
 if(!out.empty() && out.back()==L';')out.pop_back();
 return out;
}
bool CheckFormula(const std::wstring& input,const std::wstring& expected){
 return normalize(input)==normalize(expected);
}
