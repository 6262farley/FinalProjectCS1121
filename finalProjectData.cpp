#include <iostream>
#include<string>
#include<vector>
#include<queue>
using namespace std;
template<typename T>
class quest{
    public:
        string name;
        int level;
        quest(int l){
            level = l;
            string name;
            cout << "What would you like to name this quest?" << endl;
            cin >> name;
        }
};
struct item{
    public:
        string name;
        int number;
        item* left;
        item* right;
       
};
item* searchItem(item* root, int num){
    // Base Cases: root is null or key is present at root
    if (root == nullptr || root->number == num) {
        return root;
    }
    if (root->number < num) {
        return searchItem(root->right, num);
    }
    return searchItem(root->left, num);
}
item* createItem(string name, int num){
    item* newItem = new item();
    newItem -> name = name;
    newItem -> number = num;
    cout << "This item's name is " << newItem -> name << " and its number is " << newItem -> number << endl;
    return newItem;
}
item* insertItem(item* root){
    string name;
    int num;
    cout << "What item would you like to insert" << endl;
    cin >> name;
    cout << "What number would you like to classify it as or what number does it have in the manual?" << endl;
    cin >> num;
    if (root == nullptr){
        return createItem(name, num);
    } 
    if (num < root -> number){
        root -> left = insertItem(root -> left);
    }
    if (num > root -> number){
        root -> right = insertItem(root -> right);
    }
    if (num == root -> number){
        cout << "This number already belongs to another item" << endl;
        return nullptr;
    }
    return root;
}
item* minValueItem(item* root)
{
    item* current = root;
    // loop down to find the leftmost leaf
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}
item* deleteItem(item* root, int num){
    if (root == nullptr)
        return root;




    if (num < root->number) {
        root->left = deleteItem(root->left, num);
    } else if (num > root->number) {
        root->right = deleteItem(root->right, num);
    } else {
        if (root->left == nullptr) {
            item* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            item* temp = root->left;
            delete root;
            return temp;
        }
        item* temp = minValueItem(root->right);
        root->number = temp->number;
        root -> name = temp -> name;
        root->right = deleteItem(root->right, temp->number);
    }
    return root;
}
void itemStorage(item* root)
{
    if (root != nullptr) {
        itemStorage(root->left);
        cout << root->name << " ";
        cout << root -> number << endl;
        itemStorage(root->right);
    }
}
struct Comp {
    bool operator()(const pair<int, string>& a, const pair<int, string>& b) const {
        if (a.first != b.first)
            return a.first < b.first; // higher number = higher priority
        return a.second < b.second;   // alphabetical tie-breaker
    }
};
Comp comp;
priority_queue<pair<int, string>, vector<pair<int, string>>, decltype(comp)> questDone(priority_queue<pair<int, string>, vector<pair<int, string>>, decltype(comp)> pq, string n){
    priority_queue<pair<int, string>, vector<pair<int, string>>,decltype(comp) > newpq(comp);
    while (!pq.empty()){
        auto[priority, name] = pq.top();
        if (name != n){
            newpq.push(pq.top());
            pq.pop();
        } else {
            pq.pop();
        }
    }
    return newpq;
}
priority_queue<pair<int, string>, vector<pair<int, string>>, decltype(comp)> questPrint(priority_queue<pair<int, string>, vector<pair<int, string>>, decltype(comp)> pq){
    priority_queue<pair<int, string>, vector<pair<int, string>>,decltype(comp) > newpq(comp);
    while (!pq.empty()){
        auto[priority, name] = pq.top();
        cout << name << " " << priority << endl;
        newpq.push(pq.top());
        pq.pop();
    }
    return newpq;
}
int main() {
    int input = 1;
    item* root = nullptr;
    priority_queue<pair<int, string>, vector<pair<int, string>>,decltype(comp) > questList(comp);
    cout << "Hello! I am the RPG Manager!" << endl;
    while (input != 0){
        cout << "Press 1 to insert a quest" << endl;
        cout << "Press 2 to mark a quest completed" << endl;
        cout << "Press 3 to insert an item" << endl;
        cout << "Press 4 to delete an item" << endl;
        cout << "Press 5 to see your item storage" << endl;
        cout << "Press 6 to see your quest list" << endl;
        cout << "Press 0 to exit" << endl;
        cin >> input;
        if (input == 1){
            int priority;
            string name;
            cout << "What is the name of your quest? No spaces please" << endl;
            cin >> name;
            cout << "What priority would you say it has from 1-6?" << endl;
            cin >> priority;
            questList.push({priority, name});
            cout << "The name of this quest is " << name << " and it's priority is " << priority << endl;
        } 
        if (input == 2){
            string name;
            cout << "What quest did you complete?" << endl;
            cin >> name;
            questList = questDone(questList, name);
            cout << "Quest removed" << endl;
        }
        if (input == 3){
            root = insertItem(root);
        }
        if (input == 4){
            int classification;
            cout << "What is the number of the item you would like to delete? Insert 0 to delete nothing" << endl;
            cin >> classification;
            if (classification == 0){
                
            } else {
                root = deleteItem(root, classification);
            }
        }
        if (input == 5){
            itemStorage(root);
        }
        if (input == 6){
            questList = questPrint(questList);
        }
        
        
    }
    return 0;
}
