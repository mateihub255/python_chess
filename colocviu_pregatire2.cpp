#include <iostream>
#include <vector>
#include <sstream>
#include <map>
#include <set>
#include <iomanip>
using namespace std;

struct Client{

    string prenume_client;
    string tip_card;
    string cod_card;
    string data_expirare;
    double sold;

};

void card_types( vector <Client> clienti ){
    
    map <string, int> tipuri_card;

    for( int i = 0; i < clienti.size(); i++ ){
        tipuri_card[clienti[i].tip_card]++;
    }

    cout << tipuri_card.size() << endl;

    for( auto it : tipuri_card ){
        cout << it.first << "," << it.second << endl;
    }
}

void get_debt_and_debtors ( vector <Client> clienti){

    double datorie = 0;
    map <double, set<string>> nume_sold;

    for( int i = 0; i < clienti.size(); i++ ){
        if( clienti[i].sold < 0 ){
            datorie += clienti[i].sold;
            nume_sold[clienti[i].sold].insert(clienti[i].prenume_client);
        }
    }

    cout << fixed << setprecision(2) << datorie << endl;
    for( auto it : nume_sold ){
        for( auto it2 : it.second ){
            cout << it2 << " ";
        }
    }
    cout << endl;
}

void search_for_code ( vector <Client> clienti, string cod_cautat ){

    for( int i = 0; i < clienti.size(); i++ ){
        if( clienti[i].cod_card == cod_cautat){
            cout << fixed << setprecision(2) << clienti[i].prenume_client << " " << clienti[i].tip_card << " " << 
            clienti[i].cod_card << " " << clienti[i].data_expirare << " " <<clienti[i].sold
                << endl;
            return;
        }
    }

    cout << "CARD INVALID" <<  endl;
}

void count_expirations( vector <Client> clienti, string an ){

    set <string> date_neduplicate;
    int count_numbers = 0;
    int count = 0;

    for( int i = 0; i < clienti.size(); i++ ){
        date_neduplicate.insert(clienti[i].data_expirare);
    }

    for( auto it : date_neduplicate ){
        for( int i = 6; i < it.length(); i++ ){
            if( an[i - 6] == it[i] ){
                count_numbers++;
            }
        }
        if( count_numbers == 4 ){
            count++;
        }
        count_numbers = 0;
    }

    cout << count << endl;

}

void print_first_M_richest_billionaires( vector <Client> clienti, int M ){

    map <double, set<string> > sold_nume;
    int count = 0;

    for( int i = 0; i < clienti.size(); i++ ){
        sold_nume[ (-1) * clienti[i].sold].insert(clienti[i].prenume_client);
    }

    for( auto it : sold_nume ){
        count++;
        for( auto it2 : it.second ){
            cout << it2 << endl;
        }
        if( count == M) break;
    }
}

int main(){

    string command;
    string line;
    string word;
    string cod_cautat;
    string an;
    int M;

    vector <Client> clienti;

    cin >> command;
    if( command == "search"){
        cin >> cod_cautat;
    }
    else if( command == "expiration"){
        cin >> an;
    }
    else if( command == "richest"){
        cin >> M;
    }

    getchar();

    while( getline(cin, line) ){
        
        Client client;

        stringstream ss(line);

        ss >> client.prenume_client >> client.tip_card >> client.cod_card >> 
                client.data_expirare >> client.sold;

        clienti.push_back(client);
    }

    // for( int i = 0; i < clienti.size(); i++ ){
    //     cout << clienti[i].prenume_client << " " << clienti[i].tip_card << " " << 
    //     clienti[i].cod_card << " " << clienti[i].data_expirare << " " <<clienti[i].sold
    //         << endl;
    // }

    if( command == "stats" ){
        card_types( clienti );
    }
    else if( command == "debt" ){
        get_debt_and_debtors( clienti );
    }
    else if( command == "search" ){
        search_for_code( clienti, cod_cautat );
    }
    else if( command == "expiration" ){
        count_expirations( clienti, an );
    }
    else if( command == "richest" ){
        print_first_M_richest_billionaires( clienti, M );
    }
    else {
        cout << " Invalid Command " << endl;
    }

    return 0;
}
