#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>

using namespace std;

// Constants
const int maxItems = 50;
string hiddenLabel;

// Themes
const string theme1Words[50] = {
    "Aqua", "Charcoal", "Cocoa", "Emerald", "Lemon", "Mint", "Onyx", "Ruby", "Slate", "Topaz",
    "Wheat", "Indigo", "Lilac", "Red", "Blue", "Green", "Orange", "Purple", "Pink", "White",
    "Black", "Brown", "Silver", "Gold", "Beige", "Cyan", "Navy", "Teal", "Salmon", "Olive",
    "Amber", "Ivory", "Cream", "Coral", "Tan", "Plum", "Jade", "Khaki", "Peach", "Mocha",
    "Denim", "Walnut", "Cherry", "Garnet", "Blush", "Ochre", "Rust", "Bronze", "Ice"
};

const string theme2Words[50] = {
    "Apple", "Mango", "Orange", "Papaya", "Banana", "Lychee", "Cherry", "Guava", "Pear", "Kiwi",
    "Lemon", "Melon", "Plum", "Fig", "Date", "Olive", "Peach", "Nance", "Yuzu", "Imbu", "Santol",
    "Acerola", "Rowan", "Quince", "Feijoa", "Loquat", "Ugli", "Kiwano", "Mirabel", "Cactus",
    "Durian", "Pomelo", "Jujube", "Bacuri", "Rambai", "Lulo", "Marula", "Salak", "Mamey", "Ackee",
    "Langsat", "CamuCamu", "Bilimbi", "Pawpaw", "Physic", "ItaPalm", "Bignay", "Maqui", "Sapote", "Cupuacu"
};

const string theme3Words[50] = {
    "Albania", "Algeria", "Andorra", "Angola", "Antigua", "Argentina", "Armenia", "Ecuador",
    "Austria", "Bahamas", "Bahrain", "Barbados", "Belarus", "Belgium", "Belize", "Benin",
    "Bolivia", "Bosnia", "Botswana", "Brazil", "Brunei", "Bulgaria", "Senegal", "Burundi",
    "Cabo Verde", "Cambodia", "Cameroon", "Canada", "Chile", "China", "Colombia", "Comoros",
    "Cyprus", "Denmark", "Djibouti", "Dominica", "Ecuador", "Egypt", "Japan", "Estonia",
    "Eswatini", "Fiji", "Finland", "France", "Gabon", "Gambia", "Georgia", "Germany",
    "Ghana", "Greece"
};

// Function declarations
void copyTheme(int theme, string words[]); 
void shuffleArray(string arr[], int size); 
void duplicateWords(string source[], string dest[], int count); 
void fillAnswerGrid(string source[], string answerGrid[][8], int gridSize);
void fillDisplayGrid(string display[][8], int gridSize, string face);
void showGrid(string grid[][8], int size);
void getCoords(int& row, int& col, int size);
bool isMatch(string a, string b);
void wait(int seconds);

int main() {
    srand(static_cast<unsigned int>(time(0)));

    int themeChoice;
    char gridInput, speedInput;
    int gridSize, pairCount, waitTime;

    string words[50];
    string duplicated[64];
    string answerGrid[8][8];
    string displayGrid[8][8];

    // Menu
   cout << "Select Theme:" <<endl<<  "Colors(1)"<< endl<< "Fruits(2)" << endl<<"Countries(3)" <<endl<<  "Enter (1-3);";
    cin >> themeChoice;
    if (themeChoice == 1){hiddenLabel = "Colors";}
    else if (themeChoice == 2){hiddenLabel = "Fruits";}
    else {hiddenLabel = "Countries";}
    // Grid size menu
    cout << "Select Grid Size:" << endl<< "4x4 (S)"<< endl<<" 6x6 (M)"<< endl<<"8x8 (L)"<<endl<<"Enter (S, M, L): ";
    cin >> gridInput;

    if (gridInput == 'S') { gridSize = 4; pairCount = 8; }
    else if (gridInput == 'M') { gridSize = 6; pairCount = 18; }
    else { gridSize = 8; pairCount = 32; }

    // Speed menu
    cout << "Select Reveal Speed:" <<endl<< "2 sec (F)"<< endl<< "4 sec (M)"<<endl<<"6 sec (S)"<< endl<< "Enter (F, M, S): ";
    cin >> speedInput;
    
        if (speedInput == 'F') waitTime = 2;
    else if (speedInput == 'M') waitTime = 4;
    else waitTime = 6;

    // Load theme words and prepare game
    copyTheme(themeChoice, words); // copy theme# into an array 
    shuffleArray(words, 50); //shuffle array words[]
    duplicateWords(words, duplicated, pairCount); //duplicates first x amount of items in words [] according to the pair count and puts it in new array duplicated []
    shuffleArray(duplicated, pairCount * 2); // shuffles array duplicated[]
    fillAnswerGrid(duplicated, answerGrid, gridSize); // fills answerGrid[] with words from duplicated
    fillDisplayGrid(displayGrid, gridSize, hiddenLabel); // fills display grid with theme name 

    int matches = 0;
    auto start = chrono::steady_clock::now();

    while (matches < pairCount) {
        showGrid(displayGrid, gridSize);
        cout << endl <<"Select first square (e.g., A1): ";
        int r1, c1, r2, c2;
        getCoords(r1, c1, gridSize);
        displayGrid[r1][c1] = answerGrid[r1][c1];
        showGrid(displayGrid, gridSize);

        cout << endl <<"Select second square (e.g., B2): ";
        getCoords(r2, c2, gridSize);
        displayGrid[r2][c2] = answerGrid[r2][c2];
        showGrid(displayGrid, gridSize);

        if ((answerGrid[r1][c1] == answerGrid[r2][c2]) && !(r1 == r2 && c1 == c2)) {
            cout << "Match!"<< endl;
            matches++; // increase match counter
        } else {
            cout << "No match. Try again!!" << endl;
            wait(waitTime);
            displayGrid[r1][c1] = hiddenLabel; // cover up first square
            displayGrid[r2][c2] = hiddenLabel; // cover up second square
        }
    }

    auto end = chrono::steady_clock::now();
    int seconds = chrono::duration_cast<chrono::seconds>(end - start).count(); // subtracts end time from start time to find time elapsed in seconds
    cout << endl << "You won! Time: " << seconds << " seconds"<< endl;
    cout << "Jack Spottiswood, May 11th";
    return 0;
}

// Functions

void copyTheme(int theme, string words[]) {
    if (theme == 1) {
        for (int i = 0; i < maxItems; ++i) {
            words[i] = theme1Words[i];  // Copy words from theme1Words into words
        }
    }
    else if (theme == 2) {
        for (int i = 0; i < maxItems; ++i) {
            words[i] = theme2Words[i];  // Copy words from theme2Words into words
        }
    }
    else {
        for (int i = 0; i < maxItems; ++i) {
            words[i] = theme3Words[i];  // Copy words from theme3Words into words
        }
    }
}

void shuffleArray(string arr[], int size) {
    for (int i = 0; i < size; ++i) {
        int j = rand() % size;
        string temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void duplicateWords(string source[], string dest[], int count) {
    for (int i = 0; i < count; ++i) {
        dest[i] = source[i];
        dest[i + count] = source[i];
    }
}

void fillAnswerGrid(string source[], string grid[][8], int size) {
    int idx = 0;
    for (int i = 0; i < size && idx < size * size; ++i) {
        for (int j = 0; j < size && idx < size * size; ++j) {
            grid[i][j] = source[idx++];
        }
    }
}

void fillDisplayGrid(string grid[][8], int size, string face) {
    for (int i = 0; i < size; ++i)
        for (int j = 0; j < size; ++j)
            grid[i][j] = face;
}

void showGrid(string grid[][8], int size) {
    cout << endl<< "   ";
    for (int j = 0; j < size; ++j)
        cout << j + 1 << "       ";
    cout << endl;

    for (int i = 0; i < size; ++i) {
        cout << char('A' + i) << "  ";
        for (int j = 0; j < size; ++j)
            cout << grid[i][j] << "   ";
        cout << endl;
    }
}

void getCoords(int& row, int& col, int size) {
    string input;
    cin >> input;
    row = input[0] - 'A'; // how far away a letter is from A
    col = input[1] - '1'; // How far away a letter is from 1
    while (row < 0 || row >= size || col < 0 || col >= size) {
        cout << "Invalid. Try again (e.g., B3): ";
        cin >> input;
        row =input[0] - 'A'; 
        col = input[1] - '1'; 
    }
}

void wait(int seconds) {
    this_thread::sleep_for(chrono::seconds(seconds));
}
