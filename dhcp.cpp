#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
#include <string>
#include <ctime>
using namespace std;

string ip(int x) {
    return string("192.168.1.") + to_string(x);
}

struct Lease {
    string mac;
    int octet;
    time_t expiry;
};

int main() {
    int start = 2;
    int end = 254;
    int leaseSecs = 60;
    int n;
    cout << "Clients ";
    cin >> n;

    vector<string> macs;
    for (int i = 0; i < n; i++) {
        macs.push_back("00:AA:BB:CC:" + string(i < 16 ? "0" : "") + string(1, 'A' + (i % 16)));
    }

    unordered_map<string, Lease> table;
    set<int> used;

    for (string m : macs) {
        cout << "DISCOVER " << m << "\n";
        time_t now = time(0);
        for (auto it = table.begin(); it != table.end();) {
            if (it->second.expiry <= now) {
                used.erase(it->second.octet);
                it = table.erase(it);
            } else {
                ++it;
            }
        }
        int offer = 0;
        for (int cand = start; cand <= end; cand++) {
            if (!used.count(cand)) {
                offer = cand;
                break;
            }
        }
        if (!offer) {
            cout << "NO_AVAIL\n";
            continue;
        }
        cout << "OFFER " << ip(offer) << "\n";
        cout << "REQUEST " << ip(offer) << "\n";
        Lease L{m, offer, now + leaseSecs};
        table[m] = L;
        used.insert(offer);
        cout << "ACK " << ip(offer) << " " << leaseSecs << "s\n";
    }

    cout << "Leases\n";
    time_t now = time(0);
    for (auto &p : table) {
        cout << p.second.mac << " " << ip(p.second.octet) << " " << (p.second.expiry - now) << "s\n";
    }
    return 0;
}
