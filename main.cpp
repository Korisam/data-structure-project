#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;

// ======================= Linked List for Posts =======================
struct Post {
    string text;
    Post* next;
    Post(string t) : text(t), next(nullptr) {}
};

// ======================= User Class =======================
class User {
public:
    int id;
    string name;
    Post* postsHead; // Linked List
    vector<int> friends; // adjacency list index

    User() {
        id = -1;
        name = "";
        postsHead = nullptr;
    }

    User(int _id, string _name) {
        id = _id;
        name = _name;
        postsHead = nullptr;
    }

    void addPost(string text) {
        Post* newPost = new Post(text);
        newPost->next = postsHead;
        postsHead = newPost;
    }

    void showPosts() {
        cout << "پست‌های " << name << ":\n";
        Post* cur = postsHead;
        while (cur) {
            cout << "- " << cur->text << endl;
            cur = cur->next;
        }
    }
};

// ======================= Queue for Friend Requests =======================
struct FriendRequest {
    int from;
    int to;
};

queue<FriendRequest> requestQueue;

// ======================= Graph for Friendships =======================
class Graph {
public:
    vector<vector<int>> adj;

    Graph(int n) {
        adj.resize(n);
    }

    void addFriendship(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void showMutualFriends(int u, int v) {
        cout << "دوستان مشترک:\n";
        for (int f1 : adj[u]) {
            for (int f2 : adj[v]) {
                if (f1 == f2)
                    cout << "- کاربر " << f1 << endl;
            }
        }
    }
};

// ======================= BST for Searching Users =======================
struct Node {
    User* user;
    Node* left;
    Node* right;

    Node(User* u) : user(u), left(nullptr), right(nullptr) {}
};

class BST {
public:
    Node* root = nullptr;

    Node* insert(Node* node, User* user) {
        if (!node) return new Node(user);
        if (user->name < node->user->name)
            node->left = insert(node->left, user);
        else
            node->right = insert(node->right, user);
        return node;
    }

    void insertUser(User* user) {
        root = insert(root, user);
    }

    User* search(Node* node, string name) {
        if (!node) return nullptr;
        if (node->user->name == name) return node->user;
        if (name < node->user->name)
            return search(node->left, name);
        return search(node->right, name);
    }

    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->user->name << endl;
        inorder(node->right);
    }
};

// ======================= MAIN =======================
int main() {
    const int MAX_USERS = 100;
    User users[MAX_USERS];
    int userCount = 0;

    Graph graph(MAX_USERS);
    BST bst;

    while (true) {
        cout << "\n=== Mini Social Network ===\n";
        cout << "1. ثبت‌نام کاربر\n";
        cout << "2. ارسال درخواست دوستی\n";
        cout << "3. بررسی درخواست‌های دوستی\n";
        cout << "4. ارسال پست\n";
        cout << "5. نمایش پست‌ها\n";
        cout << "6. نمایش دوستان مشترک\n";
        cout << "7. جستجو کاربر (BST)\n";
        cout << "8. نمایش کاربران مرتب‌شده\n";
        cout << "0. خروج\n";

        int choice;
        cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            string name;
            cout << "نام: ";
            cin >> name;
            users[userCount] = User(userCount, name);
            bst.insertUser(&users[userCount]);
            cout << "کاربر ثبت شد. ID = " << userCount << endl;
            userCount++;
        }

        else if (choice == 2) {
            int from, to;
            cout << "از ID: ";
            cin >> from;
            cout << "به ID: ";
            cin >> to;
            requestQueue.push({from, to});
            cout << "درخواست ارسال شد.\n";
        }

        else if (choice == 3) {
            if (requestQueue.empty()) {
                cout << "درخواستی وجود ندارد.\n";
            } else {
                auto req = requestQueue.front();
                requestQueue.pop();
                cout << "درخواست از " << req.from << " به " << req.to << endl;
                cout << "قبول؟ (1/0): ";
                int ok;
                cin >> ok;
                if (ok) {
                    graph.addFriendship(req.from, req.to);
                    cout << "دوستی ثبت شد.\n";
                }
            }
        }

        else if (choice == 4) {
            int id;
            string text;
            cout << "ID: ";
            cin >> id;
            cout << "متن پست: ";
            cin.ignore();
            getline(cin, text);
            users[id].addPost(text);
        }

        else if (choice == 5) {
            int id;
            cout << "ID: ";
            cin >> id;
            users[id].showPosts();
        }

        else if (choice == 6) {
            int u, v;
            cout << "ID اول: ";
            cin >> u;
            cout << "ID دوم: ";
            cin >> v;
            graph.showMutualFriends(u, v);
        }

        else if (choice == 7) {
            string name;
            cout << "نام: ";
            cin >> name;
            User* u = bst.search(bst.root, name);
            if (u) cout << "پیدا شد! ID = " << u->id << endl;
            else cout << "کاربر یافت نشد.\n";
        }

        else if (choice == 8) {
            cout << "لیست کاربران مرتب‌شده:\n";
            bst.inorder(bst.root);
        }
    }

    return 0;
}
