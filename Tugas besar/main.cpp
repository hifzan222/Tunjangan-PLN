#include <iostream>
#include <string>
using namespace std;

struct pegawai
{
    string name;
    int grade;
    int point[6];
    int total_point;
    int masa_kerja;
    int p1, p2, p3;
    int tunjangan;
    string kategori_tunjangan;// memiliki 3 kategori kinerja: dasar, baik, dan istimewa
};

// #1 menentukan gaji pokok berdasarkan grade
int get_IT(pegawai p)
{
    switch (p.grade)
    {
    case 10:
        return 6500000;
    case 11:
        return 8000000;
    case 12:
        return 10000000;
    case 13:
        return 12000000;
    case 14:
        return 14000000;
    default:
        return 0;
    }
}

// #2 perhitungan tunjangan masa kerja
int tunjanganMasaKerja(pegawai p)
{
    int IT = get_IT(p); 
    if (p.masa_kerja > 20)
    {
        p.masa_kerja = 20;
    }

    return p.masa_kerja * IT / 100; // masa kerja * 1% * it
}

// #3 fungsi untuk menghitung Poin kinerja
int poin_kinerja(pegawai *p)
{
    (*p).total_point = 0;
    for (int i = 0; i < 6; i++)
    {
        (*p).total_point += (*p).point[i];
    }
    return (*p).total_point;
}

// #4 fungsi menghitung komponen tunjangan
void komponen_tunjangan(pegawai* p){
    (*p).p1 = (get_IT(*p) * 30) /100;

    // menghitung p2
    int count = 0;
    if((*p).total_point > 1600){
        if((*p).total_point > 2400){
            count = 2400;
        }
        else{
            count = (*p).total_point;
        }
        (*p).p2 = ((count - 1600)/800) * (get_IT(*p) * 70) /100;
        count = 0;// reset count

    }else {(*p).p2 = 0;}

    //menghitung p3
    if((*p).total_point > 2800){
        (*p).p3 = 0;
    }else if((*p).total_point > 2400){
        count = (*p).total_point;
        (*p).p3 = ((count - 2400)/800) * (get_IT(*p) * 70) /100;
    }else {(*p).p3 = 0;}
}

//#5 fungsi kategori kinerja
string kategori_kinerja(pegawai p){
    if(p.total_point < 1600){
        return "Dasar";
    }else if(p.total_point < 2400){
        return "Baik";
    }else{
        return "Istimewa";
    }
}

// ==================== MAIN PROGRAM ==================== //
int main(){
    int n;
    cout << "Masukkan jumlah pegawai: ";
    cin >> n;
    pegawai p[n];
    for(int i = 0; i < n; i++){
        cout << "Masukkan nama pegawai ke-" << i+1 << ": ";
        cin >> p[i].name;
        cout << "Masukkan grade pegawai ke-" << i+1 << ": ";
        cin >> p[i].grade;
        cout << "Masukkan masa kerja pegawai ke-" << i+1 << ": ";
        cin >> p[i].masa_kerja;
    }
}
