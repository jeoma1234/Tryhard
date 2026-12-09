#include "Fx.h"
#include <cwctype>
static bool word(wchar_t c){return iswalnum(c)||c==L'_';}
static std::wstring normalize(const std::wstring& s){
 std::wstring out; wchar_t quote=0; bool space=false;
 for(size_t i=0;i<s.size();++i){
  wchar_t c=s[i];
  if(quote){out+=c;if(c==quote){if(i+1<s.size()&&s[i+1]==quote)out+=s[++i];else quote=0;}continue;}
  if(iswspace(c)){space=true;continue;}
  if(space&&!out.empty()&&((word(out.back())&&word(c))||(out.back()==L'.'&&iswdigit(c))||(iswdigit(out.back())&&c==L'.')||(out.back()==L'<'&&(c==L'='||c==L'>'))||(out.back()==L'>'&&c==L'=')||(out.back()==L'&'&&c==L'&')||(out.back()==L'|'&&c==L'|')||(out.back()==L'/'&&(c==L'/'||c==L'*'))))out+=L' ';
  space=false;
  if(c==L'"'||c==L'\''){quote=c;out+=c;}else out+=towlower(c);
 }
 if(!quote&&!out.empty()&&out.back()==L';')out.pop_back();
 return out;
}
bool CheckFormula(const std::wstring& input,const std::wstring& expected){
 return normalize(input)==normalize(expected);
}
