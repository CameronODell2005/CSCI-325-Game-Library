#include <iostream>
#include "library.h"

using namespace std;

// Safe int input
int getInt() {
    int x;
    while (!(cin >> x)) {
        cout << "Invalid input. Enter a number: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');
    return x;
}

// Safe float input
float getFloat() {
    float x;
    while (!(cin >> x)) {
        cout << "Invalid input. Enter a number: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');
    return x;
}

int main() {
    int sortChoice;
    cout << "Choose sorting method:\n1. Sort by Title\n2. Sort by Year\nChoice: ";
    sortChoice = getInt();

    while (sortChoice != 1 && sortChoice != 2) {
        cout << "Invalid choice. Enter 1 or 2: ";
        sortChoice = getInt();
    }

    Library lib(sortChoice);
    lib.load_from_file("games.txt");

    int choice;
    do {
        cout << "\n==== Game Library Menu ====\n";
        cout << "1. Display All Games\n2. Add Game\n3. Find by Genre\n";
        cout << "4. Search by Title\n5. Delete Game\n6. Save & Exit\n";
        cout << "Choice: ";
        choice = getInt();

        switch (choice) {
            case 1:
                lib.display_all();
                break;

            case 2: {
                Game g;
                cout << "Title: "; getline(cin, g.title);
                cout << "Publisher: "; getline(cin, g.publisher);
                cout << "Genre: "; getline(cin, g.genre);
                cout << "Hours Played: "; g.hoursPlayed = getFloat();
                cout << "Price: "; g.price = getFloat();
                cout << "Year: "; g.year = getInt();
                lib.insert_sorted(g);
                break;
            }

            case 3: {
                string genre;
                cout << "Enter genre: "; getline(cin, genre);
                lib.find_genre(genre);
                break;
            }

            case 4: {
                string title;
                cout << "Enter title keyword: "; getline(cin, title);
                lib.find_game(title);
                break;
            }

            case 5: {
                string title;
                int year;
                cout << "Title: "; getline(cin, title);
                cout << "Year: "; year = getInt();
                lib.delete_game(title, year);
                break;
            }

            case 6:
                lib.save_to_file("games.txt");
                cout << "Library saved. Exiting...\n";
                break;

            default:
                cout << "Invalid menu option.\n";
        }

    } while (choice != 6);

    return 0;
}