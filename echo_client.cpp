#include <iostream>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <cstring>
using namespace std;
int main(){
    string host; int port;
    cout << "Host: "; cin >> host;
    cout << "Port: "; cin >> port;
    addrinfo hints{}; hints.ai_family=AF_UNSPEC; hints.ai_socktype=SOCK_STREAM;
    addrinfo* res;
    if(getaddrinfo(host.c_str(), to_string(port).c_str(), &hints, &res)!=0){ cout << "Resolve fail" << endl; return 0; }
    int sock=-1;
    for(addrinfo* p=res;p;p=p->ai_next){
        sock=socket(p->ai_family,p->ai_socktype,p->ai_protocol);
        if(sock<0) continue;
        if(connect(sock,p->ai_addr,p->ai_addrlen)==0) break;
        close(sock); sock=-1;
    }
    if(sock<0){ cout << "Connect fail" << endl; freeaddrinfo(res); return 0; }
    string line;
    cout << "Message: ";
    cin.ignore();
    getline(cin,line);
    send(sock,line.c_str(),line.size(),0);
    char buf[512]; int r=recv(sock,buf,sizeof(buf)-1,0);
    if(r>0){ buf[r]=0; cout << "Echo: " << buf << endl; }
    close(sock); freeaddrinfo(res);
    return 0;
}
