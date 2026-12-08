#pragma once
#include <string>
#include <cwctype>
inline std::wstring FxLeadingFunction(const std::wstring& s){
 size_t i=0;while(i<s.size()&&iswspace(s[i]))++i;size_t start=i;
 while(i<s.size()&&(iswalnum(s[i])||s[i]==L'_'))++i;
 auto name=s.substr(start,i-start);while(i<s.size()&&iswspace(s[i]))++i;
 if(i==s.size()||s[i]!=L'(')return {};
 for(auto& ch:name)ch=towlower(ch);return name;
}
inline bool CanCompareResults(size_t lesson,const std::wstring& expected){
 if((lesson<7&&lesson!=2&&lesson!=3&&lesson!=5&&lesson!=6)||(lesson>=11&&lesson<44&&lesson%11!=10))return true;
 if(lesson==8||lesson==50||lesson==51)return true;
 return lesson>=66&&lesson<110&&lesson%11!=10&&expected.find(L"Today(")==std::wstring::npos&&expected.find(L"Now(")==std::wstring::npos;
}
inline bool RequiredFunctionMatches(const std::wstring& code,const std::wstring& expected){
 auto name=FxLeadingFunction(expected);return name.empty()||name==FxLeadingFunction(code);
}
