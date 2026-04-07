#include <iostream>
#include <vector>
#include <sstream>
#include <cctype>
#include <map>
#include <cmath>
#include <algorithm>
using namespace std;

struct Client{

    string nume;
    vector <int> tranzactii;

};

void max_sold_final( vector <Client> clienti ){

    int max_sold = -1;
    string nume_sold_maxim;
    map <string, int> sold;

    for( int i = 0; i < clienti.size(); i++ ){
        for( int j = 0; j < clienti[i].tranzactii.size(); j++ ){
            sold[clienti[i].nume] += clienti[i].tranzactii[j];
        }
    }

    for( auto it : sold ){
        if( it.second > max_sold ){
            max_sold = it.second;
            nume_sold_maxim = it.first;
        }
    }

    cout << nume_sold_maxim << " " << max_sold << endl;
}

void nr_clienti_peste_limita( vector <Client> clienti, int limita){

    int count = 0;
    int final_count = 0;

    for( int i = 0; i < clienti.size(); i++ ){
        for( int j = 0; j < clienti[i].tranzactii.size(); j++ ){
            if( abs(clienti[i].tranzactii[j]) > limita ){
                count++;
            }
        }
        if( count > 0 ){
            final_count++;
        }
        count = 0;
    }

    cout << final_count << endl;
}

void lista_tranzactiilor_sortate( vector <Client> clienti ){

    vector <int> lista_tranzactiilor;

    for( int i = 0; i < clienti.size(); i++ ){
        for( int j = 0; j < clienti[i].tranzactii.size(); j++ ){
            lista_tranzactiilor.push_back(clienti[i].tranzactii[j]);
            }
        }

        sort( lista_tranzactiilor.begin(), lista_tranzactiilor.end());

        for( int i = 0; i < lista_tranzactiilor.size(); i++ ){
                cout << lista_tranzactiilor[i] << " ";
            }
        cout << endl;
}

void max_depuneri_consecutive( vector <Client> clienti ){

    int max_depuneri = -1;
    int count_depuneri_consecutive = 0;

    for( int i = 0; i < clienti.size(); i++ ){
        for( int j = 0; j < clienti[i].tranzactii.size(); j++ ){
            if( clienti[i].tranzactii[j] > 0 ){
                count_depuneri_consecutive++;
            }
            else{
                if( count_depuneri_consecutive > max_depuneri ){
                max_depuneri = count_depuneri_consecutive;
                }
                count_depuneri_consecutive = 0;
            }
        }
        if( count_depuneri_consecutive > max_depuneri ){
            max_depuneri = count_depuneri_consecutive;
        }
        count_depuneri_consecutive = 0;
    }

    cout << max_depuneri << endl;
}

void persoane_in_gaura_financiar_vorbind( vector <Client> clienti ){

    map <string, int> nume_sold_in_gaura;
    int sold = 0;

    for( int i = 0; i < clienti.size(); i++ ){
        for( int j = 0; j < clienti[i].tranzactii.size(); j++ ){
            sold += clienti[i].tranzactii[j];
        }    
        if( sold < 0 ){
            nume_sold_in_gaura[clienti[i].nume] = sold; 
        }
        sold = 0;
    }

    if( nume_sold_in_gaura.empty() ){
        cout << "Toti sunt pe plus." << endl;
    }
    else{
        for( auto it : nume_sold_in_gaura ){
            cout << it.first << endl;
        }
    }
}

int main(){

    int limita;
    char cerinta;
    string linie;
    string cuvant;
    vector <Client> clienti;

    cin >> limita >> cerinta;
    getchar(); // mai safe asa?

    while( getline(cin, linie) ){

        stringstream ss(linie);
        string nume_partial;
        Client client;
        
        while(ss >> cuvant){
            if( isalpha(cuvant[0]) ){
                nume_partial = cuvant;
                nume_partial.append(" ");
                ss >> cuvant;
                nume_partial.append(cuvant);
            }
            else{
                client.tranzactii.push_back(stoi(cuvant));
            }
        }
        client.nume = nume_partial;
        clienti.push_back(client);
    }

    if( cerinta == 'A' ){
        max_sold_final( clienti );
    }
    else if( cerinta == 'B' ){
        nr_clienti_peste_limita( clienti, limita );
    }
    else if( cerinta == 'C' ){
        lista_tranzactiilor_sortate( clienti );
    }
    else if( cerinta == 'D' ){
        max_depuneri_consecutive( clienti );
    }
    else if( cerinta == 'E' ){
        persoane_in_gaura_financiar_vorbind( clienti );
    }
    else {
        cout << "Cerinta Invalida" << endl;
    }

    return 0;
}