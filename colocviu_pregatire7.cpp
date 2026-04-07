#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <map>
#include <set>
#include <iomanip>
using namespace std;

struct Angajat{

    string nume;
    string functie;
    string data_nastere;
    int salariu;

};

bool comp( struct Angajat emp1, struct Angajat emp2 ){
    if( emp1.salariu == emp2.salariu ){
        return emp1.nume < emp2.nume;
    }
    return emp1.salariu > emp2.salariu;
}

void afiseaza_nume_angajati_sortate( vector <Angajat> angajati ){

    sort( angajati.begin(), angajati.end(), comp);

    for( int i = 0; i < angajati.size(); i++ ){
        cout << angajati[i].nume << " ";
    }
    cout << endl;
}

void afiseaza_nr_functii_diferite( vector <Angajat> angajati ){

    map <string, int> functii_distincte;

    for( int i = 0; i < angajati.size(); i++ ){
        functii_distincte[angajati[i].functie]++;
    }

    cout << functii_distincte.size() << endl;
}

void afiseaza_persoanele_cu_functia( vector <Angajat> angajati, 
    string functie_cautata ){

    set <string> nume_cautate_ordonate;
    
    for( int i = 0; i < angajati.size(); i++ ){
        if( angajati[i].functie == functie_cautata ){
            nume_cautate_ordonate.insert(angajati[i].nume);
        }
    }

    for( auto it : nume_cautate_ordonate ){
        cout << it << " ";
    }
    cout << endl;
}

void afiseaza_medie_de_varsta( vector <Angajat> angajati ){
    
    map <string, float> functie_medie_varsta;
    map <string, float> aux;
    vector <string> varste;

    for( int i = 0; i < angajati.size(); i++ ){
        string varsta = "";
        for( int j = 0; j < 4; j++ ){
            varsta += angajati[i].data_nastere[j]; 
        }
        functie_medie_varsta[angajati[i].functie] += (2023 - stof(varsta));
        aux[angajati[i].functie]++;
    }

    for( auto it : functie_medie_varsta ){
        string functia = it.first;
        double suma = it.second;
        int count = aux[functia];

        double medie = suma * 1.00 / count;

        cout << fixed << setprecision(2) << functia << " " << medie << endl;
    }
}

int main(){

    char cerinta;
    vector <Angajat> angajati;
    string functie_cautata;
    cin >> cerinta;
    if( cerinta == 'C' ){
        cin >> functie_cautata;
    }
    getchar();

    string buffer;
    string buffer2;
    
    while( getline(cin, buffer) ){
        Angajat angajat;

        stringstream ss(buffer);
        ss >> angajat.nume >> angajat.functie 
            >> angajat.data_nastere >> angajat.salariu;
            
        angajati.push_back(angajat);
    }

    if( cerinta == 'A' ){
        afiseaza_nume_angajati_sortate( angajati );
    }
    else if( cerinta == 'B' ){
        afiseaza_nr_functii_diferite( angajati );
    }
    else if( cerinta == 'C' ){
        afiseaza_persoanele_cu_functia( angajati, functie_cautata );
    }
    else if( cerinta == 'D' ){
        afiseaza_medie_de_varsta( angajati );
    }
    else{
        cout << "Cerinta Invalida" << endl;
    }  

    // for( int i = 0; i < angajati.size(); i++ ){
    //     cout << angajati[i].nume << " " <<
    //     angajati[i].functie << " " << 
    //     angajati[i].data_nastere << " " <<
    //     angajati[i].salariu <<  endl;
    // }

    return 0;
}