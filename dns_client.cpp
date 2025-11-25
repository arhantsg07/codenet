#include <iostream>
#include <vector>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;
int main(){
    string name;
    cout << "Domain: ";
    cin >> name;
    unsigned char buf[512];
    memset(buf,0,sizeof(buf));
    unsigned short id = 0x1234;
    buf[0]=id>>8; buf[1]=id&0xFF; buf[2]=0x01; buf[5]=0x01; // one question
    int pos=12;
    for(char c: name){
        int start=pos++;
        while(c!='.' && &c!=&name.back()){}
    }
    pos=12;
    int i=0;
    while(i<(int)name.size()){
        int j=i;
        while(j<(int)name.size() && name[j] != '.') j++;
        int len=j-i;
        buf[pos++]=len;
        for(int k=i;k<j;k++) buf[pos++]=name[k];
        i=j+1;
    }
    buf[pos++]=0;
    buf[pos++]=0; buf[pos++]=1; // type A
    buf[pos++]=0; buf[pos++]=1; // class IN
    int sock = socket(AF_INET,SOCK_DGRAM,0);
    sockaddr_in addr{}; addr.sin_family=AF_INET; addr.sin_port=htons(53); inet_pton(AF_INET,"8.8.8.8",&addr.sin_addr);
    sendto(sock,buf,pos,0,(sockaddr*)&addr,sizeof(addr));
    sockaddr_in from{}; socklen_t fl=sizeof(from);
    int r=recvfrom(sock,buf,sizeof(buf),0,(sockaddr*)&from,&fl);
    cout << "Received bytes " << r << endl;
    close(sock);
    return 0;
}
