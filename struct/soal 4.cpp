#include <iostream>
using namespace std;

struct jam {
    int hour;
    int minute;
    int second;
};

void cetak2Digit(int d) {
    if (d < 10) {
        cout << "0" << d;
    } else {
        cout << d;
    }
}

void printJam(jam j) {
    cetak2Digit(j.hour);
    cout << ":";
    cetak2Digit(j.minute);
    cout << ":";
    cetak2Digit(j.second);
}

jam nextSecond(jam j) {
    j.second++;
    if (j.second >= 60) {
        j.second = 0;
        j.minute++;
        if (j.minute >= 60) {
            j.minute = 0;
            j.hour++;
            if (j.hour >= 24) {
                j.hour = 0;
            }
        }
    }
    return j;
}

jam NdetikSetelah(jam j, int n) {
    for (int i = 0; i < n; i++) {
        j = nextSecond(j); 
    }
    return j;
}

int main() {
    jam j1, j2;
    j1.hour = 23;
    j1.minute = 59;
    j1.second = 57;
    
    cout << "Jam 1 = ";
    printJam(j1);
    
    j2 = NdetikSetelah(j1, 5); 
    
    cout << endl << "Jam 2 = ";
    printJam(j2); 
    
    return 0;
}
