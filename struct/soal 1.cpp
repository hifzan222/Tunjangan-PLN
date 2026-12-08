#include <iostream>
using namespace std;

void bubleShort(int p[], int n){
     for(int i = 1; i < n; i++){
        for(int j = 0; j < n-i; j++){
            if(p[j] < p[j+1]){
                int temp = p[j];
                p[j] = p[j+1];
                p[j+1] = temp;
            }
        }
    }
}

int main() {
    int array[] = {2,5,1,9,10};
    int n = sizeof(array)/sizeof(array[0]);
    bubleShort(array,n);
    for(int i = 0; i<n;i++){
        cout<<array[i]<<" ";
    }

    return 0;
}
