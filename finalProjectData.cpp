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
template<typename T>
class questList{
    public:
        priority_queue<int> questNumList;
        vector<string> questNameList;
        questList(priority_queue<int> qnl, vector<string> qnal){
            questNumList = qnl;
            questNameList = qnal;
        }
        void push(quest<int> q){
            questNumList.push(q.level);
            vector<int> numvector = questNumList;
            for (int i = 0; i < numvector.size(); i++){
                if (numvector[i] == q.level){
                    questNameList[i] = q.name;
                }
            }
            
        }
};
class item{
    public:
        string name;
        int number;
        item* left;
        item* right;
        item(string name, int num){
            name = name;
            number = num;
            left = nullptr;
            right = nullptr;
        }
        
};
/*class itemTree{
    private:
        item* root;
    public:
        item* findItem{
            
        }
};*/
int main() {
    // Write C++ code here
    quest<int> quest1(2);
    priority_queue<int> qnl;
    vector<string> qnal;
    questList<quest<int>> list(qnl, qnal);
    list.push(quest1);
    return 0;
}
