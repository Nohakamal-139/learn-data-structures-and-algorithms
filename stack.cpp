#include<iostream>
#include<string>
using namespace std;
# define s 100
class stack{
    public:
    int top ;
    string arr[s];
    stack(){
        top = -1;
    }
    bool isempty(){
        return (top ==-1);
    }
    bool isfull(){
        return (top >= s-1);
    }
    void push(string v){
        if(isfull()){
            cout <<"Stack Overflow cannot push '"<<v<<"'(stack is full)\n";
            return;
        }
        top++;
        arr[top] = v;
        cout <<v<<" is pushed at index ["<<top<<"]\n";
    }
    void pop(){
        if(isempty()){
            cout <<"Stack Underflow\n";
            return;
        }
        cout <<arr[top]<<" is popped\n";
        top--;
    }
    string peek(){
        if(isempty()){
            cout <<"Stack is empty\n";
            return "";
        }
        return arr[top];
    }
    void display(){
        if(isempty()){
            cout <<"Stack is empty\n";
            return;
        }
    cout << "The element in stack is: \n";
    for(int i = top;i>=0;i--){
        if(i==top){
            cout <<"| "<<arr[i]<<" | <--top\n";
        }
        else{
            cout <<"| "<<arr[i]<<" |\n";
        }
    }
    }
};
int main(){
    stack st;
    st.push("10");
    st.push("20");
    st.push("30");
    st.display();
    cout <<"Peek top element: "<<st.peek()<<"\n";
    st.push("40");
    st.pop();
    st.pop();
    st.display();
    return 0;
}