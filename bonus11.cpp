#include <iostream>
#include <map>
#include <vector>
#include <sstream>
#include <iomanip>
using namespace std;

int main(){
    
    double suma = 0;
    int n;
    int nr_note = 0;

    while( cin >> n ){
        if( n >= 1 && n <= 10 ){
            suma += n;
            nr_note++;
        }
        double medie;
        medie  =  suma / nr_note;
        cout << fixed << setprecision(2) << medie << " ";
    }

    cout << endl;
    
    return 0;
}