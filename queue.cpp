#include<iostream>
#include<string>
using namespace std;
#define s 100
class queue{
    public:
    int front;
    int rear;
    string arr[s];
    queue(){
        front =-1;
        rear = -1;
    }
    bool isempty(){
         return (front>rear || front == -1);
    }
    bool isfull(){
        return((front == 0 && rear == s - 1) || (rear == front - 1));

    }
    void enqueue(string v){
        if(isfull()){
            cout <<"Queue overflow\n";
            return;
        }
        if(isempty()){
            rear=0;
            front=0;
            arr[rear]=v;
            cout <<"Enqueued ' "<<v<<" 'at rear ["<<rear <<"]\n";
            return;
        }
        else if( front > 0 && rear ==s-1){
            rear = 0;
            arr[rear]=v;
        }
        else{
            arr[++rear]= v;
            cout <<"Enqueued ' "<<v<<" 'at rear ["<<rear <<"]\n";
        }
    }
    void dequeue(){
        if(isempty()){
            cout <<"The queue is empty\n";
            return;
        }
        cout <<arr[front]<<" is dequeued\n";
        front++;
        if(front >rear && front ==s-1){
            front =0;
            rear =0;
        }
        
    }
    string getFront() {
        if (isempty()) {
            cout << "Queue is empty\n";
            return "";
        }
        return arr[front];
    }
    void display(){
        if(isempty()){
            cout <<"Queue is empty\n";
            return;
            
        }
        cout <<"Queue element is : \n";
        cout <<"Exit <-- ";
        for(int i= front;i<=rear;i++){
            if(i==front && i == rear)cout <<"[ "<<arr[i]<<" ] (F & R) ";
            else if (i == front) 
                cout << "[" << arr[i] << " (Front) ] ";
             else if (i == rear) 
                cout << "[" << arr[i] << " (Rear) ] ";
            else 
                cout << "[" << arr[i] << "] ";
            
        }
        cout <<"<-- Entry\n";
    }
};
int main(){
    queue q;
    q.enqueue("10");
    q.enqueue("20");
    q.enqueue("30");
    q.display();
    cout << "Current Front element: " << q.getFront() << "\n";
    q.enqueue("40");
    q.display();
    q.dequeue();
    q.dequeue();
    q.display();
    return 0;

}