#include <iostream>
#include <string>
using namespace std;

class User 
{
public:
    string username;
    string password;
    int role; 
    User* next;

    User(string u, string p, int r) : username(u), password(p), role(r), next(nullptr) {}
};

class UserTable 
{
public:
    User* head;

    UserTable() : head(nullptr) {}

    void addUser(string username, string password, int role) 
    {
        User* newUser = new User(username, password, role);
        newUser->next = head;
        head = newUser;
    }

    bool verifyUser(string username, string password)
    {
        User* current = head;
        while (current) 
        {
            if (current->username == username && current->password == password) 
            {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void listUsers()
    {
        User* current = head;
        while (current)
        {
            cout << "Username: " << current->username << ", Role: " << (current->role == 1 ? "Admin" : "User") << endl;
            current = current->next;
        }
    }
};

int main()
{
    UserTable table;
    table.addUser("admin", "admin123", 1);
    table.addUser("moeen", "pass123", 0);

    cout << "Login Test: " << (table.verifyUser("admin", "admin123") ? "Success" : "Failed") << endl;
    table.listUsers();

    return 0;
}
