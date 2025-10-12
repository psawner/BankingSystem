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
    int pin;
    float balance;
    vector<float> history;

    User(){
        userName = "";
        password = "";
        pin = 0;
    }
};


class Bank{
    private:
    string adminId = "admin437";
    string adminName = "bank_admin";
    string adminPasskey = hashPassword("admin@123");

    
    unordered_map<int,User> accountLogs;        // Storing info of users
    unordered_map<string,int> users;           // Login
    unordered_map<int,bool> loggedInUsers;    // session of users
    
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
    
    public:
    void accountCreation(string x,string y,int userPin){
        User new_user;
        new_user.userName = x;
        new_user.password = hashPassword(y);
        new_user.pin = userPin;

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
    
    string loggedInAdmin = "xyz";
    bool adminLogin(string name,string passkey){
        if(toLowerCase(adminName) == toLowerCase(name) && adminPasskey == hashPassword(passkey)){
            loggedInAdmin = "admin437";
            cout<<"Login successfully "<<name<<endl;
            return true;
        }else{
            cout<<"Incorrect admin creditional"<<endl;
            return false;
        }
    }

    bool adminLogout(){
        if(loggedInAdmin=="xyz"){
            cout<<"Admin is not logged in"<<endl;
        }else{
            loggedInAdmin = "xyz";
            cout<<"Admin logged out successfully "<<endl;
        }
    }

    void viewAllUsers(string adminid) {
        if(loggedInAdmin == adminId){
            for(auto &pair : accountLogs){
                User &u = pair.second;
                cout<<"AccountNo: " << u.AccountNo<<endl; 
                cout<<"Balance: " << u.balance<< endl;
                cout<<endl;
            }
        }else{
            cout<<"Admin is not logged in"<<endl;
        }
    }

    void searchAccount(string adminid,int id){
        if(loggedInAdmin == adminId){
            if(accountLogs.find(id) != accountLogs.end()){
                cout<<"BankId: " << accountLogs[id].bankId<< endl;
                cout<<"Balance: " << accountLogs[id].userName<< endl;
                cout<<"AccountNo: " << accountLogs[id].AccountNo<<endl; 
                cout<<endl;
            } else {
                cout << "User does not exist." << endl;
            }
        }else{
            cout<<"Admin is not logged in"<<endl;
        }
    }

    void deleteUser(string adminid, int id) {
        if(loggedInAdmin == adminId){
            if(accountLogs.find(id) != accountLogs.end()){
                string name = accountLogs[id].userName;
                accountLogs.erase(id);
                users.erase(toLowerCase(name));
                cout << "User " << name << " has been deleted successfully." << endl;
            } else {
                cout << "User does not exist." << endl;
            }
        }else{
            cout<<"Admin is not logged in"<<endl;
        }
    }
    
    void totalAmmount(string adminid){
        if(loggedInAdmin == adminId){
            float amount = 0.00;
            for(auto &itr : accountLogs){
                amount+=itr.second.balance;
            }
            cout<<"Total_bank_amount: "<<amount<<" Rs"<<endl;
        } else {
            cout<<" Admin is not logged in"<<endl;
        }
    }


    bool login(string name,string passkey){
        if(users.find(toLowerCase(name))!=users.end()){
            int userId = users[toLowerCase(name)];
            User existUser = accountLogs[userId];

            if(existUser.password == hashPassword(passkey)){
                loggedInUsers[userId] = true;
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

    void logout(int id){
        if(!loggedInUsers[id]){
            cout<<"User is not logged in"<<endl;
        }else{
            loggedInUsers.erase(id);
            cout<<accountLogs[id].userName<<" logged out successfully"<<endl;
        }
    }

    void changePin(int id, int oldPin, int newPin){
        if(!loggedInUsers[id]){
            cout<<"User is not logged in"<<endl;
        }else{
            if(accountLogs[id].pin == oldPin){
                accountLogs[id].pin = newPin;
                cout<<"PIN changed successfully"<<endl;
            }else{
                cout<<"Incorrect pin"<<endl;
            }
        }
    }

    void depoistAmount(int id,int userPin,float amount){
        if(!loggedInUsers[id]){
            cout<<"User is not logged in"<<endl;
        }else{
            if(accountLogs[id].pin == userPin){
                accountLogs[id].balance = accountLogs[id].balance + amount;
                accountLogs[id].history.push_back(amount);
                cout<<accountLogs[id].AccountNo<<" has credited "<<amount<<" Rs"<<endl;
            }
            else{
                cout<<"Incorrect pin"<<endl;
            }
        }
    }

    void withdrawAmount(int id, int userPin, float amount){
        if(!loggedInUsers[id]){
            cout<<"User is not logged in"<<endl;
        }else{
            if(accountLogs[id].pin == userPin){
                if(accountLogs[id].balance < amount){
                    cout<<"your account has insufficient balance"<<endl;
                }
                else{
                    accountLogs[id].balance = accountLogs[id].balance - amount;
                    accountLogs[id].history.push_back(amount);
                    cout<<accountLogs[id].AccountNo<<" has debited "<<amount<<" Rs"<<endl;
                }
            }
            else{
                cout<<"Incorrect pin"<<endl;
            }
        }
    }

    void transferAmount(int id,int userPin,int Account_No, float amount){
        if(!loggedInUsers[id]){
            cout<<"User is not logged in"<<endl;
        }else{
            if(accountLogs[id].pin == userPin){
                if(accountLogs[id].balance < amount){
                    cout<<"your account has insufficient balance"<<endl;
                }
                else{
                    accountLogs[id].balance = accountLogs[id].balance - amount;
                    accountLogs[id].history.push_back(amount);
                }
                
                int recieverId = -1;
                for(auto &itr : accountLogs){
                    if(itr.second.AccountNo == Account_No){
                        recieverId = itr.second.bankId;
                    }
                }

                accountLogs[recieverId].balance = accountLogs[recieverId].balance + amount;
                accountLogs[recieverId].history.push_back(amount);
                cout<<accountLogs[id].AccountNo<<" has transfered "<<amount<<" Rs to "<<Account_No<<"successfully"<<endl;
            }
            else{
                cout<<"Incorrect pin"<<endl;
            }
        }
    }

    void displayUserInfo(int id){
        if(!loggedInUsers[id]){
            cout<<"User is not logged in"<<endl;
        }else{
            cout<<"BankId: "<<accountLogs[id].bankId<<endl;
            cout<<"UserName: "<<accountLogs[id].userName<<endl;
            cout<<"Account_No: "<<accountLogs[id].AccountNo<<endl;
            cout<<"Password: "<<accountLogs[id].password<<endl;
            cout<<endl;
        }
    }

    void checkBalance(int id,int userPin){
        if(!loggedInUsers[id]){
            cout<<"User is not logged in"<<endl;
        }else{
            if(accountLogs[id].pin == userPin){
                cout<<"UserName: "<<accountLogs[id].userName<<endl;
                cout<<"Account_No: "<<accountLogs[id].AccountNo<<endl;
                cout<<"Balance: "<<accountLogs[id].balance<<"Rs"<<endl;
            }
            else{
                cout<<"Incorrect pin"<<endl;
            }
        }
    }

    void transactionHistory(int id){
        if(!loggedInUsers[id]){
            cout<<"User is not logged in"<<endl;
        }else{
            cout<<"Transcation Logs: ";
            for(int i=max(0,(int)accountLogs[id].history.size()-5);i<accountLogs[id].history.size();i++){
                cout<<accountLogs[id].history[i]<<" ";
            }cout<<endl;
        }
    }

    void saveData(){
        ofstream file("banks.txt");
        for(auto ele: accountLogs){
            User obj = ele.second;
            file<<"bankId: "<<obj.bankId<<endl;
            file<<"userName: "<<obj.userName<<endl;
            file<<"AccountNo: "<<obj.AccountNo<<endl;
            file<<"Balance: "<<obj.balance<<" Rs"<<endl;
            file<<"History: ";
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
    bank.accountCreation("Rahul","rahul@123",123);
    bank.accountCreation("Ram","ram@123",2003);

    bank.login("rahul","rahul@123");

    bank.depoistAmount(1,123,2345);

    bank.withdrawAmount(1,123,120);

    bank.checkBalance(1,123);
    
    bank.login("ram","ram@123");
    bank.depoistAmount(2,2003,9000);

    bank.adminLogin("bank_admin","admin@123");
    bank.totalAmmount("admin437");
    bank.viewAllUsers("admin437");

    bank.saveData();

    bank.deleteUser("admin437",1);

    bank.viewAllUsers("admin437");

    bank.adminLogout();
    bank.logout(2); 
}