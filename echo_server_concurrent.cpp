#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <thread>
using namespace std;
void handle(int c){
    char buf[512];
    int r=recv(c,buf,sizeof(buf)-1,0);
    if(r>0){ buf[r]=0; send(c,buf,r,0); }
    close(c);
}
int main(){
    int port; cout << "Port: "; cin >> port;
    int s=socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in addr{}; addr.sin_family=AF_INET; addr.sin_port=htons(port); addr.sin_addr.s_addr=INADDR_ANY;
    if(::bind(s,(sockaddr*)&addr,sizeof(addr))<0){ cout << "Bind fail" << endl; return 0; }
    listen(s,10);
    while(true){
        int c=accept(s,nullptr,nullptr);
        if(c<0) continue;
        thread(handle,c).detach();
    }
    close(s);
    return 0;
}
