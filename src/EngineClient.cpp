#define NOMINMAX
#include <windows.h>
#include <wincrypt.h>
#include <filesystem>
#include <algorithm>
#include <string>
#include <mutex>
#include <thread>
#include "EngineClient.h"
static std::string utf8(const std::wstring& s){int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),nullptr,0,nullptr,nullptr);std::string r(n,0);if(n)WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),r.data(),n,nullptr,nullptr);return r;}
static std::wstring wide(const std::string& s){int n=MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),nullptr,0);std::wstring r(n,0);if(n)MultiByteToWideChar(CP_UTF8,0,s.data(),(int)s.size(),r.data(),n);return r;}
struct HostSession { HostSession()=default; HostSession(const HostSession&)=delete; HostSession& operator=(const HostSession&)=delete; HANDLE input=nullptr,output=nullptr,process=nullptr; void reset(){if(input)CloseHandle(input);if(process){if(WaitForSingleObject(process,200)!=WAIT_OBJECT_0)TerminateProcess(process,1);CloseHandle(process);}if(output)CloseHandle(output);input=output=process=nullptr;} ~HostSession(){reset();}};
static std::mutex hostMutex;
static HostSession session;
EngineResult EvaluateFormula(const std::wstring& formula){
 std::lock_guard<std::mutex> lock(hostMutex);
 if(formula.empty())return {false,L"Voer eerst een formule in."};
 if(formula.size()>8000)return {false,L"Formule te lang."};
 wchar_t exe[32768]{};GetModuleFileNameW(nullptr,exe,32768);
 auto host=std::filesystem::path(exe).parent_path()/L"engine"/L"PowerFxHost.exe";
 std::error_code ec;
 if(!std::filesystem::exists(host,ec))return {false,L"Power Fx-engine ontbreekt."};
 if(session.process&&WaitForSingleObject(session.process,0)==WAIT_OBJECT_0){session.reset();return {false,L"Engine gestopt. Sessie verloren; voer de formule opnieuw uit."};}
 if(!session.process){session.reset();
 SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};HANDLE inR=nullptr,inW=nullptr,outR=nullptr,outW=nullptr;
 auto close=[&]{for(auto h:{inR,inW,outR,outW})if(h)CloseHandle(h);};
 if(!CreatePipe(&inR,&inW,&sa,0)||!CreatePipe(&outR,&outW,&sa,0)){close();return {false,L"Kan engine niet openen."};}
 SetHandleInformation(inW,HANDLE_FLAG_INHERIT,0);SetHandleInformation(outR,HANDLE_FLAG_INHERIT,0);
 STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES;si.hStdInput=inR;si.hStdOutput=outW;HANDLE err=CreateFileW(L"NUL",GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);if(err==INVALID_HANDLE_VALUE){close();return {false,L"Kan engine-foutuitvoer niet openen."};}si.hStdError=err;PROCESS_INFORMATION pi{};
 std::wstring cmd=L"\""+host.wstring()+L"\"";
 if(!CreateProcessW(host.c_str(),cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi)){CloseHandle(err);close();return {false,L"Engine starten mislukt."};}CloseHandle(err);
 CloseHandle(inR);inR=nullptr;CloseHandle(outW);outW=nullptr;CloseHandle(pi.hThread);session.input=inW;session.output=outR;session.process=pi.hProcess;
 }
 auto raw=utf8(formula);DWORD size=0;CryptBinaryToStringA((BYTE*)raw.data(),(DWORD)raw.size(),CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,nullptr,&size);std::string encoded(size,0);CryptBinaryToStringA((BYTE*)raw.data(),(DWORD)raw.size(),CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,encoded.data(),&size);encoded.resize(size);while(!encoded.empty()&&encoded.back()==0)encoded.pop_back();encoded+="\n";
 DWORD written=0;BOOL writeOk=FALSE;
 std::thread writer([&]{writeOk=WriteFile(session.input,encoded.data(),(DWORD)encoded.size(),&written,nullptr);});
 auto wait=WaitForSingleObject(writer.native_handle(),15000);
 if(wait!=WAIT_OBJECT_0){
   TerminateProcess(session.process,1);
   CancelSynchronousIo(writer.native_handle());
   writer.join();session.reset();
   return {false,L"Engine schrijf-time-out. Sessie verloren."};
 }
 writer.join();
 if(!writeOk||written!=encoded.size()){session.reset();return {false,L"Engine verbinding verbroken. Sessie verloren."};}
 std::string output;ULONGLONG start=GetTickCount64();bool timeout=false;
 while(true){DWORD available=0;if(!PeekNamedPipe(session.output,nullptr,0,nullptr,&available,nullptr))break;if(available){char buf[4096];DWORD got=0;if(!ReadFile(session.output,buf,(std::min)(available,(DWORD)sizeof(buf)),&got,nullptr))break;output.append(buf,got);if(output.find('\n')!=std::string::npos)break;if(output.size()>1048576){timeout=true;break;}}else if(WaitForSingleObject(session.process,0)==WAIT_OBJECT_0)break;else Sleep(10);if(GetTickCount64()-start>15000){timeout=true;break;}}
 if(timeout||output.find('\n')==std::string::npos)session.reset();
 if(timeout)return {false,L"Engine time-out. Sessie verloren."};if(output.find('\n')==std::string::npos)return {false,L"Engine verbinding verbroken. Sessie verloren."};auto end=output.find_first_of("\r\n");output=output.substr(0,end);bool ok=output.rfind("OK ",0)==0;if(!ok&&output.rfind("ERR ",0)!=0){session.reset();return {false,L"Ongeldig engine-antwoord. Sessie verloren."};}
 auto payload=output.substr(ok?3:4);if(payload.empty())return {ok,L""};DWORD bytes=0;if(!CryptStringToBinaryA(payload.c_str(),0,CRYPT_STRING_BASE64,nullptr,&bytes,nullptr,nullptr))return {false,L"Ongeldig resultaat."};std::string decoded(bytes,0);if(!CryptStringToBinaryA(payload.c_str(),0,CRYPT_STRING_BASE64,(BYTE*)decoded.data(),&bytes,nullptr,nullptr))return {false,L"Ongeldig resultaat."};decoded.resize(bytes);return {ok,wide(decoded)};
}
