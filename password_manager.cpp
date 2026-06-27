#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

//function to display messages
void displayMessage(const string& msg) {
    cout << msg << endl;
}

// save a password
void SavePassword(const string& site, const string& password) {
    ofstream file("passwords.txt", ios::app);  // consistent filename
    if (file.is_open()) {
        file << site << " " << password << "\n";
        file.close();
        displayMessage("Password saved successfully.");
    } else {
        displayMessage("Error: Unable to open file.");
    }
}

// view or load saved passwords
void LoadPasswords() {
    ifstream file("passwords.txt");
    if (file.is_open()) {
        string site, password;
        displayMessage("\n---- Saved Passwords ----");
        while (file >> site >> password) {
            cout << "Site: " << site << " | Password: " << password << endl;
        }
        file.close();
    } else {
        displayMessage("No passwords saved yet.");
    }
}

void deletePassword() {
    string targetSite;
    displayMessage("Enter site name to delete: ");
    getline(cin, targetSite);

    ifstream inFile("passwords.txt");
    ofstream tempFile("temp.txt");

    bool found = false;
    if (inFile.is_open() && tempFile.is_open()) {
        string site, password;
        while (inFile >> site >> password) {
            if (site != targetSite) {
                tempFile << site << " " << password << "\n";
            } else {
                found = true;
            }
        }
        inFile.close();
        tempFile.close();

        remove("passwords.txt");
        rename("temp.txt", "passwords.txt");

        if (found) {
            displayMessage("Password deleted successfully.");
        } else {
            displayMessage("Site not found.");
        }
    } else {
        displayMessage("Error: Unable to open file.");
    }
}


//function for messages in the menu
void displayMenu() {
    cout << "\n ---- Password Manager 1.0 ---- \n";
    cout << "1 - Add new password\n";
    cout << "2 - View saved passwords\n";
    cout << "3 - Delete a password\n";
    cout << "4 - Exit\n";
    cout << "Choose an option: ";
}

int main() {
    int choice = 0;
    string site, password;

    do {
        displayMenu();

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            displayMessage("Invalid input. Please enter a number.");
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                displayMessage("\nEnter site name: ");
                getline(cin, site);

                displayMessage("Enter password: ");
                getline(cin, password);

                SavePassword(site, password);
                cout << endl;
                break;

            case 2:
                LoadPasswords();
                cout << endl;
                break;

            case 3:
                deletePassword();
                cout << endl;
                break;

            case 4:
                displayMessage("Goodbye!");
                break;

            default:
                displayMessage("Invalid input. Please enter 1-4.");
                break;
        }

    } while (choice != 4);

    return 0;
}
