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
};

// menentukan gaji pokok berdasarkan grade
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

// perhitungan tunjangan masa kerja
int tunjanganMasaKerja(pegawai p)
{
    int IT = get_IT(p); // 6k
    if (p.masa_kerja > 20)
    {
        p.masa_kerja = 20;
    }

    return p.masa_kerja * IT / 100; // masa kerja * 1% * it
}

// fungsi untuk menghitung Poin kinerja
int poin_kinerja(pegawai *p)
{
    (*p).total_point = 0;
    for (int i = 0; i < 6; i++)
    {
        (*p).total_point += (*p).point[i];
    }
    return (*p).total_point;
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
