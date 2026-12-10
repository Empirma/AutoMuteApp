#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
static wchar_t g_log_path[MAX_PATH];
void log_init(void){
    DWORD n=GetModuleFileNameW(NULL,g_log_path,MAX_PATH);
    wchar_t* s=wcsrchr(g_log_path,L'\\');
    if(n&&s){ *(s+1)=0; wcscat(g_log_path,L"AutoMuteApp.log"); }
    else wcscpy(g_log_path,L"AutoMuteApp.log");
    FILE* f=_wfopen(g_log_path,L"w"); if(f) fclose(f);
}
void logw(const wchar_t* fmt,...){
    wchar_t wb[2048]; va_list a; va_start(a,fmt); _vsnwprintf(wb,2047,fmt,a); va_end(a); wb[2047]=0;
    char nb[4096]; int n=WideCharToMultiByte(CP_UTF8,0,wb,-1,nb,sizeof(nb),NULL,NULL);
    FILE* f=_wfopen(g_log_path,L"ab"); if(!f) return;
    if(n>1) fwrite(nb,1,n-1,f); fputs("\r\n",f); fclose(f);
}
