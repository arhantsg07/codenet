#include <iostream>
#include <string>
using namespace std;
string bitStuff(const string &data){
    string res;
    int count=0;
    for(char c: data){
        res.push_back(c);
        if(c=='1') count++; else count=0;
        if(count==5){ res.push_back('0'); count=0; }
    }
    return res;
}
string bitUnstuff(const string &data){
    string res; int count=0;
    for(size_t i=0;i<data.size();i++){
        char c=data[i]; res.push_back(c); if(c=='1') count++; else count=0; if(count==5 && i+1<data.size() && data[i+1]=='0'){ i++; count=0; }
    }
    return res;
}
string charStuff(const string &data){
    string res; string flag="F"; string esc="E";
    res += flag;
    for(char c: data){
        if(c=='F' || c=='E') res += 'E';
        res += c;
    }
    res += flag;
    return res;
}
string charUnstuff(const string &data){
    string inner=data.substr(1,data.size()-2);
    string res; bool esc=false;
    for(char c: inner){
        if(esc){ res.push_back(c); esc=false; }
        else if(c=='E'){ esc=true; }
        else res.push_back(c);
    }
    return res;
}
int main(){
    string bits; cout << "Bits: "; cin >> bits;
    string stuffed=bitStuff(bits);
    cout << "BitStuffed " << stuffed << endl;
    cout << "BitUnstuffed " << bitUnstuff(stuffed) << endl;
    string chars; cout << "Chars: "; cin >> chars;
    string cs=charStuff(chars);
    cout << "CharStuffed " << cs << endl;
    cout << "CharUnstuffed " << charUnstuff(cs) << endl;
    return 0;
}
