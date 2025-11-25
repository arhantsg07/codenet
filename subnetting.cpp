#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

int main() {
    string ip;
    int cidr;
    cout << "IP ";
    cin >> ip;
    cout << "CIDR ";
    cin >> cidr;

    int o[4];
    char d;
    stringstream ss(ip);
    ss >> o[0] >> d >> o[1] >> d >> o[2] >> d >> o[3];

    unsigned base = (o[0] << 24) | (o[1] << 16) | (o[2] << 8) | o[3];
    unsigned mask = cidr == 0 ? 0 : 0xFFFFFFFF << (32 - cidr);
    unsigned net = base & mask;
    unsigned bc = base | (~mask);

    cout << "Mask "
         << ((mask >> 24) & 255) << "." << ((mask >> 16) & 255) << "." << ((mask >> 8) & 255) << "." << (mask & 255)
         << "\n";

    cout << "Network "
         << ((net >> 24) & 255) << "." << ((net >> 16) & 255) << "." << ((net >> 8) & 255) << "." << (net & 255)
         << "\n";

    cout << "Broadcast "
         << ((bc >> 24) & 255) << "." << ((bc >> 16) & 255) << "." << ((bc >> 8) & 255) << "." << (bc & 255)
         << "\n";

    long long hosts = (cidr >= 31) ? 0 : ((1LL << (32 - cidr)) - 2);
    cout << "Hosts " << hosts << "\n";

    if (hosts > 0) {
        unsigned fu = net + 1;
        unsigned lu = bc - 1;
        cout << "First "
             << ((fu >> 24) & 255) << "." << ((fu >> 16) & 255) << "." << ((fu >> 8) & 255) << "." << (fu & 255)
             << "\n";
        cout << "Last "
             << ((lu >> 24) & 255) << "." << ((lu >> 16) & 255) << "." << ((lu >> 8) & 255) << "." << (lu & 255)
             << "\n";
    }

    int want;
    cout << "SubnetsNeeded ";
    cin >> want;
    int addBits = 0;
    while ((1 << addBits) < want) addBits++;
    int newCidr = cidr + addBits;
    if (newCidr > 32) {
        cout << "CannotSplit\n";
        return 0;
    }
    unsigned blockSize = 1u << (32 - newCidr);
    cout << "NewCIDR " << newCidr << "\n";

    for (int s = 0; s < want; s++) {
        unsigned snet = (net + s * blockSize);
        unsigned sbc = snet + blockSize - 1;
        cout << "Subnet" << s << " "
             << ((snet >> 24) & 255) << "." << ((snet >> 16) & 255) << "." << ((snet >> 8) & 255) << "." << (snet & 255)
             << " "
             << ((sbc >> 24) & 255) << "." << ((sbc >> 16) & 255) << "." << ((sbc >> 8) & 255) << "." << (sbc & 255)
             << "\n";
    }
    return 0;
}
