#include <iostream>
#include <string>
using namespace std;


typedef struct collage{
	string name;
	int nim;
	float ipk;
}mhs;


void sapa(mhs m){
	cout << "Hey " << m.name << endl;
}
int main(){
	collage jhon;
	mhs kill;
	kill.name = "Kill";
	jhon.name = "Jhon";
	cout << "Nama: " << jhon.name << endl;
	sapa(kill);
}


