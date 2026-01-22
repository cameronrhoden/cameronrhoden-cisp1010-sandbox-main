#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>

using namespace std;

const int MAX_TITLE_LENGTH = 50;

struct Game {
    char title[MAX_TITLE_LENGTH];
    int releaseYear;
    bool played;
};

void lowercaseEverything(char w[]);

int main() {
    Game games[5];           // array of Game objects
    Game releaseYear;
    Game played;
    char filename[25];

    ifstream inFile;

    cout << "Welcome to the Video Game Library Tracker." << endl;

    // ask for file name
    cout << "Enter input file name: ";
    cin >> filename;

    // open the file
    inFile.open(filename);

    if (inFile.fail()) {
        cout << "File does not exist" << endl;
        return 0;
    }

    // check if file is empty
    char c;
    inFile.get(c);
    if (inFile.eof()) {
        cout << "File is empty" << endl;
        return 0;
    }
    inFile.putback(c); // put the char back

    // print header
    cout << " " << setw(28) << left << "Title";
    cout << " " << setw(8) << right << "Year";
    cout << " " << setw(9) << right << "Played" << endl;
    cout << "------------------------------------------------" << endl;

    // read titles into the array
    int counter = 0;
    while (inFile.getline(games[counter].title, 50)) {
        inFile >> games[counter].releaseYear;
        inFile >> games[counter].played;
        inFile.get(c);
        counter++;
    }

    // lowercase all titles
    for (int i = 0; i < counter; i++) {
        lowercaseEverything(games[i].title);
    }

    // print titles to check
    for (int i = 0; i < counter; i++) {
        cout << games[i].title << endl;
        cout << games[i].releaseYear << endl;
        cout << games[i].played << endl;
    }


    inFile.close();

    cout << "------------------------------------------------" << endl;
    return 0;
}

void lowercaseEverything(char w[]) {
    for (int i = 0; i < strlen(w); i++) {
        w[i] = tolower(w[i]);
    }
}