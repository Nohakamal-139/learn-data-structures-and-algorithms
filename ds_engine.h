#ifndef DS_ENGINE_H
#define DS_ENGINE_H

#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>

using namespace std;

// دالة مساعدة لحماية النصوص داخل الـ JSON
string escapeJSON(const string& s) {
    string out = "";
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] == '"') out += "\\\"";
        else if (s[i] == '\\') out += "\\\\";
        else out += s[i];
    }
    return out;
}

// ==================== 1. LINKED LIST (كودك الأصلي) ====================
struct node {
    string data;
    node* next;
    node(string v) {
        data = v;
        next = nullptr;
    }
};

class linkedlist {
public:
    node* head;
    linkedlist() {
        head = nullptr;
        // بيانات افتراضية للبداية
        insert_at_end("10");
        insert_at_end("20");
        insert_at_end("30");
    }

    void insert_at_beginning(string v) {
        node* new_node = new node(v);
        new_node->next = head;
        head = new_node;
        cout << "[LinkedList] " << v << " inserted at the beginning\n";
    }

    void insert_at_end(string v) {
        node* new_node = new node(v);
        if (head == nullptr) {
            head = new_node;
            return;
        }
        node* temp = head;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = new_node;
        cout << "[LinkedList] " << v << " inserted at the end\n";
    }

    node* prev(string v) {
        node* current = head;
        while (current != nullptr && current->data != v) current = current->next;
        return current;
    }

    void insert_after_node(node* prevNode, string v) {
        if (prevNode == nullptr) return;
        node* new_node = new node(v);
        new_node->next = prevNode->next;
        prevNode->next = new_node;
        cout << "[LinkedList] " << v << " inserted after " << prevNode->data << "\n";
    }

    // دالة مساعدة للضغط بالماوس على النود حسب رقمها (Index)
    void insert_after_index(int idx, string v) {
        node* curr = head;
        int i = 0;
        while (curr != nullptr && i < idx) {
            curr = curr->next;
            i++;
        }
        insert_after_node(curr, v);
    }

    void delete_at_beginning() {
        if (head == nullptr) return;
        node* temp = head;
        head = head->next;
        delete temp;
        cout << "[LinkedList] First node deleted\n";
    }

    void delete_at_end() {
        if (head == nullptr) return;
        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            cout << "[LinkedList] Only node deleted\n";
            return;
        }
        node* temp = head;
        while (temp->next->next != nullptr) temp = temp->next;
        delete temp->next;
        temp->next = nullptr;
        cout << "[LinkedList] Last node deleted\n";
    }

    void delet_after_node(node* prevNode) {
        if (prevNode == nullptr || prevNode->next == nullptr) return;
        node* node_to_delete = prevNode->next;
        prevNode->next = node_to_delete->next;
        delete node_to_delete;
        cout << "[LinkedList] Node after " << prevNode->data << " deleted\n";
    }

    // حذف نود محددة بالضغط عليها بالماوس (Click-to-Delete)
    void delete_at_index(int idx) {
        if (head == nullptr || idx < 0) return;
        if (idx == 0) {
            delete_at_beginning();
            return;
        }
        node* curr = head;
        int i = 0;
        while (curr != nullptr && i < idx - 1) {
            curr = curr->next;
            i++;
        }
        delet_after_node(curr);
    }

    void clear() {
        node* c = head;
        while (c != nullptr) {
            node* n = c->next;
            delete c;
            c = n;
        }
        head = nullptr;
        cout << "[LinkedList] Cleared\n";
    }

    string toJSON() {
        ostringstream ss;
        ss << "[";
        node* temp = head;
        while (temp != nullptr) {
            ss << "\"" << escapeJSON(temp->data) << "\"";
            if (temp->next != nullptr) ss << ",";
            temp = temp->next;
        }
        ss << "]";
        return ss.str();
    }

    ~linkedlist() { clear(); }
};

// ==================== 2. STACK (كودك الأصلي) ====================
#define MAX_SIZE 100

class stack {
public:
    int top;
    string arr[MAX_SIZE];

    stack() {
        top = -1;
        push("10");
        push("20");
        push("30");
    }

    bool isempty() { return (top == -1); }
    bool isfull() { return (top >= MAX_SIZE - 1); }

    void push(string v) {
        if (isfull()) {
            cout << "[Stack] Overflow!\n";
            return;
        }
        top++;
        arr[top] = v;
        cout << "[Stack] " << v << " pushed at index [" << top << "]\n";
    }

    void pop() {
        if (isempty()) {
            cout << "[Stack] Underflow!\n";
            return;
        }
        cout << "[Stack] " << arr[top] << " popped\n";
        top--;
    }

    string peek() {
        if (isempty()) return "";
        return arr[top];
    }

    void clear() {
        top = -1;
        cout << "[Stack] Cleared\n";
    }

    string toJSON() {
        ostringstream ss;
        ss << "{\"top\":" << top << ",\"items\":[";
        for (int i = 0; i <= top; i++) {
            ss << "\"" << escapeJSON(arr[i]) << "\"";
            if (i < top) ss << ",";
        }
        ss << "]}";
        return ss.str();
    }
};

// ==================== 3. QUEUE (كودك الأصلي) ====================
class queue {
public:
    int front;
    int rear;
    string arr[MAX_SIZE];

    queue() {
        front = -1;
        rear = -1;
        enqueue("10");
        enqueue("20");
        enqueue("30");
    }

    bool isempty() { return (front == -1 || front > rear); }
    bool isfull() { return (rear >= MAX_SIZE - 1); }

    void enqueue(string v) {
        if (isfull()) {
            cout << "[Queue] Overflow!\n";
            return;
        }
        if (isempty()) {
            front = 0;
            rear = 0;
            arr[rear] = v;
        } else {
            arr[++rear] = v;
        }
        cout << "[Queue] Enqueued '" << v << "' at rear [" << rear << "]\n";
    }

    void dequeue() {
        if (isempty()) {
            cout << "[Queue] Empty!\n";
            return;
        }
        cout << "[Queue] " << arr[front] << " dequeued\n";
        front++;
        if (front > rear) {
            front = -1;
            rear = -1;
        }
    }

    string getFront() {
        if (isempty()) return "";
        return arr[front];
    }

    void clear() {
        front = -1;
        rear = -1;
        cout << "[Queue] Cleared\n";
    }

    string toJSON() {
        ostringstream ss;
        ss << "{\"front\":" << (isempty() ? 0 : front) << ",\"rear\":" << rear << ",\"items\":[";
        if (!isempty()) {
            for (int i = front; i <= rear; i++) {
                ss << "\"" << escapeJSON(arr[i]) << "\"";
                if (i < rear) ss << ",";
            }
        }
        ss << "]}";
        return ss.str();
    }
};

// ==================== 4. BST (كودك الأصلي) ====================
struct tree {
    int data;
    tree* left;
    tree* right;
    tree(int v) {
        data = v;
        left = nullptr;
        right = nullptr;
    }
};

class bst {
private:
    tree* root;

    tree* insert(tree* node, int v) {
        if (node == nullptr) return new tree(v);
        if (v < node->data) node->left = insert(node->left, v);
        else node->right = insert(node->right, v);
        return node;
    }

    tree* find_max(tree* node) {
        while (node && node->right != nullptr) node = node->right;
        return node;
    }

    tree* delete_h(tree* node, int key, bool& deletedOne) {
        if (node == nullptr || deletedOne) return node;
        if (key < node->data) node->left = delete_h(node->left, key, deletedOne);
        else if (key > node->data) node->right = delete_h(node->right, key, deletedOne);
        else {
            deletedOne = true;
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            } else if (node->left == nullptr) {
                tree* t = node->right;
                delete node;
                return t;
            } else if (node->right == nullptr) {
                tree* t = node->left;
                delete node;
                return t;
            } else {
                tree* maxl = find_max(node->left);
                node->data = maxl->data;
                bool dummy = false;
                node->left = delete_h(node->left, maxl->data, dummy);
            }
        }
        return node;
    }

    void destroyTree(tree* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    string nodeToJSON(tree* node) {
        if (node == nullptr) return "null";
        ostringstream ss;
        ss << "{\"val\":" << node->data
           << ",\"left\":" << nodeToJSON(node->left)
           << ",\"right\":" << nodeToJSON(node->right) << "}";
        return ss.str();
    }

public:
    bst() {
        root = nullptr;
        int init[] = {20, 10, 30, 5, 15, 25, 40};
        for (int i = 0; i < 7; i++) insert_h(init[i]);
    }

    void insert_h(int v) {
        root = insert(root, v);
        cout << "[BST] " << v << " inserted\n";
    }

    void delete_node(int key) {
        bool deletedOne = false;
        root = delete_h(root, key, deletedOne);
        cout << "[BST] " << key << " deleted\n";
    }

    void clear() {
        destroyTree(root);
        root = nullptr;
        cout << "[BST] Cleared\n";
    }

    string toJSON() {
        return nodeToJSON(root);
    }

    ~bst() { destroyTree(root); }
};

// ==================== 5. STL MAP (std::map) ====================
class stl_map {
public:
    map<string, string> mp;

    stl_map() {
        mp["Ali"] = "95";
        mp["Mona"] = "88";
        mp["Ziad"] = "91";
    }

    void insert_kv(string k, string v) {
        mp[k] = v;
        cout << "[Map] mp[\"" << k << "\"] = \"" << v << "\"\n";
    }

    void erase_key(string k) {
        mp.erase(k);
        cout << "[Map] erased \"" << k << "\"\n";
    }

    void clear() {
        mp.clear();
        cout << "[Map] Cleared\n";
    }

    string toJSON() {
        ostringstream ss;
        ss << "[";
        bool first = true;
        for (auto it = mp.begin(); it != mp.end(); ++it) {
            if (!first) ss << ",";
            first = false;
            ss << "{\"key\":\"" << escapeJSON(it->first) << "\",\"val\":\"" << escapeJSON(it->second) << "\"}";
        }
        ss << "]";
        return ss.str();
    }
};

// ==================== 6. STL UNORDERED_MAP ====================
class stl_unordered_map {
public:
    unordered_map<string, string> ump;

    stl_unordered_map() {
        ump["Ali"] = "95";
        ump["Mona"] = "88";
        ump["Ziad"] = "91";
    }

    void insert_kv(string k, string v) { ump[k] = v; }
    void erase_key(string k) { ump.erase(k); }
    void clear() { ump.clear(); }

    string toJSON() {
        ostringstream ss;
        ss << "[";
        bool first = true;
        for (auto it = ump.begin(); it != ump.end(); ++it) {
            if (!first) ss << ",";
            first = false;
            ss << "{\"key\":\"" << escapeJSON(it->first) << "\",\"val\":\"" << escapeJSON(it->second) << "\"}";
        }
        ss << "]";
        return ss.str();
    }
};

// ==================== 7. STL SET & UNORDERED_SET ====================
class stl_set {
public:
    set<int> st;
    stl_set() { st.insert(10); st.insert(20); st.insert(30); }
    void insert_val(string v) { st.insert(atoi(v.c_str())); }
    void erase_val(string v) { st.erase(atoi(v.c_str())); }
    void clear() { st.clear(); }
    string toJSON() {
        ostringstream ss; ss << "["; bool first = true;
        for (auto it = st.begin(); it != st.end(); ++it) {
            if (!first) ss << ","; first = false;
            ss << *it;
        }
        ss << "]"; return ss.str();
    }
};

class stl_unordered_set {
public:
    unordered_set<int> ust;
    stl_unordered_set() { ust.insert(10); ust.insert(20); ust.insert(30); }
    void insert_val(string v) { ust.insert(atoi(v.c_str())); }
    void erase_val(string v) { ust.erase(atoi(v.c_str())); }
    void clear() { ust.clear(); }
    string toJSON() {
        ostringstream ss; ss << "["; bool first = true;
        for (auto it = ust.begin(); it != ust.end(); ++it) {
            if (!first) ss << ","; first = false;
            ss << *it;
        }
        ss << "]"; return ss.str();
    }
};

#endif