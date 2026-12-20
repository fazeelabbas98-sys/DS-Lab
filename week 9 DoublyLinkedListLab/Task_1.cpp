#include "Playlist.h"

int main() {
    Playlist playlist;
    int choice;

    do {
        cout << "\n1. Add Song\n";
        cout << "2. Delete Song by Name\n";
        cout << "3. Play Next\n";
        cout << "4. Play Previous\n";
        cout << "5. Reverse Playlist\n";
        cout << "6. Display Playlist\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int id;
            string name;
            float duration;

            cout << "Enter Song ID: ";
            cin >> id;
            cin.ignore();

            cout << "Enter Song Name: ";
            getline(cin, name);

            cout << "Enter Duration in minutes: ";
            cin >> duration;

            playlist.addSong(id, name, duration);
            cout << "Song added successfully." << endl;
        } else if (choice == 2) {
            string name;
            cin.ignore();

            cout << "Enter Song Name to delete: ";
            getline(cin, name);

            if (playlist.deleteSong(name)) {
                cout << "Song deleted successfully." << endl;
            } else {
                cout << "Song not found." << endl;
            }
        } else if (choice == 3) {
            playlist.playNext();
        } else if (choice == 4) {
            playlist.playPrevious();
        } else if (choice == 5) {
            playlist.reversePlaylist();
            cout << "Playlist reversed." << endl;
        } else if (choice == 6) {
            playlist.displayPlaylist();
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 0);

    return 0;
}
