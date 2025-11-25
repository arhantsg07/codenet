#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <ctime>
using namespace std;
int main(){
    int port;
    cout << "Port: ";
    cin >> port;
    int s = socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in addr{}; addr.sin_family=AF_INET; addr.sin_port=htons(port); addr.sin_addr.s_addr=INADDR_ANY;
    if(::bind(s,(sockaddr*)&addr,sizeof(addr))<0){ cout << "Bind fail" << endl; return 0; }
    listen(s,5);
    while(true){
        int c = accept(s,nullptr,nullptr);
        if(c<0) continue;
        time_t now = time(nullptr);
        string msg = ctime(&now);
        send(c,msg.c_str(),msg.size(),0);
        close(c);
    }
    close(s);
    return 0;
}
