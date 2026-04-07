#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <set>
#include <algorithm>
#include <map>
using namespace std;

struct Produs{

    string nume_produs;
    string cod_de_bare;
    double pret;
};

bool comp( struct Produs prod1, struct Produs prod2 ){
    if( prod1.pret == prod2.pret ){
        return prod1.nume_produs < prod2.nume_produs;
    }
        return prod1.pret > prod2.pret;
}

vector <Produs> elimina_din_stoc( vector <Produs> stoc, 
    vector <string> produse_de_eliminat){

    for( int i = 0; i < produse_de_eliminat.size(); i++ ){
        for( int j = 0; j < stoc.size(); j++ ){
            if( produse_de_eliminat[i] == stoc[j].cod_de_bare ){
                stoc.erase(stoc.begin() + j);
                break;
            }
        }
    }

    return stoc;

    // vector <Produs> stoc_updatat;

    // for( int i = 0; i < stoc.size(); i++){
    //     bool trebuie_sters = false;
    //     for( int j = 0; j < produse_de_eliminat.size(); j++){
    //         if( produse_de_eliminat[j] == stoc[i].cod_de_bare ){
    //             trebuie_sters = true;
    //             break;
    //         }
    //     }
    //     if( trebuie_sters == false ){
    //         stoc_updatat.push_back(stoc[i]);
    //     }
    // }

    // return stoc_updatat;
}

vector <Produs> adauga_produs_in_stoc( vector <Produs> stoc, 
    queue <Produs> lista_asteptare){

    stoc.push_back(lista_asteptare.front());
    lista_asteptare.pop();

    return stoc;
}

void afiseaza_produse_stoc( vector <Produs> stoc ){
    sort( stoc.begin(), stoc.end(), comp);

    for( int i = 0; i < stoc.size(); i++ ){
        cout << fixed << setprecision(2) << stoc[i].nume_produs 
        << " " << stoc[i].pret << endl;
    }
}

void get_produse_unice( vector <Produs> stoc ){
    set <string> nume_unice;

    for( int i = 0; i < stoc.size(); i++ ){
        nume_unice.insert(stoc[i].nume_produs);
    }

    for( auto it : nume_unice ){
        cout << it << endl;
    }
}

void printeaza_suma_totala_per_produs( vector <Produs> stoc ){

    map <string, double> ajutooor; 

    for( int i = 0; i < stoc.size(); i++ ){
        ajutooor[stoc[i].nume_produs] += stoc[i].pret;
        // cheia e aceesi pt produse cu acelasi nume
    }

    for( auto it : ajutooor ){
        cout << it.first << " -> " << it.second << endl;
    }
}

void afiseaza_statistica_pret( vector <Produs> stoc ){

    map <double , int> pret_nr_produse;

    for( int i = 0; i < stoc.size(); i++ ){
        pret_nr_produse[stoc[i].pret]++;
    }

    for( auto it : pret_nr_produse ){
        cout << it.first << " -> " << it.second << endl;
    }    
}

int main(){

    int n, m, p;
    vector <Produs> stoc;
    queue <Produs> lista_asteptare;
    vector <string> produse_de_eliminat;
    char cerinta;

    cin >> n;

    // --- CITIRE STOC ---
    for( int i = 0; i < n; i++ ){
        Produs produs;

        cin >> produs.nume_produs >> produs.cod_de_bare 
            >> produs.pret;
        
        stoc.push_back(produs);
    }

    cin >> m;

    // --- CITIRE LISTA DE ASTEPTARE ---
    for ( int i = 0; i < m; i++ ){
        Produs produs;
        
        cin >> produs.nume_produs >> produs.cod_de_bare 
            >> produs.pret;

        lista_asteptare.push(produs);
    }

    cin >> p;


    string buffer;

    // --- CITIRE PRODUSE DE ELIMINAT ---
    for( int i = 0; i < p ; i++ ){
        cin >> buffer;
        produse_de_eliminat.push_back(buffer);
    }

    cin >> cerinta;

    stoc = elimina_din_stoc( stoc, produse_de_eliminat );

    if( cerinta == 'a'){
        // stoc = elimina_din_stoc( stoc, produse_de_eliminat);
        afiseaza_produse_stoc( stoc );
    }
    else if( cerinta == 'b'){
        stoc = adauga_produs_in_stoc( stoc, lista_asteptare );
        afiseaza_produse_stoc( stoc );
    }
    else if( cerinta == 'c'){
        get_produse_unice( stoc );
    }
    else if( cerinta == 'd'){
        printeaza_suma_totala_per_produs( stoc );
    }
    else if( cerinta == 'e'){
        afiseaza_statistica_pret( stoc );
    }
    else{
        cout << "Cerinta Invalida" << endl;
    }

    return 0;
}