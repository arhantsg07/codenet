#include <iostream>
#include <vector>
#include <random>
#include <chrono>
using namespace std;

int main() {
    int frames, windowSize;
    cout << "Enter number of frames to send: ";
    cin >> frames;
    cout << "Enter window size: ";
    cin >> windowSize;

    // Random number generator for packet loss (10% loss probability)
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> lossDist(0, 9);  // 0 means lost (10% chance)

    vector<bool> ackReceived(frames, false); int base = 0; int nextFrame = 0;      // Next frame to send

    cout << "\n--- Selective Repeat ARQ Simulation ---\n\n";
    while (base < frames) {
        for (nextFrame = base; nextFrame < base + windowSize && nextFrame < frames; nextFrame++) {
            cout << "Sending frame " << nextFrame << endl;
            if (lossDist(rng) == 0) {
                cout << "   Frame " << nextFrame << " LOST\n";
            } else {
                cout << "   Frame " << nextFrame << " sent successfully\n";
            }
        }

        cout << "\nReceiving ACKs...\n";
        for (int i = base; i < nextFrame && i < frames; i++) {
            if (!ackReceived[i]) {  // Only simulate ACK for un-ACKed frames
                if (lossDist(rng) != 0) {  // 90% chance ACK arrives
                    ackReceived[i] = true;
                    cout << "   ACK received for frame " << i << endl;
                } else {
                    cout << "   ACK for frame " << i << " LOST (or NACK)\n";
                }
            }
        }

        while (base < frames && ackReceived[base]) {
            cout << "Frame " << base << " fully acknowledged. Sliding window...\n";
            base++;
        }

        if (base < frames) {
            cout << "\nTimeout! Resending only unacknowledged frames in window...\n";
            for (int i = base; i < base + windowSize && i < frames; i++) {
                if (!ackReceived[i]) {
                    cout << "   Re-sending frame " << i << endl;
                    if (lossDist(rng) != 0) {
                        ackReceived[i] = true;
                        cout << "   Re-sent frame " << i << " ACKed\n";
                    }
                }
            }
        }
        cout << "----------------------------------------\n";
    }

    cout << "\nAll frames successfully transmitted using Selective Repeat ARQ!\n";
    return 0;
}