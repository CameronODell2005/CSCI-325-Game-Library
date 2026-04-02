 #ifndef LIBRARY_H
 #define LIBRARY_H

 #include <list>
 #include <string>
 #include <iostream>
 #include <fstream>
 #include "game.h"

 using namespace std;

 class Library {
    private:
        list<Game> games;
        int sortMode;
    
    public:
        Library(int mode = 1);

        void insert_sorted(const Game& g);
        void display_all() const;
        void find_genre(const string& genre) const;
        void find_game(const string& titlePart) const;
        void delete_game(const string& title, int year);

        void load_from_file(const string& filename);
        void save_to_file(const string& filename) const;
 };

 #endif