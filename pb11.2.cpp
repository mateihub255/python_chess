#include <iostream>
#include <map>
#include <vector>
#include <sstream>
using namespace std;

int main(){
    
    int p;

    cin >> p;
    getchar();
    map <string, string> prieteni_jocuri;
    string joc_cautat;

    for( int i = 0; i < p; i++ ){
        string nume, game_name;
        int nr;

        cin >> nume >> nr;

        getline( cin, game_name );

        prieteni_jocuri[nume] = game_name;
    }

    cin >> joc_cautat;

    // for( auto it : prieteni_jocuri ){
    //     cout << it.first << " " << it.second << endl;
    // }

    // cout << joc_cautat << endl;

    int count = 0;

    for( auto it : prieteni_jocuri ){
        if( it.second.find(joc_cautat) != string::npos ){
            count ++;
        }
    }

    cout << count << endl;

    return 0;
}