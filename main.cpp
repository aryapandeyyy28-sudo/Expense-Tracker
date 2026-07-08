
#include <bits/stdc++.h>
using namespace std;

struct Expense{int id; string category; double amount; string date;};

class ExpenseTracker{
    vector<Expense> expenses;
    int nextId=1;
    const string file="expenses.txt";
public:
    ExpenseTracker(){load();}
    ~ExpenseTracker(){save();}
    void add(){
        Expense e; e.id=nextId++;
        cout<<"Category: ";cin>>e.category;
        cout<<"Amount: ";cin>>e.amount;
        cout<<"Date(DD-MM-YYYY): ";cin>>e.date;
        expenses.push_back(e);
        cout<<"Added!\n";
    }
    void view(){
        if(expenses.empty()){cout<<"No expenses.\n";return;}
        cout<<"ID\tCategory\tAmount\tDate\n";
        for(auto &e:expenses)
            cout<<e.id<<"\t"<<e.category<<"\t\t"<<e.amount<<"\t"<<e.date<<"\n";
    }
    void total(){
        double s=0; for(auto &e:expenses)s+=e.amount;
        cout<<"Total: "<<s<<"\n";
    }
    void categoryTotal(){
        unordered_map<string,double> mp;
        for(auto &e:expenses) mp[e.category]+=e.amount;
        for(auto &p:mp) cout<<p.first<<" : "<<p.second<<"\n";
    }
    void sortAmt(){
        sort(expenses.begin(),expenses.end(),[](auto&a,auto&b){return a.amount<b.amount;});
        cout<<"Sorted.\n";
    }
    void save(){
        ofstream out(file);
        for(auto&e:expenses) out<<e.id<<" "<<e.category<<" "<<e.amount<<" "<<e.date<<"\n";
    }
    void load(){
        ifstream in(file);
        Expense e;
        while(in>>e.id>>e.category>>e.amount>>e.date){
            expenses.push_back(e);
            nextId=max(nextId,e.id+1);
        }
    }
};

int main(){
    ExpenseTracker t;
    int ch;
    do{
        cout<<"\n1.Add\n2.View\n3.Sort by Amount\n4.Category Total\n5.Total Expense\n0.Exit\nChoice: ";
        cin>>ch;
        switch(ch){
            case 1:t.add();break;
            case 2:t.view();break;
            case 3:t.sortAmt();break;
            case 4:t.categoryTotal();break;
            case 5:t.total();break;
        }
    }while(ch!=0);
}
