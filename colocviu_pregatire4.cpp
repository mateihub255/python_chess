#include <iostream>
#include <vector>
#include <sstream>
#include <set>
#include <cctype>
#include <algorithm>
using namespace std;

struct Jucator{

    string nume;
    string cuvant_tinta;
    string litere_ghicite;

};

void afiseaza_nume_castigatori( vector <Jucator> jucatori, int vieti ){
    
    int count = 0;

}

int main(){

    int vieti;
    char cerinta;
    string line;
    string word;
    vector <Jucator> jucatori;

    cin >> vieti >> cerinta;

    getchar();

    while( getline(cin, line) ){

        stringstream ss(line);

        Jucator jucator;
        string nume_partial;


        while( ss >> word ){
            if( isalpha(word[0]) ){
                nume_partial = word;
                nume_partial.append(" ");
                ss >> word;
                nume_partial.append(word);
                jucator.nume = nume_partial;
                ss >> jucator.cuvant_tinta >> jucator.litere_ghicite;
            }
            else{
                cout << "Intrare Invalida" << endl;
            }
        }
        jucatori.push_back(jucator);
    }

    // for( int i = 0; i < jucatori.size(); i++ ){
    //     cout << jucatori[i].nume << " " << jucatori[i].cuvant_tinta
    //         << " " << jucatori[i].litere_ghicite << endl;
    // }

    if ( cerinta == 'A' ){
        afiseaza_nume_castigatori( jucatori, vieti );
    }
    else{
        cout << "Cerinta Invalida." << endl;
    }

    return 0;
}