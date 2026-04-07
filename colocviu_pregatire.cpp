#include <iostream>
#include <vector>
#include <cctype>
#include <algorithm>
#include <sstream>
using namespace std;

struct Player{
    string name;
    vector <int> players_numbers;
    int number_of_tickets;
};

int main(){

    vector <int> winning_numbers;
    int temp_nr;
    char analysis_type;
    string line;

    for( int i = 0; i < 6; i++ ){
        cin >> temp_nr;
        winning_numbers.push_back(temp_nr);
    }

    cin >> analysis_type;

    vector <Player> players;

    while(getline(cin, line) ){

        stringstream ss(line);
        Player temp_player;
        string word;
        string name;
        vector <int> players_numbers;

        while( ss >> word ){
            if( !isdigit(word[0]) ){
                name = word;
                name.append(" ");
                ss >> word;
                name.append(word);
            }
            else{
                temp_player.players_numbers.push_back(stoi(word));
            }
        }
        temp_player.name = name;
        temp_player.number_of_tickets = temp_player.players_numbers.size() / 6;
        players.push_back(temp_player);
    }

    if( analysis_type == 'A' ){

        int freq[50] = {0};
        for( int i = 0; i < players.size(); i++){
            for( int j = 0; j < players[i].players_numbers.size(); j++){
                freq[players[i].players_numbers[j]]++;
            }
        }

        int max_appearances = -1;
        int min_number_that_appeared_most_times;
        for( int i = 0; i < 50; i++){
            if( freq[i] > max_appearances ){  // pt ca strict mai mare ramane cel mai mic gasit
                max_appearances = freq[i];
                min_number_that_appeared_most_times = i;
            }
        }

        cout << min_number_that_appeared_most_times << " " << max_appearances << endl;
    }

    if( analysis_type == 'B' ){

        int max_nr_of_tickets = -1;
        for( int i = 0; i < players.size(); i++ ){
            if ( players[i].number_of_tickets > max_nr_of_tickets ){
                max_nr_of_tickets = players[i].number_of_tickets;
            }
        }

        cout << max_nr_of_tickets << endl;

    }

    if( analysis_type == 'C' ){

        int freq[50] = {0};
        for( int i = 0; i < players.size(); i++){
            for( int j = 0; j < players[i].players_numbers.size(); j++){
                freq[players[i].players_numbers[j]]++;
            }
        }

        int max_appearances = -1;
        for( int i = 0; i < 50; i++){
            if( freq[i] > max_appearances ){
                max_appearances = freq[i];
            }
        }

        for( int i = 0; i <= max_appearances; i++ ){
            for( int j = 1; j < 50; j++ ){
                if( freq[j] == i ){
                    cout << j << " ";
                }
            }
        }
        cout << endl;
    }

    if( analysis_type == 'D' ){

        int max_correct_numbers = -1;

        for( int i = 0; i < players.size(); i++){
            for( int k = 1; k <= players[i].number_of_tickets; k++){
                int correct_numbers_count = 0;
                for( int j = 0; j < 6; j++ ){
                    for( int b = (k - 1) * 6 ; b <= (k - 1) * 6 + 5; b++){
                        if( winning_numbers[j] == players[i].players_numbers[b]){
                            correct_numbers_count++;
                        }
                    }
                }
                if( correct_numbers_count > max_correct_numbers ){
                    max_correct_numbers = correct_numbers_count;
                }
            }
        }

        cout << max_correct_numbers << endl;

    }

    if( analysis_type == 'E' ){

        vector <string> winners;

        for( int i = 0; i < players.size(); i++){
            for( int k = 1; k <= players[i].number_of_tickets; k++){
                int correct_numbers_count = 0;
                for( int j = 0; j < 6; j++ ){
                    for( int b = (k - 1) * 6 ; b <= (k - 1) * 6 + 5; b++){
                        if( winning_numbers[j] == players[i].players_numbers[b]){
                            correct_numbers_count++;
                        }
                    }
                }
                if( correct_numbers_count == 6 ){
                    winners.push_back(players[i].name);
                    break;
                }
            }
        }

        if( winners.size() > 0 ){
            sort( winners.begin(), winners.end());
            for( int i = 0; i < winners.size(); i++ ){
                cout << winners[i] << endl;
            }
        }
        else{
            cout << "Niciun castigator" << endl;
        }

    }

    return 0;
}