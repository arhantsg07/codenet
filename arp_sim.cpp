#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;
int main(){
    unordered_map<string,string> table;
    int n;
    cout << "Entries: ";
    cin >> n;
    for(int i=0;i<n;i++){
        string ip,mac;
        cin >> ip >> mac;
        table[ip]=mac;
    }
    string query;
    cout << "Query IP: ";
    cin >> query;
    if(table.count(query)) cout << "MAC " << table[query] << endl; else cout << "Not found" << endl;
    return 0;
}
