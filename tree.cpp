#include<iostream>
using namespace std;
struct tree
{
    int data;
    tree * left;
    tree * right;
    tree(int v){
        data = v;
        left = nullptr;
        right = nullptr;
    }
};
class bst{
  private:
  tree * root;
  tree * insert(tree * node,int v){
    if(node == nullptr) return new tree(v);
    if(v <node->data) node->left = insert(node->left , v);
    else node->right = insert(node->right , v);
    return node;
  }
  bool search(tree * node,int key,int & steps){
    if (node == nullptr) return false;
    steps ++;
    if(node ->data ==key) return true;
    if(key < node ->data)return search(node->left,key,steps);   
    else return search(node->right,key,steps);
  }
  tree * find_max(tree * node){
    while(node && node->right != nullptr)node = node->right;
    return node;
  }
  tree * delete_h(tree * node,int key){
    if(node == nullptr)return nullptr;
    if (key < node->data) node->left = delete_h(node->left, key);
    else if (key > node->data) node->right = delete_h(node->right, key);
    else {
        if(node->left == nullptr && node -> right == nullptr){
            delete node;
            return nullptr;
        }
        else if(node ->left ==nullptr){
            tree * t = node -> right;
            delete node;
            return t;
        }
        else if(node ->right ==nullptr){
            tree * t = node -> left;
            delete node;
            return t;
        }
        else{
            tree * maxl = find_max(node->left);
            node -> data = maxl ->data;
            node ->left = delete_h(node->left,maxl->data);
        }

   }
   return node;
  }
  public:
  void inorder( tree * node){
    if(node == nullptr)return;
    inorder(node->left);
    cout << node->data <<" ";
    inorder(node ->right);
  }
  void preorder(tree*node){
    if(node == nullptr)return;
    cout << node->data<<" ";
    preorder(node->left);
    preorder(node->right);
  }
  void postorder(tree*node){
    if(node == nullptr)return;
    postorder(node->left);
    postorder(node->right);
    cout << node->data<<" ";
  }
  void destroyTree(tree* node) {
    if (node == nullptr) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
  }
  bst(){
    root = nullptr;
  }
  void insert_h(int v){
    root = insert(root,v);
    cout <<v <<" is inserted\n";
  }
  void search_h(int key){
    int steps =0;
    bool found = search(root,key,steps);
    if(found){
      cout <<key <<" is found in "<<steps<<" comparisons\n";
    }
    else cout << key <<" is not found\n";
  }
  void delete_node(int key){
    root = delete_h(root,key);
    cout <<key <<" is deleted\n";
  }
  void display_in(){
    cout <<"IN Order -> ";
    inorder(root);
    cout <<"\n";
  }
  void display_post(){
    cout <<"Post-Order -> ";
    postorder(root);
    cout <<"\n";
  }
  void display_pre(){
    cout <<"Pre-Order -> ";
    preorder(root);
    cout <<"\n";
  }
  ~bst(){
    destroyTree(root);
  }
};
int main(){
 bst t;
 t.insert_h(10);
 t.insert_h(20);
 t.insert_h(25);
 t.insert_h(5);
 t.display_in();
}

