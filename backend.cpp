#include<iostream>
#include<string>
using namespace std;
struct node
{
    string data;
    node* next;
    node(string v) {
        data = v;
        next = nullptr;
    }
};
class linkedlist{
 public:
 node * head ;
 linkedlist(){
    head = nullptr;
 }

void insert_at_beginning(string v){
    node * new_node = new node(v);
    new_node->next = head;
    head = new_node;
    cout <<v<<" inserted at the beginning\n";
}
void insert_at_end(string v){
    node * new_node = new node(v);
    if(head == nullptr){
        head = new_node;
        return;
    }
    node *temp= head;
    while(temp->next!=nullptr)temp = temp->next;
    temp->next = new_node;
    cout <<v<<" inserted at the end\n";
}
node * prev(string v){
    node* current = head;
    while( current!= nullptr&&current->data !=v )current = current->next ;
    if(current ==nullptr){
       cout <<"the target node "<<v<<" not found\n";
       return nullptr;
    }
    return current;
}
void insert_after_node(node *prev,string v){
    if(prev == nullptr) return;  
    node * new_node = new node(v);
    new_node->next = prev->next;
    prev->next = new_node;
    cout << v<<" inserted after "<<prev->data<<"\n";

}
void delete_at_beginning() {
    if (head == nullptr) {
        cout << "List is empty! Nothing to delete\n";
        return;
    }
    node* temp = head;
    head = head->next;
    delete temp; 
    cout << "The first node is deleted\n";
}

void delete_at_end() {
    if (head == nullptr) {
     cout << "List is empty! Nothing to delete\n";
     return;
    }

    if (head->next == nullptr) {
     delete head;
     head = nullptr;
     cout << "Deleted the only node in list\n";
     return;
    }
    node* temp = head;
    while (temp->next->next != nullptr) {
     temp = temp->next;
    }
    delete temp->next;
    temp->next = nullptr;
    cout <<"The last node is deleted\n";
}
void delet_after_node(node * prev){
    if(prev == nullptr) return;
    if(prev->next ==nullptr){
        cout <<"No node exists after "<<prev->data<<"\n";
        return;
    }
    node * node_to_delete = prev->next;
    prev->next = node_to_delete ->next;
    delete node_to_delete;
    cout <<"The node after "<<prev->data <<" is deleted\n";

}
void display(){
    if(head == nullptr){
        cout << "head -> nullptr (Empty list)\n";
        return;
    }
    cout <<"The linked list:\n";
    cout <<"head -> ";
    int i = 1;
    node *temp = head;
    while(temp !=nullptr){
        cout <<"[Node #"<<i<<": "<<temp->data<<" ] ->";
        temp = temp->next;
        i++;
    }
    cout <<"nullptr\n";
}
~linkedlist(){
    node * c = head;
    while (c != nullptr){
        node * n = c->next;
        delete c;
        c = n;
    }
    
}

};
int main(){
    linkedlist l;
    l.insert_at_beginning("10");
    l.insert_at_beginning("20");
    l.insert_at_beginning("300");
    l.display();
    l.insert_at_end("40");
    l.insert_after_node(l.prev("20"),"25");
    l.display();
    l.delete_at_beginning();
    l.delete_at_end();
    l.display();
    return 0;
}

