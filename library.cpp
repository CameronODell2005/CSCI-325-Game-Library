#include "library.h"

// Constructor
Library::Library(int mode) {
    sortMode = mode;
}

// Insert sorted
void Library::insert_sorted(const Game& g) {
    auto it = games.begin();
    while (it != games.end()) {
        if (sortMode == 1) { // title
            if (g.title < it->title) break;
        } else { // year
            if (g.year < it->year) break;
        }
        ++it;
    }
    games.insert(it, g);
}

// Display all
void Library::display_all() const {
    for (const auto& g : games) {
        cout << g.title << " | "
             << g.publisher << " | "
             << g.genre << " | "
             << g.hoursPlayed << " hrs | $"
             << g.price << " | "
             << g.year << endl;
    }
}

// Find genre
void Library::find_genre(const string& genre) const {
    bool found = false;
    for (const auto& g : games) {
        if (g.genre == genre) {
            cout << g.title << " (" << g.year << ")\n";
            found = true;
        }
    }
    if (!found) cout << "No games found for that genre.\n";
}

// Find game by title substring
void Library::find_game(const string& titlePart) const {
    bool found = false;
    for (const auto& g : games) {
        if (g.title.find(titlePart) != string::npos) {
            cout << g.title << " | "
                 << g.publisher << " | "
                 << g.genre << " | "
                 << g.hoursPlayed << " hrs | $"
                 << g.price << " | "
                 << g.year << endl;
            found = true;
        }
    }
    if (!found) cout << "No matching games found.\n";
}

// Delete game
void Library::delete_game(const string& title, int year) {
    for (auto it = games.begin(); it != games.end(); ++it) {
        if (it->title == title && it->year == year) {
            games.erase(it);
            cout << "Game deleted.\n";
            return;
        }
    }
    cout << "Game not found.\n";
}

// Load file (fully safe)
void Library::load_from_file(const string& filename) {
    ifstream file(filename);
    if (!file) return;

    string line;
    while (getline(file, line)) {
        Game g;
        size_t pos = 0;
        size_t next;

        // Title
        next = line.find('|', pos);
        g.title = line.substr(pos, next - pos);
        pos = next + 1;

        // Publisher
        next = line.find('|', pos);
        g.publisher = line.substr(pos, next - pos);
        pos = next + 1;

        // Genre
        next = line.find('|', pos);
        g.genre = line.substr(pos, next - pos);
        pos = next + 1;

        // Hours Played
        next = line.find('|', pos);
        g.hoursPlayed = stof(line.substr(pos, next - pos));
        pos = next + 1;

        // Price
        next = line.find('|', pos);
        g.price = stof(line.substr(pos, next - pos));
        pos = next + 1;

        // Year
        g.year = stoi(line.substr(pos));

        insert_sorted(g);
    }
}

// Save file
void Library::save_to_file(const string& filename) const {
    ofstream file(filename);
    for (const auto& g : games) {
        file << g.title << "|"
             << g.publisher << "|"
             << g.genre << "|"
             << g.hoursPlayed << "|"
             << g.price << "|"
             << g.year << endl;
    }
}