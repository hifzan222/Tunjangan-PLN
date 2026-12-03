#include <iostream>
using namespace std;

struct jam {
    int hour;
    int minute;
    int second;
};

void inputJam(jam j) {

    do {
        cout << "Masukkan Nilai Hour (0-23) = ";
        cin >> j.hour;
    } while (j.hour < 0 || j.hour > 23);

    do {
        cout << "Masukkan Nilai Minute (0-59) = ";
        cin >> j.minute;
    } while (j.minute < 0 || j.minute > 59);

    do {
        cout << "Masukkan Nilai Second (0-59) = ";
        cin >> j.second;
    } while (j.second < 0 || j.second > 59);
    
    cout << "jam: ";
    int arr[3] = {j.hour, j.minute, j.second};
    for(int i = 0; i < 3; i++){
        cout << arr[i] ;
        if(i < 2){
            cout << ":";
        }
    }
}

int main() {
    jam j;
    
    inputJam(j);

    return 0;
}
