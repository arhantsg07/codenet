#include <iostream>
#include <chrono>
#include <thread>
#include <random>
using namespace std;
int main(){
    string target;
    int count;
    cout << "Target IP: ";
    cin >> target;
    cout << "Count: ";
    cin >> count;
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> dist(10,120);
    int received=0;
    for(int i=1;i<=count;i++){
        int rtt = dist(rng);
        cout << "icmp_seq=" << i << " ttl=64 time=" << rtt << " ms" << endl;
        this_thread::sleep_for(chrono::milliseconds(200));
        received++;
    }
    cout << "--- " << target << " ping statistics ---" << endl;
    cout << count << " packets transmitted, " << received << " received" << endl;
    return 0;
}
