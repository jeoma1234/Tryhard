#define NOMINMAX
#include <windows.h>
#include <wincrypt.h>
#include <filesystem>
#include <algorithm>
#include <string>
#include "EngineClient.h"
static std::string utf8(const std::wstring& s){int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),nullptr,0,nullptr,nullptr);std::string r(n,0);if(n)WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),r.data(),n,nullptr,nullptr);return r;}
static std::wstring wide(const std::string& s){int n=MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),nullptr,0);std::wstring r(n,0);if(n)MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),r.data(),n);return r;}
EngineResult EvaluateFormula(const std::wstring& formula){
 if(formula.empty())return {false,L"Voer eerst een formule in."};
 if(formula.size()>8000)return {false,L"Formule te lang."};
 wchar_t exe[32768]{};GetModuleFileNameW(nullptr,exe,32768);
 auto host=std::filesystem::path(exe).parent_path()/L"engine"/L"PowerFxHost.exe";
 std::error_code ec;
 if(!std::filesystem::exists(host,ec))return {false,L"Power Fx-engine ontbreekt."};
 SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};HANDLE inR=nullptr,inW=nullptr,outR=nullptr,outW=nullptr;
 auto close=[&]{for(auto h:{inR,inW,outR,outW})if(h)CloseHandle(h);};
 if(!CreatePipe(&inR,&inW,&sa,0)||!CreatePipe(&outR,&outW,&sa,0)){close();return {false,L"Kan engine niet openen."};}
 SetHandleInformation(inW,HANDLE_FLAG_INHERIT,0);SetHandleInformation(outR,HANDLE_FLAG_INHERIT,0);
 STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES;si.hStdInput=inR;si.hStdOutput=outW;si.hStdError=outW;PROCESS_INFORMATION pi{};
 std::wstring cmd=L"\""+host.wstring()+L"\"";
 if(!CreateProcessW(host.c_str(),cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi)){close();return {false,L"Engine starten mislukt."};}
 CloseHandle(inR);inR=nullptr;CloseHandle(outW);outW=nullptr;
 auto raw=utf8(formula);DWORD size=0;CryptBinaryToStringA((BYTE*)raw.data(),(DWORD)raw.size(),CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,nullptr,&size);std::string encoded(size,0);CryptBinaryToStringA((BYTE*)raw.data(),(DWORD)raw.size(),CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,encoded.data(),&size);encoded.resize(size);encoded+="\n";
 DWORD written=0;WriteFile(inW,encoded.data(),(DWORD)encoded.size(),&written,nullptr);CloseHandle(inW);inW=nullptr;
 std::string output;ULONGLONG start=GetTickCount64();bool timeout=false;
 while(true){DWORD available=0;if(!PeekNamedPipe(outR,nullptr,0,nullptr,&available,nullptr))break;if(available){char buf[4096];DWORD got=0;if(!ReadFile(outR,buf,(std::min)(available,(DWORD)sizeof(buf)),&got,nullptr))break;output.append(buf,got);if(output.size()>1048576){timeout=true;break;}}else if(WaitForSingleObject(pi.hProcess,0)==WAIT_OBJECT_0)break;else Sleep(10);if(GetTickCount64()-start>15000){timeout=true;break;}}
 if(timeout)TerminateProcess(pi.hProcess,1);CloseHandle(pi.hThread);CloseHandle(pi.hProcess);close();
 if(timeout)return {false,L"Engine time-out."};auto end=output.find_first_of("\r\n");output=output.substr(0,end);bool ok=output.rfind("OK ",0)==0;if(!ok&&output.rfind("ERR ",0)!=0)return {false,L"Ongeldig engine-antwoord."};
 auto payload=output.substr(ok?3:4);if(payload.empty())return {ok,L""};DWORD bytes=0;if(!CryptStringToBinaryA(payload.c_str(),0,CRYPT_STRING_BASE64,nullptr,&bytes,nullptr,nullptr))return {false,L"Ongeldig resultaat."};std::string decoded(bytes,0);CryptStringToBinaryA(payload.c_str(),0,CRYPT_STRING_BASE64,(BYTE*)decoded.data(),&bytes,nullptr,nullptr);decoded.resize(bytes);return {ok,wide(decoded)};
}
