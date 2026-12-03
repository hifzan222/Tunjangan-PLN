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

int konversiKeDetik(jam j) {
    return (j.hour * 3600) + (j.minute * 60) + j.second;
}

jam konversiDetikKeJam(int n) {
    jam hasil;
    hasil.hour = (n / 3600) % 24;
    int sisa = n % 3600;
    hasil.minute = sisa / 60;
    hasil.second = sisa % 60;
    return hasil;
}

jam selisih(jam j1, jam j2) {
    int detik1 = konversiKeDetik(j1);
    int detik2 = konversiKeDetik(j2);
    
    int beda;
    if (detik1 > detik2) {
        beda = detik1 - detik2;
    } else {
        beda = detik2 - detik1;
    }
    
    if (beda > 43200) {
        beda = 86400 - beda;
    }
    
    return konversiDetikKeJam(beda);
}

int main() {
    jam j1, j2, j3;
    
    j1.hour = 1;
    j1.minute = 2;
    j1.second = 3;
    cout << "J1 = "; 
    printJam(j1);
    
    j2.hour = 23;
    j2.minute = 3;
    j2.second = 4;
    cout << endl;
    cout << "J2 = "; 
    printJam(j2);
    
    j3 = selisih(j1, j2);
    cout << endl;
    cout << "J3 = "; 
    printJam(j3);
    
    return 0;
}
