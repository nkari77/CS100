#include "../header/songlist.h"
#include "../header/songfile.h"
#include "../header/userfile.h"
#include "../header/userFavorites.h"
#include "../header/findSimilarity.h"
#include "../header/randomRecommend.h"


#include <iostream>
#include <ctime>


using namespace std;

const string ALL_SONGS_LIST = "Songs.csv";
const string USER_LIST = "Users.txt";

int main() {
    SongFile allsongs(ALL_SONGS_LIST);
    UserFile userf(USER_LIST);
    SongList mylist;
    vector<string> users;

    string user_tmp;
    string userName = "user";
    string command = ""; //user's command
    bool showTen = false;
    string recChoice = "general"; //recommend choice.
    string listChoice = "single"; // show in one or ten.
    string another = "n";

    string recBy = "artist";
    string recArtist = "artist";
    string recAlbum = "album";
    string recGenre2 = "genre_2";
    string recGenre1 = "genre_1";
    string recTime = "2000";

    if(userf.isEmpty()) {
        cout << "There are no current users" << endl;
    }
    else {
        users = userf.loadUsers();
        cout << "Current Users: " << endl;
        for(string& user : users) {
            cout << user << " ";
        }
        cout << endl;
    }

    cout << "Input user's name" << endl; // user's name
    cin >> userName;
    std::string userPath = "user lists/" + userName + "'s song list.csv"; //Defind a string with path to user's song list.
    SongFile myfile(userPath);

    UserFavorites userFavorites(userPath); //Initialize UserFavorites directly with the user's song list CSV file
    
    FindSimilarity findSimilarity(userFavorites);
    RandomRecommend rRecommend(ALL_SONGS_LIST);


    if(myfile.isEmpty()) {
        users.push_back(userName); // add new user to list of users
    }
    else {
        mylist = myfile.loadList(); // existing user -> load songlist from file
    }

    cout << "WELCOME, " << userName << "." << endl;
    cout << userName << "'s song list:" << endl;
    cout << "--------------------------------------------------------------------------------------------------------------" << endl;
    cout << "add(Add customize song), load(Load song from database), random(Randomly add a song to list from database), remove(Remove any song in your list), " << endl;
    cout << "print(Show the whole list now), save(Save present song list), recommend(Recommend song based on your song list), exit(Exit the application)." << endl;
    cout << "-------------------------------------------------------------------------------------------------------------------" << endl;

    while (true) {
        cout << "Available commands: add, load, random, remove, print, recommend, save, exit" << endl;
        cout << "\nEnter a command: " << endl;
        cout << "--------------------------------------------------------------------------" << endl;
        cin >> command;

        if (command == "add") {
            bool cYear = true; //check correct year entered.
            string title, artist, album, genre_1, genre_2, time;

            cout << "Enter song title: ";
            cin.ignore();
            getline(cin, title);
            cout << "Enter artist: ";
            getline(cin, artist);
            cout << "Enter album: ";
            getline(cin, album);
            cout << "Enter primary genre: ";
            getline(cin, genre_1);
            cout << "Enter secondary genre: ";
            getline(cin, genre_2);

            // Validate the time to ensure it's a valid decade
            while (cYear) {
                cout << "Enter time (decade): ";
                getline(cin, time);

                // Convert time string to integer to check validity
                try {
                    int year = stoi(time);
                    if (year % 10 != 0) {
                        cout << "You should enter the decade of the year instead of specific year. ex: 1984 = 1980." << endl;
                    } else {
                        cYear = false; // Valid decade, exit.
                    }
                } catch (invalid_argument& e) {
                    cout << "Invalid input. Please enter a valid decade (e.g., 1980)." << endl;
                }
            }

            mylist.addSong(title, artist, album, genre_1, genre_2, time);
            cout << "Song added: " << title << endl;
        }

        else if (command == "load") {
            string songTitle;
            cout << "Enter the title of the song to load from CSV: ";
            cin.ignore(); 
            getline(cin, songTitle);
            Song newsong = allsongs.loadSong(songTitle);
            if (newsong.title != "FAILURE") {
                mylist.addSong(newsong);
                cout << "Song loaded successfully." << endl;
            } else {
                cout << "Song not found in database." << endl;
            }
        }

        else if (command == "random") {
            Song newsong = allsongs.loadRandom();
            if (newsong.title != "FAILURE") {
                mylist.addSong(newsong);
                cout << "Random song added to your list." << endl;
            } else {
                cout << "Failed to add a random song." << endl;
            }
        }

        else if (command == "remove") {
            string title;
            cout << "Enter the title of the song to remove: ";
            cin.ignore(); 
            getline(cin, title);

            mylist.removeSong(title);
            cout << "Song removed: " << title << endl;
        }


        else if (command == "print") {
            cout << userName << "'s song list:" << endl;
            mylist.printList();
        }

        else if (command == "save") {
            myfile.saveList(mylist);
            userf.saveUsers(users);
        }

        else if(command == "showfavor"){ //A test to show user's favorite attributes of songs. Since user favorites should be private, this would be delete later.
        userFavorites.showUserFavorites(); // Show user's favorite attributes
        }
         
        else if (command == "recommend") {
        findSimilarity.updateFavorites(mylist);
        cout <<"Show General recommend or Specific recommend? (general/specific)" << endl;
        cin >> recChoice;
        if(recChoice == "general"){
            cout<<"Show one single recommend song or show in a list of 10? (single/ten)" << endl;
            cin >> listChoice;
            if(listChoice == "single"){
            showTen = false;
            findSimilarity.findMostSimilar(); // Find the most similar song
            int randomindex = findSimilarity.showRecommend(showTen); // Display the most similar song
            string addchoice;
            cout << "Add songs to your list? (y/n)" << endl;
            cin >> addchoice;
            if(addchoice == "y" || addchoice == "yes") {                
            mylist.addSong(allsongs.loadSong(findSimilarity.getRatings().at(randomindex).first));
            }
            cout <<"Recommend another song? (y/n)" << endl;
            cin >> another;
            while(another == "y"){
                findSimilarity.findMostSimilar();
                int randomindex =findSimilarity.showRecommend(showTen); 
                string addchoice;
                cout << "Add song to your list? (y/n)" << endl;
                cin >> addchoice;
                if(addchoice == "y" || addchoice == "yes") {                
                mylist.addSong(allsongs.loadSong(findSimilarity.getRatings().at(randomindex).first));
            }
                cout <<"Recommend another song? (y/n)" << endl;
                cin >> another;
            }
            }
            else if(listChoice == "ten"){
            showTen = true;
            findSimilarity.findMostSimilar(); // Find the most similar song
            findSimilarity.showRecommend(showTen); // Display the most similar song
            string addchoice;
            cout << "Add songs to your list? (y/n)" << endl;
            cin >> addchoice;
            if(addchoice == "y" || addchoice == "yes") {
                for(int i = 0; i < 10; i++) {
                    mylist.addSong(allsongs.loadSong(findSimilarity.getRatings().at(i).first));
                }
            }
            }
            else{
                cout << "Invalid choice. Please enter 'single' or 'ten'." << endl;
            }
        }

        else if(recChoice == "specific"){
            
            cout <<"---------------------------------------------------------" << endl;
            cout <<"Specific recommendation menu: (Type the number)" << endl;
            cout <<"1. Recommend by Artist: " << endl;
            cout <<"2. Recommend by Album: " << endl;
            cout <<"3. Recommend by Primary-Genre: " << endl;
            cout <<"4. Recommend by Secondary-Genre: " << endl;
            cout <<"5. Recommend by Time of decade: " << endl;
            cout <<"---------------------------------------------------------" << endl;
            cout << endl;

            std::cin.ignore();
            std::getline(std::cin, recBy); //User's choice.

            if(recBy == "1"){
               cout << "Type in the name of Artist you want: (type a '-' Before it)";
               std::cin.ignore();
               std::getline(std::cin, recArtist);      
               rRecommend.recommendByArtist(recArtist);
            }

            else if(recBy == "2"){
               cout << "Type in the name of Album you want: (type a '-' Before it)";
               std::cin.ignore();
               std::getline(std::cin, recAlbum);
               rRecommend.recommendByAlbum(recAlbum);
            }

            else if(recBy == "4"){
               cout << "Type in the name of Secondary-Genre you want: (type a '-' Before it)";
               std::cin.ignore();
               std::getline(std::cin, recGenre2);
               rRecommend.recommendByGenre2(recGenre2);
            }

            else if(recBy == "3"){
            cout << "Type in the name of Primary-Genre you want: (type a '-' Before it) ";
            std::cin.ignore();
            std::getline(std::cin, recGenre1);
            rRecommend.recommendByGenre2(recGenre1);
            }

            else if(recBy == "5"){
            cout << "Type in the time of decade you want: (type a '-' Before it)";
            std::cin.ignore();
            std::getline(std::cin, recTime);
            rRecommend.recommendByTime(recTime);
            }
            

            else{
                cout << "Error! Invalid command, return to main menu" << endl;
            }
        }

        else{
            cout << "Invalid choice. Please enter 'general' or 'specific'" << endl;
        }
        }

        else if(command == "reset"){
            
        }

        else if (command == "exit") {
            cout <<"Save your song list before leaving? (y/n)";
            string savePresent;
            cin >> savePresent;
            if(savePresent == "y"){
                myfile.saveList(mylist);
                userf.saveUsers(users);
            }
            else if(myfile.isEmpty()) {
                userName = "user lists/" + userName + "'s song list.csv";
                remove(userName.c_str());
            }
            cout << "Exiting the program. Thank you for using." << endl;
            break;
        }
        else {
            cout << "Unknown command. Please try again." << endl;
        }
    }

    return 0;
}