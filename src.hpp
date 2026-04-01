#pragma once
#include <utility>

template<typename ValueType>
class MyList {
    struct Node {
        ValueType val;
        Node* prev;
        Node* next;
        explicit Node(const ValueType& v): val(v), prev(nullptr), next(nullptr) {}
    };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int size_ = 0;

    void copy_from(const MyList& obj){
        for(Node* p = obj.head_; p; p = p->next) push_back(p->val);
    }
public:
    MyList() = default;

    MyList(MyList&& obj) noexcept
        : head_(obj.head_), tail_(obj.tail_), size_(obj.size_) {
        obj.head_ = obj.tail_ = nullptr; obj.size_ = 0;
    }

    MyList(const MyList& obj) {
        copy_from(obj);
    }

    ~MyList(){ clear(); }

    void push_back(const ValueType &value){
        Node* nd = new Node(value);
        if(!tail_){ head_ = tail_ = nd; }
        else { tail_->next = nd; nd->prev = tail_; tail_ = nd; }
        ++size_;
    }

    void pop_back(){
        if(!tail_) return;
        Node* t = tail_;
        tail_ = tail_->prev;
        if(tail_) tail_->next = nullptr; else head_ = nullptr;
        delete t; --size_;
    }

    void push_front(const ValueType &value){
        Node* nd = new Node(value);
        if(!head_){ head_ = tail_ = nd; }
        else { nd->next = head_; head_->prev = nd; head_ = nd; }
        ++size_;
    }

    void pop_front(){
        if(!head_) return;
        Node* h = head_;
        head_ = head_->next;
        if(head_) head_->prev = nullptr; else tail_ = nullptr;
        delete h; --size_;
    }

    ValueType &front() const { return const_cast<ValueType&>(head_->val); }
    ValueType &back() const { return const_cast<ValueType&>(tail_->val); }

    void insert(int index,const ValueType &value){
        if(index <= 0){ push_front(value); return; }
        if(index >= size_){ push_back(value); return; }
        Node* p = head_;
        for(int i=0;i<index;++i) p = p->next;
        Node* nd = new Node(value);
        nd->prev = p->prev; nd->next = p;
        p->prev->next = nd; p->prev = nd;
        ++size_;
    }

    void erase(int index){
        if(index < 0 || index >= size_) return;
        Node* p = head_;
        for(int i=0;i<index;++i) p = p->next;
        if(p->prev) p->prev->next = p->next; else head_ = p->next;
        if(p->next) p->next->prev = p->prev; else tail_ = p->prev;
        delete p; --size_;
    }

    int size() const { return size_; }
    bool empty() const { return size_==0; }

    void clear(){
        Node* p = head_;
        while(p){ Node* nx = p->next; delete p; p = nx; }
        head_ = tail_ = nullptr; size_ = 0;
    }

    void link(const MyList &obj){
        for(Node* p = obj.head_; p; p = p->next) push_back(p->val);
    }

    MyList cut(int index){
        MyList res;
        if(index <= 0){
            res.head_ = head_; res.tail_ = tail_; res.size_ = size_;
            head_ = tail_ = nullptr; size_ = 0;
            return res;
        }
        if(index >= size_) return res;
        Node* p = head_;
        for(int i=0;i<index;++i) p = p->next;
        res.head_ = p;
        res.tail_ = tail_;
        res.size_ = size_ - index;
        Node* before = p->prev;
        if(before) before->next = nullptr;
        p->prev = nullptr;
        tail_ = before;
        size_ = index;
        return res;
    }
};
