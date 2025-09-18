#include <iostream>
#include <queue>
#include <vector>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
using namespace std;

struct FriendNode {
    string friend_name;
    FriendNode* next;
};

struct user {
    string user_name;
    FriendNode* friend_list;
    user* next;
};

user* head = NULL;
user* tail = NULL;

user* findUser(string username) {
    user* temp = head;
    while (temp != NULL) {
        if (temp->user_name == username) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void addUser(string username) {
    if (findUser(username)) {
        return;
    }

    user* newUser = new user; 
    newUser->user_name = username;
    newUser->friend_list = NULL;
    newUser->next = NULL;

    if (head == NULL) {
        head = tail = newUser;
    } else {
        tail->next = newUser;
        tail = newUser;
    }
}

void addFriendship(string u1, string u2,bool silent = false) {
    if (u1 == u2) {
        cout << "A user cannot befriend themselves.\n";
        return;
    }

    user* user1 = findUser(u1);
    user* user2 = findUser(u2);

    if (!user1 || !user2) {
        cout << " users do not exist.\n";
        return;
    }

    FriendNode* temp = user1->friend_list;
    while (temp) {
        if (temp->friend_name == u2) return;
        temp = temp->next;
    }
    user1->friend_list = new FriendNode{u2, user1->friend_list};

    temp = user2->friend_list;
    while (temp) {
        if (temp->friend_name == u1) return;
        temp = temp->next;
    }
    user2->friend_list = new FriendNode{u1, user2->friend_list};
  
    if(!silent)
    cout << "Friendship successfully added between " << u1 << " and " << u2 << ".\n";
}

void showAllUsers() {
    user* temp = head;
    if (!temp) {
        cout << "No users available.\n";
        return;
    }
    while (temp) {
        cout << " > " << temp->user_name << endl;
        temp = temp->next;
    }
}

void showFriends(string username) {
    user* u = findUser(username);
    if (!u) {
        cout << "User not found.\n";
        return;
    }

    FriendNode* f = u->friend_list;
    if (!f) {
        cout << "No friends found.\n";
        return;
    }

    while (f) {
        cout << " > " << f->friend_name << endl;
        f = f->next;
    }
}

void mutualFriends(string u1, string u2) {
    user* user1 = findUser(u1);
    user* user2 = findUser(u2);

    if (!user1 || !user2) {
        cout << "User not found.\n";
        return;
    }

    unordered_set<string> u1Friends;
    FriendNode* f1 = user1->friend_list;
    while (f1) {
        u1Friends.insert(f1->friend_name);
        f1 = f1->next;
    }

    FriendNode* f2 = user2->friend_list;
    bool found = false;
    cout << "Mutual Friends:\n";
    while (f2) {
        if (u1Friends.count(f2->friend_name)) {
            cout << " > " << f2->friend_name << endl;
            found = true;
        }
        f2 = f2->next;
    }

    if (!found) {
        cout << "No mutual friends.\n";
    }
}

vector<string> BFSshortestPath(string start, string end) {
    unordered_map<string, string> parent;
    unordered_set<string> visited;
    queue<string> q;

    q.push(start);
    visited.insert(start);
    parent[start] = "";

    while (!q.empty()) {
        string current = q.front();
        q.pop();

        if (current == end) 
		break;

        user* currUser = findUser(current);
        FriendNode* f = currUser->friend_list;
        while (f) {
            if (!visited.count(f->friend_name)) {
                visited.insert(f->friend_name);
                parent[f->friend_name] = current;
                q.push(f->friend_name);
            }
            f = f->next;
        }
    }

    vector<string> path;
    if (!parent.count(end)) return path;

    for (string v = end; !v.empty(); v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());
    return path;
}

void saveToFile(string filename) {
	
    ofstream file(filename);
    if (!file) {
        cout << "Failed to open file.\n";
        return;
    }

    user* temp = head;
    while (temp) {
        file << temp->user_name << ":";
        FriendNode* f = temp->friend_list;
        bool first = true;
        while (f) {
            if (!first) file << ",";
            file << f->friend_name;
            first = false;
            f = f->next;
        }
        file << "\n";
        temp = temp->next;
    }

    file.close();
    cout << "Data saved to " << filename << ".\n";
}

void loadFromFile(string filename) {
	
    ifstream file(filename);
    if (!file) {
        cout << "File not found.\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        size_t colon = line.find(':');
        if (colon == string::npos) continue;

        string user = line.substr(0, colon);
        addUser(user);

        string friendsStr = line.substr(colon + 1);
        
        stringstream ss(friendsStr);
        string fname;
        while (getline(ss, fname, ',')) {
            if (!fname.empty()) {
                addUser(fname);
                addFriendship(user, fname,true);
            }
        }
    }

    file.close();
    cout << "Data loaded from " << filename << ".\n";
}

int main() {
    loadFromFile("network.txt");  

    int choice;
    string u1, u2;

    while (true) {
        cout << "\n====== Social Network Analyzer ======\n";
        cout << "1. Add User\n";
        cout << "2. Add Friendship\n";
        cout << "3. Show All Users\n";
        cout << "4. Show Friend List\n";
        cout << "5. Mutual Friends\n";
        cout << "6. Find Shortest Path\n";
        cout << "7. Load from File\n";
        cout << "8. Save to File\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Username: ";
                cin >> u1;
                addUser(u1);
                cout << "User added successfully...\n";
                break;

            case 2:
                cout << "Enter First User: ";
                cin >> u1;
                cout << "Enter Second User: ";
                cin >> u2;
                addFriendship(u1, u2);
                break;

            case 3:
                showAllUsers();
                break;

            case 4:
                cout << "Enter Username: ";
                cin >> u1;
                showFriends(u1);
                break;

            case 5:
                cout << "Enter First User: ";
                cin >> u1;
                cout << "Enter Second User: ";
                cin >> u2;
                mutualFriends(u1, u2);
                break;

            case 6: {
                cout << "Enter Start User: ";
                cin >> u1;
                cout << "Enter End User: ";
                cin >> u2;
                vector<string> path = BFSshortestPath(u1, u2);
                if (!path.empty()) {
                    cout << "Shortest Path: ";
                    for (int i = 0; i < path.size(); ++i) {
                        cout << path[i];
                        if (i < path.size() - 1)
						 cout << " -> ";
                    }
                    cout << endl;
                } else {
                    cout << "No path found between " << u1 << " and " << u2 << ".\n";
                }
                break;
            }

            case 7:
                loadFromFile("network.txt");
                break;

            case 8:
                saveToFile("network.txt");
                break;

            case 9:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice.\n";
        }
    }

    return 0;
}
