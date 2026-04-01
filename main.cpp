#include <bits/stdc++.h>
using namespace std;

template<typename ValueType>
class MyList {
    struct Node {
        ValueType val;
        Node* prev;
        Node* next;
        Node(const ValueType& v): val(v), prev(nullptr), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int n;
    void copy_from(const MyList& obj){
        for(Node* p = obj.head; p; p = p->next) push_back(p->val);
    }
public:
    MyList(): head(nullptr), tail(nullptr), n(0) {}
    MyList(MyList&& obj) noexcept: head(obj.head), tail(obj.tail), n(obj.n) {
        obj.head = obj.tail = nullptr; obj.n = 0;
    }
    MyList(const MyList& obj): head(nullptr), tail(nullptr), n(0) { copy_from(obj); }
    ~MyList(){ clear(); }

    void push_back(const ValueType& value){
        Node* nd = new Node(value);
        if(!tail){ head = tail = nd; } else { tail->next = nd; nd->prev = tail; tail = nd; }
        ++n;
    }
    void pop_back(){
        if(!tail) return;
        Node* t = tail;
        tail = tail->prev;
        if(tail) tail->next = nullptr; else head = nullptr;
        delete t; --n;
    }
    void push_front(const ValueType& value){
        Node* nd = new Node(value);
        if(!head){ head = tail = nd; } else { nd->next = head; head->prev = nd; head = nd; }
        ++n;
    }
    void pop_front(){
        if(!head) return;
        Node* h = head;
        head = head->next;
        if(head) head->prev = nullptr; else tail = nullptr;
        delete h; --n;
    }
    ValueType& front() const { return const_cast<ValueType&>(head->val); }
    ValueType& back() const { return const_cast<ValueType&>(tail->val); }
    void insert(int index, const ValueType& value){
        if(index <= 0){ push_front(value); return; }
        if(index >= n){ push_back(value); return; }
        Node* p = head; int i=0;
        while(i<index){ p = p->next; ++i; }
        Node* nd = new Node(value);
        nd->prev = p->prev; nd->next = p;
        p->prev->next = nd; p->prev = nd;
        ++n;
    }
    void erase(int index){
        if(index < 0 || index >= n) return;
        Node* p = head; int i=0;
        while(i<index){ p = p->next; ++i; }
        if(p->prev) p->prev->next = p->next; else head = p->next;
        if(p->next) p->next->prev = p->prev; else tail = p->prev;
        delete p; --n;
    }
    int size() const { return n; }
    bool empty() const { return n==0; }
    void clear(){
        Node* p = head;
        while(p){ Node* nx = p->next; delete p; p = nx; }
        head = tail = nullptr; n = 0;
    }

    void link(const MyList& obj){
        for(Node* p = obj.head; p; p = p->next) push_back(p->val);
    }
    MyList cut(int index){
        MyList res;
        if(index <= 0){
            res.head = head; res.tail = tail; res.n = n;
            head = tail = nullptr; n = 0;
            return res;
        }
        if(index >= n){
            return res;
        }
        Node* p = head; int i=0;
        while(i<index){ p = p->next; ++i; }
        res.head = p;
        res.tail = tail;
        res.n = n - index;
        Node* before = p->prev;
        if(before) before->next = nullptr;
        p->prev = nullptr;
        tail = before;
        n = index;
        return res;
    }

    vector<ValueType> to_vector() const {
        vector<ValueType> v; v.reserve(n);
        for(Node* p=head;p;p=p->next) v.push_back(p->val);
        return v;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<MyList<long long>> lists;
    lists.reserve(128);
    string cmd;
    while (cin >> cmd){
        if(cmd=="new"){
            lists.emplace_back();
            cout << (int)lists.size()-1 << "\n";
        } else if(cmd=="create"){
            int k; if(!(cin>>k)) break;
            MyList<long long> lst;
            for(int i=0;i<k;i++){ long long x; cin>>x; lst.push_back(x);} 
            lists.push_back(std::move(lst));
            cout << (int)lists.size()-1 << "\n";
        } else if(cmd=="print"){
            int id; cin>>id;
            if(id<0 || id>=(int)lists.size()){ cout << "\n"; continue; }
            auto v = lists[id].to_vector();
            for(size_t i=0;i<v.size();++i){ if(i) cout<<' '; cout<<v[i]; }
            cout << "\n";
        } else if(cmd=="push_back"){ int id; long long x; cin>>id>>x; if(id>=0 && id<(int)lists.size()) lists[id].push_back(x); }
        else if(cmd=="push_front"){ int id; long long x; cin>>id>>x; if(id>=0 && id<(int)lists.size()) lists[id].push_front(x); }
        else if(cmd=="pop_back"){ int id; cin>>id; if(id>=0 && id<(int)lists.size()) lists[id].pop_back(); }
        else if(cmd=="pop_front"){ int id; cin>>id; if(id>=0 && id<(int)lists.size()) lists[id].pop_front(); }
        else if(cmd=="front"){ int id; cin>>id; if(id>=0 && id<(int)lists.size() && !lists[id].empty()) cout<<lists[id].front()<<"\n"; else cout<<"\n"; }
        else if(cmd=="back"){ int id; cin>>id; if(id>=0 && id<(int)lists.size() && !lists[id].empty()) cout<<lists[id].back()<<"\n"; else cout<<"\n"; }
        else if(cmd=="insert"){ int id,idx; long long x; cin>>id>>idx>>x; if(id>=0 && id<(int)lists.size()) lists[id].insert(idx,x); }
        else if(cmd=="erase"){ int id,idx; cin>>id>>idx; if(id>=0 && id<(int)lists.size()) lists[id].erase(idx); }
        else if(cmd=="size"){ int id; cin>>id; if(id>=0 && id<(int)lists.size()) cout<<lists[id].size()<<"\n"; else cout<<0<<"\n"; }
        else if(cmd=="empty"){ int id; cin>>id; if(id>=0 && id<(int)lists.size()) cout<<(lists[id].empty()?1:0)<<"\n"; else cout<<1<<"\n"; }
        else if(cmd=="clear"){ int id; cin>>id; if(id>=0 && id<(int)lists.size()) lists[id].clear(); }
        else if(cmd=="link"){ int a,b; cin>>a>>b; if(a>=0 && a<(int)lists.size() && b>=0 && b<(int)lists.size()) lists[a].link(lists[b]); }
        else if(cmd=="cut"){ int id, idx; cin>>id>>idx; if(id>=0 && id<(int)lists.size()){ auto tail = lists[id].cut(idx); lists.push_back(std::move(tail)); cout << (int)lists.size()-1 << "\n"; } }
        else {
            bool numeric = !cmd.empty() && (isdigit(cmd[0]) || cmd[0]=='-');
            if(numeric) continue;
            string rest; getline(cin, rest);
        }
    }
    return 0;
}
