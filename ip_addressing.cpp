#include <iostream>
#include <string>
#include <sstream>
using namespace std;

string toBinary(int n) {
    string s;
    for (int i = 7; i >= 0; i--) s += ((n >> i) & 1) + '0';
    return s;
}

int main() {
    string ip;
    cout << "Enter IP address: ";
    cin >> ip;

    int o[4];
    char dot;
    stringstream ss(ip);
    ss >> o[0] >> dot >> o[1] >> dot >> o[2] >> dot >> o[3];

    string cls;
    if (o[0] <= 127) cls = "A"; else if (o[0] <= 191) cls = "B"; else if (o[0] <= 223) cls = "C"; else if (o[0] <= 239) cls = "D"; else cls = "E";
    cout << "Class: " << cls << endl;

    cout << "Binary: "
         << toBinary(o[0]) << "." << toBinary(o[1]) << "." << toBinary(o[2]) << "." << toBinary(o[3])
         << endl;

    unsigned int ipval = (o[0] << 24) | (o[1] << 16) | (o[2] << 8) | o[3];
    int cidr;
    cout << "Enter CIDR: ";
    cin >> cidr;

    unsigned int mask = cidr == 0 ? 0 : 0xFFFFFFFF << (32 - cidr);
    unsigned int net = ipval & mask;
    unsigned int host = ipval & (~mask);

    cout << "Network: "
         << ((net >> 24) & 255) << "." << ((net >> 16) & 255) << "." << ((net >> 8) & 255) << "." << (net & 255)
         << endl;

    cout << "Host part: " << host << endl;
    return 0;
}
