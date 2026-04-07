#include <iostream>
#include <vector>
using namespace std;

bool checkForDifferentByALetter( string a, string b){
    int counter = 0;
    for( long unsigned int i = 0; i < a.length(); i++ ){
        if( a[i] == b[i] ) {
            counter++;
        }
    }
    if( a.length() - counter == 1 ){
        return true;
    }
    else return false;
}

int main(){

    vector <string> words;
    string begin, end, current;
    string input;
    vector <string> wordpath;

    cin >> begin;
    getchar();
    cin >> end;

    current = begin;

    while( cin >> input ){
        if( input != begin ) {
        words.push_back(input);
        }
    }

    bool found = false;

    while( true ){
        if( current == end ){
            found = true;
            break;
        }

        bool linkFound = false;
        for( long unsigned int i = 0; i < words.size(); i++){
            if( checkForDifferentByALetter( current, words[i] ) ){
                current = words[i];
                wordpath.push_back( current );
                words.erase(words.begin() + i);
                linkFound = true;
                break;
            }
        }

        if( !linkFound ){
            break;
        }
    }    


    if( found ){
        cout << begin << " -> ";
        for( long unsigned int i = 0; i < wordpath.size(); i++){
            cout << wordpath[i] << (i == wordpath.size() - 1 ? "" : " -> ");
        }
    }
    else {
        cout << 0 << endl;
    }

    return 0;
}
