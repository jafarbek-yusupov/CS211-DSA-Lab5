#include <iostream>
using namespace std;

class IntNode{
public:
    IntNode(int i) {
        elem = i;
        next = nullptr;
    }
private:
    int elem;
    IntNode* next;
    friend class IntLinkedList;
};

class IntLinkedList {
    IntNode* head;
public:
    IntLinkedList();
    ~IntLinkedList();
    bool empty() const;
    void addFront(int i);
    void addBack(int i);
    int size();
    void print();
    int sum();
    double avg();
    void removeFront();//--------1
    bool removeBack(); //--------2
    int removeAll(int x); //-----3 | all Xs vals in list
    void reverse(); //-----------4
};

IntLinkedList::IntLinkedList(): head(nullptr) {}
IntLinkedList::~IntLinkedList(){}

bool IntLinkedList::empty() const{ return head == nullptr; }

void IntLinkedList::addFront(int i) {
    IntNode* n=new IntNode(i); n->next=head; head=n;
}

void IntLinkedList::addBack(int i) {
    IntNode *node=new IntNode(i);
    if(empty()){ head=node; return; }
    IntNode *h=head; while(h->next!=nullptr){ h=h->next; } h->next=node;
}

int IntLinkedList::size() {
    IntNode* h=head; int cnt=0;
    while(h!=nullptr){ cnt++; h=h->next; } return cnt;
}

void IntLinkedList::print() {
    IntNode *h=head;
    if(empty()){ cout<<"List is Empty!\n"; return; }
    while(h!=nullptr){ cout<<h->elem<<" "; h=h->next; }
}

void IntLinkedList::removeFront(){
    if(!head) return;
    IntNode* tmp = head;
    head = head->next;
    delete tmp;
}

bool IntLinkedList::removeBack(){
    if(!head){ return false;}
    if(!head->next) { delete head; head=nullptr; return true; }
    IntNode* tmp=head;
    while(tmp->next->next){ tmp=tmp->next;}
    delete tmp->next; tmp->next=nullptr;
    return true;
}

int IntLinkedList::removeAll(int x) {
    int cnt=0;
    while(head && head->elem==x){IntNode* tmp=head; head=head->next; delete tmp; cnt++;}
    IntNode* i=head; IntNode* pr=nullptr;
    while(i){
        if(i->elem==x){
            pr->next = i->next; delete i;
            i=pr->next; cnt++;
        } else{ pr=i; i=i->next;}
    }
    return cnt;
}

void IntLinkedList::reverse() {
    IntNode* pr=nullptr; IntNode* i=head;
    while(i){ IntNode* nxt=i->next; i->next=pr;pr=i; i=nxt;}
    head=pr;
}

void test_tasks_1_4() {
    IntLinkedList L;
    L.addFront(3); L.addFront(2); L.addFront(1); // 1 2 3
    cout << "b4 --- "; L.print();
    L.removeFront();
    cout << "\naft --- "; L.print(); // 2 3

    L.addBack(4); L.addBack(5); L.addBack(6);
    cout<<"\nb4 --- "; L.print(); // 2 3 4 5 6
    L.removeBack();
    cout<<"\naft --- "; L.print(); // 2 3 4 5

    L.addBack(4); L.addBack(1); L.addBack(5); L.addBack(4); L.addBack(2); L.addBack(55); L.addBack(4);
    cout<<"\nb4 --- "; L.print(); // 2 3 4 5 4 1 5 4 2 55 4
    int removed=L.removeAll(4);
    cout<<"\nrm-d -- "<<removed<<" nodes\naft --- "; L.print(); // rm-d -- 4 nodes | aft --- 2 3 5 1 5 2 55
}

// ==================================================== //
// ================ DOUBLE LINKED LIST ================ //
// ==================================================== //
class DNode {
public:
    DNode(int e=0, DNode* p=nullptr,DNode* n=nullptr):elem(e),prev(p),next(n){}
private:
    int elem;
    DNode *prev; DNode *next;
    friend class DLinkedList;
};

class DLinkedList {
    DNode* head = nullptr;
    DNode* tail = nullptr;
public:
    DLinkedList();
    ~DLinkedList();

    bool empty() const; // --------------- 5
    int size() const; // ----------------- 5
    int front() const; // ---------------- 5
    int back() const; // ----------------- 5
    void print();

    void addFront(int i); // ------------- 5
    void addBack(int i); // -------------- 5
    void rmFront(); // ------------------- 5
    void rmBack(); // -------------------- 5
    bool isPalindrome() const; // -------------- 6
protected:
    void addNode(const int& val, DNode* v);
    void rmNode(DNode* v);
};

DLinkedList::DLinkedList(){
    head = new DNode();
    tail = new DNode();
    head->next=tail;
    tail->prev=head;
}
DLinkedList::~DLinkedList() {
    while(!empty()){ rmFront();}
    delete head; delete tail;
}

bool DLinkedList::empty() const {
    return head->next == tail || head==nullptr;
}

int DLinkedList::size() const {
    int cnt=0;
    for(DNode* i = head->next; i != tail; i=i->next){ cnt++;}
    return cnt;
}

int DLinkedList::front() const { return head->next->elem;}
int DLinkedList::back() const { return tail->prev->elem;}

void DLinkedList::addNode(const int &val, DNode *v) {
    if(v==head){ // before head, becomes new head
        DNode* n = new DNode(val,nullptr,head);
        head->prev = head ? n : head->prev;
        head=n; tail= !tail ? n : tail;
        return;
    }
    if(v==nullptr){ // append
        DNode* n = new DNode(val,tail,nullptr);
        if(tail){ tail->next=n;} tail=n;
        if(!head){ head=n;}
        return;
    }
    DNode* pr=v->prev;
    DNode* n=new DNode(val,pr,v);
    v->prev=n;
    if(pr){ pr->next=n;}else{ head=n;}
}

void DLinkedList::rmNode(DNode *v){
    if(!v) return;
    DNode* p=v->prev; DNode* n=v->next;
    if(p){ p->next=n;}else{ head=n;}
    if(n){ n->prev=p;}else{ tail=p;}
    delete v;
}

void DLinkedList::addFront(int i){ addNode(i,head);}
void DLinkedList::addBack(int i){ addNode(i,tail);}

void DLinkedList::rmFront(){ if(head) rmNode(head); }
void DLinkedList::rmBack(){ if(tail) rmNode(tail); }

void DLinkedList::print() {
    DNode *h = head->next;
    if(empty()){ cout<<"List is Empty!\n"; return; }
    while(h!=tail){ cout<<h->elem<<" "; h=h->next; }
}

bool DLinkedList::isPalindrome() const {
    if(empty()){ return false;}
    if(size()<=1){ return true;}
    DNode* ht = head->next; DNode* tt = tail->prev;
    while(ht!=tt && ht->prev!=tt) {
        if(ht->elem != tt->elem){ return false; }
        ht = ht->next;
        tt = tt->prev;
    }
    return true;
}

void test_task_5_6() {
    DLinkedList D;
    D.addBack(1); D.addBack(2); D.addBack(3);
    cout << "\nb4 --- "; D.print(); // 1 2 3 front - 1 back - 3 size - 3
    cout<<"front - "<<D.front()<<" back - "<<D.back()<<" size - "<<D.size();
    D.rmFront(); D.rmBack();
    cout<<"\nafter rm-s | from front n back --- "; D.print(); // after rm-s | from front n back --- 2

    DLinkedList P;
    P.addBack(1); P.addBack(2); P.addBack(3); P.addBack(2); P.addBack(1);
    cout<<"\nisPalindrome ? "<<(P.isPalindrome()?"yes":"no"); // yes
    P.addBack(0);
    cout<<"\nzero added, isPalidrone ? "<<(P.isPalindrome()?"yes\n":"no\n"); // no
}

int main() {
    test_tasks_1_4();
    test_task_5_6();
    return 0;
}
