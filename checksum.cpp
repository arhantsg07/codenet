#include <iostream>
#include <string>
using namespace std;
unsigned short checksum(const string &data){
    unsigned long sum=0;
    for(size_t i=0;i<data.size();i+=2){
        unsigned short word= (unsigned char)data[i]<<8;
        if(i+1<data.size()) word |= (unsigned char)data[i+1];
        sum += word;
        while(sum>>16) sum = (sum & 0xFFFF) + (sum>>16);
    }
    return (unsigned short)~sum;
}
int main(){
    string s; cout << "Data: "; cin >> s;
    unsigned short c = checksum(s);
    cout << "Checksum " << hex << c << dec << endl;
    return 0;
}
