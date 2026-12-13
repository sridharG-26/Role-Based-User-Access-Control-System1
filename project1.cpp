#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class User {
public:
    int id;
    string name, username, password, role;

    User(int i, string n, string u, string p, string r)
        : id(i), name(n), username(u), password(p), role(r) {}

    void display() const {
        cout << id << "\t" << name << "\t"
             << username << "\t" << role << endl;
    }
};

class AccessSystem {
    vector<User> users;

public:
    AccessSystem() {
        loadUsers();

        if (users.empty()) {
            users.push_back(User(1, "System Admin", "admin",
                                 "admin123", "Admin"));

            users.push_back(User(2, "Team Manager", "manager",
                                 "man123", "Manager"));

            users.push_back(User(3, "Demo Employee", "employee",
                                 "emp123", "Employee"));

            saveUsers();
        }
    }

    void loadUsers() {
        ifstream fin("users.txt");

        int id;
        string name, username, password, role;

        while (fin >> id >> name >> username >> password >> role)
            users.push_back(User(id, name, username, password, role));

        fin.close();
    }

    void saveUsers() {
        ofstream fout("users.txt");

        for (const User &u : users)
            fout << u.id << " " << u.name << " "
                 << u.username << " " << u.password
                 << " " << u.role << endl;

        fout.close();
    }

    int login(string username, string password) {
        for (int i = 0; i < (int)users.size(); i++) {
            if (users[i].username == username &&
                users[i].password == password)
                return i;
        }

        return -1;
    }

    void viewAllUsers() const {
        cout << "\nID\tName\tUsername\tRole\n";

        for (const User &u : users)
            u.display();
    }

    void addUser() {
        int id = users.empty() ? 1 : users.back().id + 1;

        string name, username, password, role;

        cout << "Name (one word): ";
        cin >> name;

        cout << "Username: ";
        cin >> username;

        cout << "Password: ";
        cin >> password;

        cout << "Role (Manager/Employee): ";
        cin >> role;

        if (role != "Manager" && role != "Employee") {
            cout << "Invalid role. User not added.\n";
            return;
        }

        users.push_back(User(id, name, username, password, role));

        saveUsers();

        cout << "User added successfully.\n";
    }

    void updateUser() {
        int id;

        cout << "Enter user ID to update: ";
        cin >> id;

        for (User &u : users) {
            if (u.id == id && u.role != "Admin") {
                cout << "Enter new name (one word): ";
                cin >> u.name;

                saveUsers();

                cout << "User updated successfully.\n";
                return;
            }
        }

        cout << "User not found or cannot update admin.\n";
    }

    void deleteUser() {
        int id;

        cout << "Enter user ID to delete: ";
        cin >> id;

        for (auto it = users.begin(); it != users.end(); ++it) {
            if (it->id == id && it->role != "Admin") {
                users.erase(it);

                saveUsers();

                cout << "User deleted successfully.\n";
                return;
            }
        }

        cout << "User not found or cannot delete admin.\n";
    }

    void run() {
        string username, password;

        cout << "===== ROLE-BASED USER ACCESS CONTROL =====\n";

        cout << "Username: ";
        cin >> username;

        cout << "Password: ";
        cin >> password;

        int index = login(username, password);

        if (index == -1) {
            cout << "Invalid login. Access denied.\n";
            return;
        }

        string role = users[index].role;

        cout << "\nWelcome " << users[index].name
             << " (" << role << ")!\n";

        int choice;

        do {
            if (role == "Admin") {
                cout << "\n1.View Users  2.Add User  3.Update User"
                     << "  4.Delete User  5.Logout\n";
            }
            else if (role == "Manager") {
                cout << "\n1.View Users  2.Logout\n";
            }
            else {
                cout << "\n1.View My Details  2.Logout\n";
            }

            cout << "Enter choice: ";
            cin >> choice;

            if (role == "Admin") {
                switch (choice) {
                    case 1:
                        viewAllUsers();
                        break;

                    case 2:
                        addUser();
                        break;

                    case 3:
                        updateUser();
                        break;

                    case 4:
                        deleteUser();
                        break;

                    case 5:
                        cout << "Logged out.\n";
                        break;

                    default:
                        cout << "Invalid choice.\n";
                }
            }
            else if (role == "Manager") {
                if (choice == 1)
                    viewAllUsers();

                else if (choice == 2)
                    cout << "Logged out.\n";

                else
                    cout << "Access denied / invalid choice.\n";
            }
            else {
                if (choice == 1)
                    users[index].display();

                else if (choice == 2)
                    cout << "Logged out.\n";

                else
                    cout << "Access denied / invalid choice.\n";
            }

        } while ((role == "Admin" && choice != 5) ||
                 (role != "Admin" && choice != 2));
    }
};

int main() {
    AccessSystem system;

    system.run();

    return 0;
}
