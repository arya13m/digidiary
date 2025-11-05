#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <stack>
#include <string>
#include <ctime>
using namespace std;

//--------------------------- STRUCT FOR NOTE ---------------------------
struct Note {
    string title;
    string content;
    string dateTime;
};

//--------------------------- GLOBAL DATA STRUCTURES --------------------
vector<Note> notes;
map<string, int> noteIndex;        // title -> index in notes
stack<string> undoStack, redoStack;

//--------------------------- GET CURRENT TIME --------------------------
string getTime() {
    time_t now = time(0);
    string dt = ctime(&now);
    dt.pop_back(); // remove newline
    return dt;
}

//--------------------------- SAVE ALL NOTES TO FILE --------------------
void saveToFile() {
    ofstream fout("notes.txt");
    for (auto &n : notes) {
        fout << n.title << "|" << n.content << "|" << n.dateTime << "\n";
    }
    fout.close();
}

//--------------------------- LOAD NOTES FROM FILE ----------------------
void loadFromFile() {
    notes.clear();
    noteIndex.clear();

    ifstream fin("notes.txt");
    if (!fin) return; // file may not exist first time

    string line;
    while (getline(fin, line)) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        if (pos1 == string::npos || pos2 == string::npos) continue;

        Note n;
        n.title = line.substr(0, pos1);
        n.content = line.substr(pos1 + 1, pos2 - pos1 - 1);
        n.dateTime = line.substr(pos2 + 1);
        notes.push_back(n);
        noteIndex[n.title] = notes.size() - 1;
    }
    fin.close();
}

//--------------------------- ADD NOTE ----------------------------------
void addNote() {
    Note n;
    cin.ignore();
    cout << "Enter title: ";
    getline(cin, n.title);
    cout << "Enter content: ";
    getline(cin, n.content);
    n.dateTime = getTime();
    notes.push_back(n);
    noteIndex[n.title] = notes.size() - 1;
    cout << "Note added!\n";
}

//--------------------------- VIEW ALL NOTES ----------------------------
void viewNotes() {
    if (notes.empty()) {
        cout << "No notes available.\n";
        return;
    }
    cout << "\n--- All Notes ---\n";
    for (auto &n : notes) {
        cout << "\nTitle: " << n.title
             << "\nContent: " << n.content
             << "\nDate: " << n.dateTime << "\n";
    }
}

//--------------------------- SEARCH NOTE -------------------------------
void searchNote() {
    cin.ignore();
    string title;
    cout << "Enter title to search: ";
    getline(cin, title);

    if (noteIndex.find(title) != noteIndex.end()) {
        Note &n = notes[noteIndex[title]];
        cout << "\nFound Note:\nTitle: " << n.title
             << "\nContent: " << n.content
             << "\nDate: " << n.dateTime << "\n";
    } else {
        cout << "Note not found!\n";
    }
}

//--------------------------- EDIT NOTE ---------------------------------
void editNote() {
    cin.ignore();
    string title;
    cout << "Enter title to edit: ";
    getline(cin, title);

    if (noteIndex.find(title) == noteIndex.end()) {
        cout << "Note not found!\n";
        return;
    }

    Note &n = notes[noteIndex[title]];
    undoStack.push(n.content); // save old version
    redoStack = stack<string>(); // clear redo history

    cout << "Enter new content: ";
    getline(cin, n.content);
    n.dateTime = getTime();
    cout << "Note updated!\n";
}

//--------------------------- DELETE NOTE -------------------------------
void deleteNote() {
    cin.ignore();
    string title;
    cout << "Enter title to delete: ";
    getline(cin, title);

    if (noteIndex.find(title) == noteIndex.end()) {
        cout << "Note not found!\n";
        return;
    }

    int index = noteIndex[title];
    notes.erase(notes.begin() + index);
    noteIndex.erase(title);

    // rebuild index
    for (int i = 0; i < notes.size(); i++) noteIndex[notes[i].title] = i;

    cout << "Note deleted!\n";
}

//--------------------------- UNDO --------------------------------------
void undoLastEdit() {
    if (undoStack.empty()) {
        cout << "Nothing to undo!\n";
        return;
    }

    string prev = undoStack.top();
    undoStack.pop();
    redoStack.push(notes.back().content);
    notes.back().content = prev;
    cout << "Undo done.\n";
}

//--------------------------- REDO --------------------------------------
void redoLastEdit() {
    if (redoStack.empty()) {
        cout << "Nothing to redo!\n";
        return;
    }

    string redo = redoStack.top();
    redoStack.pop();
    undoStack.push(notes.back().content);
    notes.back().content = redo;
    cout << "Redo done.\n";
}

//--------------------------- MAIN MENU ---------------------------------
int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n==== DIGITAL DIARY ====\n";
        cout << "1. Add Note\n";
        cout << "2. View All Notes\n";
        cout << "3. Search Note\n";
        cout << "4. Edit Note\n";
        cout << "5. Delete Note\n";
        cout << "6. Undo\n";
        cout << "7. Redo\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addNote(); break;
            case 2: viewNotes(); break;
            case 3: searchNote(); break;
            case 4: editNote(); break;
            case 5: deleteNote(); break;
            case 6: undoLastEdit(); break;
            case 7: redoLastEdit(); break;
            case 8: saveToFile(); cout << "Notes saved. Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 8);

    return 0;
}
