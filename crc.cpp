#include <iostream>
#include <string>
using namespace std;

// XOR two equal-length binary strings
string xorStr(const string &a, const string &b) {
    string r;
    for (size_t i = 0; i < a.size(); i++)
        r.push_back(a[i] == b[i] ? '0' : '1');
    return r;
}

// Compute CRC remainder
string crc(const string &data, const string &gen) {
    int g = gen.size();

    // Append g-1 zeros to data
    string msg = data + string(g - 1, '0');

    // Take first g bits as initial remainder
    string rem = msg.substr(0, g);

    int cur = g;
    // Perform division
    while (cur < (int)msg.size()) {

        if (rem[0] == '1')
            rem = xorStr(rem, gen);
        else
            rem = xorStr(rem, string(g, '0'));

        // Slide window: remove MSB and add next bit
        rem.erase(rem.begin());
        rem.push_back(msg[cur]);
        cur++;
    }

    // Final XOR (last step)
    if (rem[0] == '1')
        rem = xorStr(rem, gen);
    else
        rem = xorStr(rem, string(g, '0'));

    rem.erase(rem.begin());  // drop the MSB of remainder

    return rem;
}

int main() {
    string data, gen;

    cout << "Data: ";
    cin >> data;

    cout << "Generator: ";
    cin >> gen;

    // Sender side
    string remainder = crc(data, gen);
    string codeword = data + remainder;

    cout << "Remainder: " << remainder << endl;
    cout << "Codeword: " << codeword << endl;

    // Receiver side
    cout << "Received codeword: ";
    string recv;
    cin >> recv;

    // Extract data part
    string recvData = recv.substr(0, recv.size() - (gen.size() - 1));

    // Recompute CRC
    string checkRem = crc(recvData, gen);

    if (checkRem == recv.substr(recv.size() - (gen.size() - 1)))
        cout << "Status: No Error (Data OK)" << endl;
    else
        cout << "Status: Error Detected" << endl;

    return 0;
}
