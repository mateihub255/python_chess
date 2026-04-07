#include <iostream>
#include <set>
using namespace std;

int main(){

    multiset <unsigned int> ms;
    unsigned int number;
    while( cin >> number ){
        ms.insert(number);
    }

    while( ms.size() > 1 ){
        
    auto it1 = prev( ms.end() );
    auto it2 = prev( it1 );
    if( *it1 == *it2 ){
        ms.erase( it2 );
        ms.erase( it1 );
        }
    else {
        unsigned int sub = *it1 - *it2;
        ms.insert( sub );
        ms.erase( it2 );
        ms.erase( it1 );
        }
    }

    if( ms.empty() == 1 ){
        cout << -1 << endl;
    }
    else {
        cout << *ms.begin() << endl;
    }

    return 0;
}