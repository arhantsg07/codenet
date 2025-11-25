#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
using namespace std;
int main(){
    string target;
    int maxHops;
    cout << "Target: ";
    cin >> target;
    cout << "Max hops: ";
    cin >> maxHops;
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> dist(5,90);
    for(int ttl=1; ttl<=maxHops; ttl++){
        int rtt1=dist(rng), rtt2=dist(rng), rtt3=dist(rng);
        cout << ttl << " 10.0." << ttl << ".1  " << rtt1 << " ms  10.0." << ttl << ".2  " << rtt2 << " ms  10.0." << ttl << ".3  " << rtt3 << " ms" << endl;
        this_thread::sleep_for(chrono::milliseconds(150));
        if(ttl==maxHops) cout << "Reached " << target << endl;
    }
    return 0;
}
