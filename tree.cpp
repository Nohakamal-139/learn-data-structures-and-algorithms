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
  public:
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
  
};
