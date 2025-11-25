#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main(){
    int n; cout << "Hosts: "; cin >> n;
    vector<string> ips;
    for(int i=0;i<n;i++) ips.push_back("192.168.0."+to_string(i+1));
    string a,b; cout << "Ping from: "; cin >> a; cout << "Ping to: "; cin >> b;
    bool ok=false;
    for(auto &x:ips) if(x==a) for(auto &y:ips) if(y==b) ok=true;
    if(ok) cout << "Reachable" << endl; else cout << "Not reachable" << endl;
    return 0;
}
