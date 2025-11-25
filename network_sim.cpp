#include <iostream>
#include <random>
#include <chrono>
using namespace std;
int main(){
    int packets; cout << "Packets: "; cin >> packets;
    double wiredLatency=2.0, wirelessLatency=8.0;
    double wiredLoss=0.01, wirelessLoss=0.05;
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    uniform_real_distribution<double> prob(0.0,1.0);
    double wiredDelivered=0, wirelessDelivered=0;
    double wiredRTT=0, wirelessRTT=0;
    for(int i=0;i<packets;i++){
        if(prob(rng)>wiredLoss){ wiredDelivered++; wiredRTT += wiredLatency + prob(rng); }
        if(prob(rng)>wirelessLoss){ wirelessDelivered++; wirelessRTT += wirelessLatency + 2*prob(rng); }
    }
    cout << "Wired delivery " << wiredDelivered << "/" << packets << " avgRTT " << (wiredDelivered? wiredRTT/wiredDelivered:0) << " ms" << endl;
    cout << "Wireless delivery " << wirelessDelivered << "/" << packets << " avgRTT " << (wirelessDelivered? wirelessRTT/wirelessDelivered:0) << " ms" << endl;
    return 0;
}
