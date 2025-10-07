#include<iostream>
#include<fstream>
#include<vector>
#include<algorithm>
#include<unordered_map>
using namespace std;

class User{
    public:
    int bankId;
    string userName;
    string password;
    int AccountNo;
    float balance;
    vector<float> history;

    User(){
        userName = "";
        password = "";
    }
};


class Bank{
    private:
    string adminName = "bank_admin";
    string adminPasskey = hashPassword("admin@123");

    public:
    unordered_map<int,User> accountLogs;
    unordered_map<string,int> users;
    
    int idStart = 1;
    string toLowerCase(string s){
        for(auto &ch: s){
            ch = tolower(ch);
        }
        return s;
    }

    string hashPassword(string s){
        unsigned long hash = 5381;
        for(char ch : s){
            hash = ((hash<<5) + hash) + ch;
        }
        return to_string(hash);
    }

    void accountCreation(string x,string y){
        User new_user;
        new_user.userName = x;
        new_user.password = hashPassword(y);

        if(users.find(toLowerCase(x))==users.end()){
            int uniqueId = idStart++;
            new_user.bankId = uniqueId;
            long long num = 1000000000;
            new_user.AccountNo = num + uniqueId;
            new_user.balance = 0.00;
            users[toLowerCase(x)] = uniqueId;
            accountLogs[uniqueId] = new_user;

            cout<<x<<" has successfully created account."<<" bankId: "<<uniqueId<<endl;
        }else{
            cout<<"User exists"<<endl;
        }
    }

    bool adminLogin(string name,string passkey){
        if(toLowerCase(adminName) == toLowerCase(name) && adminPasskey == hashPassword(passkey)){
            cout<<"Login successfully "<<name<<endl;
            return true;
        }else{
            cout<<"Incorrect admin creditional"<<endl;
            return false;
        }
    }

    void viewAllUsers() {
        for(auto &pair : accountLogs){
            User &u = pair.second;
            cout << "BankId: " << u.bankId 
                << " Name: " << u.userName 
                << " AccountNo: " << u.AccountNo 
                << " Balance: " << u.balance << endl;
        }
    }

    void deleteUser(int id) {
        if(accountLogs.find(id) != accountLogs.end()){
            string name = accountLogs[id].userName;
            accountLogs.erase(id);
            users.erase(toLowerCase(name));
            cout << "User " << name << " deleted successfully." << endl;
        } else {
            cout << "User does not exist." << endl;
        }
    }

    void checkUserBalance(int id) {
        if(accountLogs.find(id) != accountLogs.end()){
            User &u = accountLogs[id];
            cout << "User: " << u.userName << " | Balance: " << u.balance << endl;
        } else {
            cout << "User does not exist." << endl;
        }
    }


    bool login(string name,string passkey){
        if(users.find(toLowerCase(name))!=users.end()){
            int userId = users[toLowerCase(name)];
            User existUser = accountLogs[userId];

            if(existUser.password == hashPassword(passkey)){
                cout<<"Login successfully "<<existUser.userName<<endl;
                return true;
            }else{
                cout<<"Incorrect password"<<endl;
            }
        }else{
            cout<<"Username or Password is wrong"<<endl;
        }
        return false;
    }

    void depoistAmount(int id,float amount){
        if(accountLogs.find(id)!=accountLogs.end()){
            accountLogs[id].balance = accountLogs[id].balance + amount;
            accountLogs[id].history.push_back(amount);
            cout<<accountLogs[id].AccountNo<<" has credited "<<amount<<endl;
        }else{
            cout<<"Account doesnt exist"<<endl;
        }
    }

    void withdrawAmount(int id, float amount){
        if(accountLogs.find(id)!=accountLogs.end()){
            if(accountLogs[id].balance < amount){
                cout<<"your account has insufficient balance"<<endl;
            }
            else{
                accountLogs[id].balance = accountLogs[id].balance - amount;
                accountLogs[id].history.push_back(amount);
                cout<<accountLogs[id].AccountNo<<" has debited "<<amount<<endl;
            }
        }else{
            cout<<"Account doesnt exist"<<endl;
        }
    }

    void transferAmount(int id1,int toId2,float amount){
        if(accountLogs.find(id1)!=accountLogs.end()){
            if(accountLogs[id1].balance < amount){
                cout<<"your account has insufficient balance"<<endl;
            }
            else{
                accountLogs[id1].balance = accountLogs[id1].balance - amount;
                accountLogs[id1].history.push_back(amount);
            }

            if(accountLogs.find(toId2)!=accountLogs.end()){
                accountLogs[toId2].balance = accountLogs[toId2].balance + amount;
                accountLogs[toId2].history.push_back(amount);
            }

            cout<<accountLogs[id1].AccountNo<<" has transfered amount to "<<accountLogs[toId2].AccountNo<<"successfully"<<endl;

        }else{
            cout<<"Account doesnt exist"<<endl;
        }
    }

    void displayUserInfo(int id){
        if(accountLogs.find(id)!=accountLogs.end()){
            cout<<"BankId: "<<accountLogs[id].bankId<<endl;
            cout<<"UserName: "<<accountLogs[id].userName<<endl;
            cout<<"Account_No: "<<accountLogs[id].AccountNo<<endl;
            cout<<"Password: "<<accountLogs[id].password<<endl;
            cout<<endl;
        }else{
            cout<<"user doesnt exist"<<endl;
        }
    }

    void displayBalance(int id){
        if(accountLogs.find(id)!=accountLogs.end()){
            cout<<"UserName: "<<accountLogs[id].userName<<endl;
            cout<<"Account_No: "<<accountLogs[id].AccountNo<<endl;
            cout<<"Balance: "<<accountLogs[id].balance<<endl;
            cout<<"Transcation Logs: ";
            for(int i=max(0,(int)accountLogs[id].history.size()-5);i<accountLogs[id].history.size();i++){
                cout<<accountLogs[id].history[i]<<" ";
            }cout<<endl;
            cout<<endl;
        }else{
            cout<<"user doesnt exist"<<endl;
        }
    }

    void saveData(){
        ofstream file("banks.txt");
        for(auto ele: accountLogs){
            User obj = ele.second;
            file<<"bookId: "<<obj.bankId<<endl;
            file<<"title: "<<obj.userName<<endl;
            file<<"author: "<<obj.AccountNo<<endl;
            file<<"available: "<<obj.balance<<endl;
            for(int k=0;k<obj.history.size();k++){
                file<<obj.history[k]<<" ";
            }file<<endl;

            file<<endl;
        }
        file.close();
    }

    void loadData(){
        ifstream file("bank.txt");
        User obj;
        while(file >> obj.bankId >> obj.userName >> obj.password >> obj.AccountNo >> obj.balance) {
            accountLogs[obj.bankId] = obj;
            users[toLowerCase(obj.userName)] = obj.bankId;
            idStart = max(idStart, obj.bankId + 1);
        }
        file.close();
    }
};
int main(){
    Bank bank;
    bank.accountCreation("Rahul","rahul@123");
    bank.accountCreation("Ram","ram@123");
    //bank.displayUserInfo(1);
    // bank.displayUserInfo(2);
    if(bank.login("Rahul","rahul@123")){
        bank.displayUserInfo(1);
    }
    if(bank.login("Ram","ram@123")){
        bank.displayUserInfo(2);
    }
}