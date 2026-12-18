// File Manager
// Provides a small menu for browsing files and launching common applications.
/* Header files:
   <iostream> - input/output
   <fstream> - file streams
   <string> - strings
   <cstdlib> - system
   <filesystem> - filesystem operations
   <vector> - file list storage
*/
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <filesystem>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

string shellQuote(const string& text) {
    string quoted = "'";
    for (char ch : text) {
        if (ch == '\'') {
            quoted += "'\\''";
        } else {
            quoted += ch;
        }
    }
    return quoted + "'";
}

void tree(const string& directory) {
    //code to display directory tree
    string command = "tree " + shellQuote(directory);
    system(command.c_str());
}

string chooseFile() {
    vector<fs::path> files;
    for (const auto& entry : fs::directory_iterator(".")) {
        if (entry.is_regular_file()) {
            files.push_back(entry.path());
        }
    }

    if (files.empty()) {
        cout << "No files found.\n";
        return "";
    }

    cout << "Choose a file:\n";
    for (size_t i = 0; i < files.size(); ++i) {
        cout << i + 1 << ". " << files[i].filename().string() << '\n';
    }

    size_t choice;
    cout << "Enter file number: ";
    cin >> choice;
    if (cin.fail() || choice < 1 || choice > files.size()) {
        cin.clear();
        cout << "Invalid choice.\n";
        return "";
    }
    return files[choice - 1].string();
}

int main() {
    int choice;
    while (true) {
        cout << "File manager\n";
        cout << "1. Display directory tree\n";
        cout << "2. View a file with cat\n";
        cout << "3. Edit a file with vim\n";
        cout << "4. Exit\n";
        cout << "5. Open a file with default application\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            cout << "Invalid choice.\n";
            return 0;
        }

        switch (choice) {
            case 1:
                tree(".");
                break;
            case 2: {
                cout << "Chose a file to view with cat.\n";
                string file = chooseFile();
                if (!file.empty()) {
                    system(("cat " + shellQuote(file)).c_str());
                }
                break;
            }
            case 3: {
                cout << "Chose a file to edit with vim.\n";
                string file = chooseFile();
                if (!file.empty()) {
                    system(("vim " + shellQuote(file)).c_str());
                }
                break;
            }
            case 4:
                cout << "Exiting.\n";
                return 0;
            case 5: {
                cout << "Chose a file to open with default application.\n";
                string file = chooseFile();
                if (!file.empty()) {
                    system(("xdg-open " + shellQuote(file)).c_str());
                }
                break;
            }
            default:
                cout << "Invalid choice.\n";
                break;
        }
    }
    return 0;
}