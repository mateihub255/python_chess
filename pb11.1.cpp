#include <iostream>
#include <queue>
#include <map>
#include <vector>
#include <sstream>
using namespace std;

int main(){

    int n; 
    map <string, string> dictionar;
    string cuvant;
    cin >> n;
    getchar();

    for( int i = 0; i < n; i++ ){

        string cheie, valoare;

        getline( cin, cheie, ',');

        getline( cin, valoare);

        dictionar[cheie] = valoare;
    }

    while( cin >> cuvant ){
        if( dictionar.count(cuvant) ){
            cout << cuvant << ": " << dictionar[cuvant] << endl;
        }
        else{
            cout << cuvant << ": -" << endl;
        }
    }

    return 0;
}