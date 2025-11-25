#include <iostream>
#include <netdb.h>
#include <arpa/inet.h>
#include <cstring>
using namespace std;
int main(){
    string host;
    cout << "Hostname: ";
    cin >> host;
    addrinfo hints{}; hints.ai_family=AF_UNSPEC; hints.ai_socktype=SOCK_STREAM;
    addrinfo* res;
    int err = getaddrinfo(host.c_str(), nullptr, &hints, &res);
    if(err){
        cout << "Lookup failed" << endl;
        return 0;
    }
    for(addrinfo* p=res; p; p=p->ai_next){
        void* addr;
        char buf[INET6_ADDRSTRLEN];
        if(p->ai_family==AF_INET){
            addr = &((sockaddr_in*)p->ai_addr)->sin_addr;
        } else if(p->ai_family==AF_INET6){
            addr = &((sockaddr_in6*)p->ai_addr)->sin6_addr;
        } else continue;
        inet_ntop(p->ai_family, addr, buf, sizeof(buf));
        cout << buf << endl;
    }
    freeaddrinfo(res);
    return 0;
}
