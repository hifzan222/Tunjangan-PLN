// ========= Project kelompok 3 =========
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct pegawai
{
    string name;
    int grade;
    int point[6];
    int total_point;
    int masa_kerja;
    double p1, p2, p3;
    double total_tunjangan;
};

string formatRupiah(double nominal)
{
    string angka = to_string(static_cast<long long>(nominal));
    for (int posisi = static_cast<int>(angka.length()) - 3; posisi > 0; posisi -= 3)
    {
        angka.insert(posisi, ".");
    }
    return "Rp " + angka;
}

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
    // menghitung p1
    (*p).p1 = static_cast<int>((get_IT(*p) * 30) /100);

    // menghitung p2
    int count = 0;
    if((*p).total_point > 1600){
        if((*p).total_point > 2400){
            count = 2400;
        }
        else{
            count = (*p).total_point;
        }
        double temp = (count - 1600)/800.0;
        (*p).p2 = (temp * get_IT(*p) * 70.0 /100.0);
        count = 0;// reset count

    }else {(*p).p2 = 0;}

    //menghitung p3
    if((*p).total_point > 2800){
        (*p).p3 = 0;
    }else if((*p).total_point > 2400){
        count = (*p).total_point;
        double temp = (count - 2400) / 800.0;
        (*p).p3 = (temp * (get_IT(*p) * 70.0) / 100.0);
    }else {(*p).p3 = 0;}

    (*p).total_tunjangan = ((*p).p1 + (*p).p2 + (*p).p3 + tunjanganMasaKerja(*p));
}

//#5 fungsi kategori kinerja
string kategori_kinerja(pegawai p){
    if(p.total_point <= 1600){
        return "(Dasar)";
    }else if(p.total_point < 2401){
        return "(Baik)";
    }else{
        return "(Istimewa)";
    }
}

// # fungsi untuk menampilkan profil pegawai
void profile(pegawai p){
    cout << "Nama\t\t: " << p.name << endl;
    cout << "Grade\t\t: " << p.grade << endl;
    cout << "Masa kerja\t: " << p.masa_kerja << " tahun" << endl;
    cout << "PK\t\t: " << poin_kinerja(&p) << " " << kategori_kinerja(p) << endl;
    cout << "P1\t\t: " << formatRupiah(p.p1) << endl;
    cout << "P2\t\t: " << formatRupiah(p.p2) << endl;
    cout << "P3\t\t: " << formatRupiah(p.p3) << endl;
    cout << "Tunjangan MK\t: " << formatRupiah(tunjanganMasaKerja(p)) << endl;
    cout << "Total\t\t: " << formatRupiah(p.total_tunjangan) << endl;
}

// fungsi menampilkan table
void table(pegawai* p, int n) {
    cout << "REKAP TUNJANGAN (dalam Rp)" << endl << endl;

    cout << left
         << setw(12) << "Nama"
         << setw(8)  << "Grade"
         << setw(8)  << "PK"
         << setw(12) << "Kategori"
         << setw(18) << "P1"
         << setw(18) << "P2"
         << setw(18) << "P3"
         << setw(18) << "Masa Kerja"
         << setw(18) << "Total" << endl;

    for (int i = 0; i < n; i++) {
        cout << left << setw(12) << p[i].name
             << setw(8) << p[i].grade
             << setw(8) << p[i].total_point
             << setw(12) << kategori_kinerja(p[i])
             << setw(18) << formatRupiah(p[i].p1)
             << setw(18) << formatRupiah(p[i].p2)
             << setw(18) << formatRupiah(p[i].p3)
             << setw(18) << formatRupiah(tunjanganMasaKerja(p[i]))
             << setw(18) << formatRupiah(p[i].total_tunjangan) << endl;
    }
}

// shorting function untuk mengurutkan pegawai berdasarkan total tunjangan
void bubleShort(pegawai*p, int n){
    // dari yang terbesar ke terkecil
     for(int i = 1; i < n; i++){
        for(int j = 0; j < n-i; j++){
            if(p[j].total_tunjangan < p[j+1].total_tunjangan){
                pegawai temp = p[j];
                p[j] = p[j+1];
                p[j+1] = temp;
            }
        }
    }
}

// fungsi untuk mengurutkan Masa kerja
void bubleShort_mk(pegawai* p, int n){
    for(int i = 1; i < n; i++){
        for(int j = 0; j < n-1;j++){
            if(p[j].masa_kerja < p[j+1].masa_kerja){
                pegawai temp = p[j];
                p[j] = p[j+1];
                p[j+1] = temp;
            }

        }
    }
}

//fungsi untuk mengeluarkan statistik
void statistik(pegawai* p, int n){
    bubleShort(p,n);
    // menghitung jumlah kategori
    int dasar = 0, baik = 0, istimewa = 0;
    for (int i = 0; i < n; i++) {
        if (p[i].total_point <= 1600) {
            dasar++;
        } else if (p[i].total_point < 2401) {
            baik++;
        } else {
            istimewa++;
        }
    }

    // total anggaran
    double total_anggaran = 0;
    for(int i = 0; i < n; i++){
        total_anggaran += p[i].total_tunjangan;
    }
    
    //rerata masa kerja
    double totalMasaKerja = 0;
    for(int i = 0; i < n; i++){
        totalMasaKerja += p[i].masa_kerja;
    }
    cout << "STATISTIK UNIT" << endl;
    cout << "Total anggaran\t: " << formatRupiah(total_anggaran) << endl;
    cout << "Rerata\t\t: " << formatRupiah(total_anggaran/n) << endl;
    cout << "Tertinggi\t: " << p[0].name << " " << "(" << formatRupiah(p[0].total_tunjangan) << ")" << endl;
    cout << "Terendah\t: " << p[n-1].name << ' ' << "(" << formatRupiah(p[n-1].total_tunjangan) << ")" << endl;
    cout << "Dasar\t\t: " << dasar << " orang" << endl;
    cout << "Baik\t\t: " << baik << " orang" << endl;
    cout << "Istimewa\t: " << istimewa << " orang" << endl;
    cout << "Rerata masa kerja : " << (totalMasaKerja / n) << endl;
}

// untuk mengubah data yang dikoreksi
void ubahMk(pegawai* p, int n){
    string user;
    bool temp = true;
    while (temp == true){
        cout << "Nama pegawai yang dikoreksi: ";
        cin >> user;
        for (int i = 0; i < n; i++){
            if (user == p[i].name){
                temp = false;
                cout << "Masa kerja baru: ";
                cin >> p[i].masa_kerja;
                break;
            }
        }
        if(temp == true){
            cout << "Pegawai tidak ditemukan." << endl;
        }
    }
     for(int i = 0; i < n; i++){
        poin_kinerja(&p[i]);
        komponen_tunjangan(&p[i]);
    }
    table(p,n);
    statistik(p,n);
    bubleShort_mk(p,n);
    cout << "HASIL PENGURUTAN" << endl;
    cout << "No\t" << "Nama\t" << "Masa kerja" << endl;
    for(int i = 0; i < n; i++){
        cout << i + 1 << "\t" << p[i].name << "\t" << p[i].masa_kerja << endl;
    }

}

// ==================== MAIN PROGRAM ==================== //
int main(){
    int n;
    string bulan[6] = {"Januari", "Februari", "Maret", "April", "Mei", "Juni"};
    
    while(true){
        cout << "Masukkan jumlah pegawai: ";
        cin >> n;
        if(n > 0){
            break;
        }else{
            cout << "Jumlah pegawai minimal 1, silakan ulangi." << endl;
        }
    }
    pegawai p[n];
    for(int i = 0; i < n; i++){
        cout << "pegawai ke-" << i+1 << endl;
        cout << "Nama\t\t:";
        cin >> p[i].name;

        while(true){
            cout << "Grade\t\t:";
            cin >> p[i].grade;
            if(p[i].grade >= 10 && p[i].grade <= 14){
                break;
            }else{
                cout << "Grade harus antara 10-14, silakan ulangi." << endl;
            }
        }

        while(true){
            cout << "Masa kerja\t:";
            cin >> p[i].masa_kerja;
            if(p[i].masa_kerja >= 0 && p[i].masa_kerja <= 40){
                break;
            }else{
                cout << "Masa kerja harus 0 sampai 40 tahun, silakan ulangi." << endl;
            }
        }
       
        for(int j = 0; j < 6; j++){
            while(true){
                cout << "Poin " << bulan[j] << "\t:";
                cin >> p[i].point[j];
                if(p[i].point[j] >= 0 && p[i].point[j] <= 600){
                    break;
                }else{
                    cout << "Poin harus antara 0 sampai 600, silakan ulangi." << endl;
                }
            }
        }
    }


    for(int i = 0; i < n; i++){
        poin_kinerja(&p[i]);
        komponen_tunjangan(&p[i]);
    }
    
    table(p, n);
    statistik(p,n);
    bubleShort_mk(p,n);
    cout << "=================================================================" << endl;
    cout << "HASIL PENGURUTAN" << endl;
    cout << "No\t" << "Nama\t" << "Masa kerja" << endl;
    for(int i = 0; i < n; i++){
        cout << i + 1 << "\t" << p[i].name << "\t" << p[i].masa_kerja << endl;
    }
    ubahMk(p,n);
    
    return 0;
}
