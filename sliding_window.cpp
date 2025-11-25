#include <iostream>
#include <vector>
#include <random>
#include <chrono>
using namespace std;
int main(){
    int frames,win; cout << "Frames: "; cin >> frames; cout << "Window: "; cin >> win;
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> loss(0,9);
    int base=0; int next=0; vector<bool> ack(frames,false);
    while(base<frames){
        while(next<frames && next < base+win){
            cout << "Send " << next << endl;
            if(loss(rng)==0){ cout << "Lost " << next << endl; } else { ack[next]=true; cout << "Ack " << next << endl; }
            next++;
        }
        while(base<frames && ack[base]) base++;
        if(base<frames && !ack[base]){ cout << "Timeout resend from " << base << endl; next=base; }
    }
    cout << "All frames sent" << endl;
    return 0;
}
