#include <winsock2.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include "ds_engine.h"
#include "algo_engine.h"

using namespace std;

// الكائنات الحقيقية الموجودة في الذاكرة طوال تشغيل السيرفر
linkedlist myList;
stack myStack;
queue myQueue;
bst myTree;
HashTable myHash;
stl_map myMap;
stl_unordered_map myUMap;
stl_set mySet;
stl_unordered_set myUSet;

// فك تشفير الروابط (مثل المسافات %20)
string urlDecode(string str) {
    string ret;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == '+') ret += ' ';
        else if (str[i] == '%' && i + 2 < str.length()) {
            int val;
            sscanf(str.substr(i + 1, 2).c_str(), "%x", &val);
            ret += (char)val;
            i += 2;
        } else {
            ret += str[i];
        }
    }
    return ret;
}

// استخراج قيمة متغير من الرابط مثل ?val=10
string getParam(const string& query, const string& key) {
    string search = key + "=";
    size_t pos = query.find(search);
    if (pos == string::npos) return "";
    size_t start = pos + search.length();
    size_t end = query.find("&", start);
    if (end == string::npos) end = query.length();
    return urlDecode(query.substr(start, end - start));
}

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Failed to initialize Winsock.\n";
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        cout << "Could not create socket.\n";
        return 1;
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    serverAddr.sin_port = htons(8080);

    if (::bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Bind failed on port 8080!\n";
        return 1;
    }

    listen(serverSocket, 10);

    cout << "=========================================================\n";
    cout << "  C++ Data Structures Backend Server is RUNNING!\n";
    cout << "  Listening on: http://localhost:8080\n";
    cout << "  Keep this terminal open while using the website.\n";
    cout << "=========================================================\n\n";

    while (true) {
        SOCKET clientSocket = accept(serverSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) continue;

        char buffer[4096] = {0};
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived <= 0) {
            closesocket(clientSocket);
            continue;
        }

        string request(buffer);
        // استخراج المسار من السطر الأول: GET /path?params HTTP/1.1
        size_t firstSpace = request.find(' ');
        size_t secondSpace = request.find(' ', firstSpace + 1);
        string fullUrl = (firstSpace != string::npos && secondSpace != string::npos)
                         ? request.substr(firstSpace + 1, secondSpace - firstSpace - 1)
                         : "/";

        string path = fullUrl;
        string query = "";
        size_t qPos = fullUrl.find('?');
        if (qPos != string::npos) {
            path = fullUrl.substr(0, qPos);
            query = fullUrl.substr(qPos + 1);
        }

        string jsonResponse = "{\"status\":\"ok\"}";

        // --- توجيه الطلبات لدوالك الحقيقية (Routing) ---
        if (path == "/ping") {
            jsonResponse = "{\"status\":\"connected\"}";
        }
        // 1. Linked List Routes
        else if (path == "/ll/state") jsonResponse = myList.toJSON();
        else if (path == "/ll/insert_begin") { myList.insert_at_beginning(getParam(query, "val")); jsonResponse = myList.toJSON(); }
        else if (path == "/ll/insert_end") { myList.insert_at_end(getParam(query, "val")); jsonResponse = myList.toJSON(); }
        else if (path == "/ll/insert_after_idx") { myList.insert_after_index(atoi(getParam(query, "idx").c_str()), getParam(query, "val")); jsonResponse = myList.toJSON(); }
        else if (path == "/ll/delete_begin") { myList.delete_at_beginning(); jsonResponse = myList.toJSON(); }
        else if (path == "/ll/delete_end") { myList.delete_at_end(); jsonResponse = myList.toJSON(); }
        else if (path == "/ll/delete_idx") { myList.delete_at_index(atoi(getParam(query, "idx").c_str())); jsonResponse = myList.toJSON(); }
        else if (path == "/ll/clear") { myList.clear(); jsonResponse = myList.toJSON(); }

        // 2. Stack Routes
        else if (path == "/stack/state") jsonResponse = myStack.toJSON();
        else if (path == "/stack/push") { myStack.push(getParam(query, "val")); jsonResponse = myStack.toJSON(); }
        else if (path == "/stack/pop") { myStack.pop(); jsonResponse = myStack.toJSON(); }
        else if (path == "/stack/clear") { myStack.clear(); jsonResponse = myStack.toJSON(); }

        // 3. Queue Routes
        else if (path == "/queue/state") jsonResponse = myQueue.toJSON();
        else if (path == "/queue/enqueue") { myQueue.enqueue(getParam(query, "val")); jsonResponse = myQueue.toJSON(); }
        else if (path == "/queue/dequeue") { myQueue.dequeue(); jsonResponse = myQueue.toJSON(); }
        else if (path == "/queue/clear") { myQueue.clear(); jsonResponse = myQueue.toJSON(); }

        // 4. BST Routes
        else if (path == "/bst/state") jsonResponse = myTree.toJSON();
        else if (path == "/bst/insert") { myTree.insert_h(atoi(getParam(query, "val").c_str())); jsonResponse = myTree.toJSON(); }
        else if (path == "/bst/delete") { myTree.delete_node(atoi(getParam(query, "val").c_str())); jsonResponse = myTree.toJSON(); }
        else if (path == "/bst/clear") { myTree.clear(); jsonResponse = myTree.toJSON(); }

        // 5. Algorithms Routes
        else if (path == "/algo/search/seq") {
            jsonResponse = sequentialSearchJSON(parseIntList(getParam(query, "arr")), atoi(getParam(query, "target").c_str()));
        }
        else if (path == "/algo/search/bin") {
            jsonResponse = binarySearchJSON(parseIntList(getParam(query, "arr")), atoi(getParam(query, "target").c_str()));
        }
        else if (path == "/algo/sort/selection") {
            jsonResponse = selectionSortJSON(parseIntList(getParam(query, "arr")));
        }
        else if (path == "/algo/sort/bubble") {
            jsonResponse = bubbleSortJSON(parseIntList(getParam(query, "arr")));
        }
        else if (path == "/algo/hash/state") {
            jsonResponse = myHash.stateJSON();
        }
        else if (path == "/algo/hash/clear") {
            myHash.clear();
            jsonResponse = myHash.stateJSON();
        }
        else if (path == "/algo/hash/insert") {
            int val = atoi(getParam(query, "val").c_str());
            string mode = getParam(query, "mode");
            jsonResponse = (mode == "linear") ? myHash.insertLinearJSON(val) : myHash.insertChainingJSON(val);
        }
        else if (path == "/algo/hash/search") {
            int val = atoi(getParam(query, "val").c_str());
            string mode = getParam(query, "mode");
            jsonResponse = (mode == "linear") ? myHash.searchLinearJSON(val) : myHash.searchChainingJSON(val);
        }
        else if (path == "/algo/graph/dijkstra") {
            jsonResponse = dijkstraJSON();
        }

        // 6. STL Map & Unordered Map Routes
        else if (path == "/map/state") jsonResponse = myMap.toJSON();
        else if (path == "/map/insert") { myMap.insert_kv(getParam(query, "key"), getParam(query, "val")); jsonResponse = myMap.toJSON(); }
        else if (path == "/map/delete") { myMap.erase_key(getParam(query, "key")); jsonResponse = myMap.toJSON(); }
        else if (path == "/map/clear") { myMap.clear(); jsonResponse = myMap.toJSON(); }

        else if (path == "/umap/state") jsonResponse = myUMap.toJSON();
        else if (path == "/umap/insert") { myUMap.insert_kv(getParam(query, "key"), getParam(query, "val")); jsonResponse = myUMap.toJSON(); }
        else if (path == "/umap/delete") { myUMap.erase_key(getParam(query, "key")); jsonResponse = myUMap.toJSON(); }
        else if (path == "/umap/clear") { myUMap.clear(); jsonResponse = myUMap.toJSON(); }

        // 7. STL Set & Unordered Set Routes
        else if (path == "/set/state") jsonResponse = mySet.toJSON();
        else if (path == "/set/insert") { mySet.insert_val(getParam(query, "val")); jsonResponse = mySet.toJSON(); }
        else if (path == "/set/delete") { mySet.erase_val(getParam(query, "val")); jsonResponse = mySet.toJSON(); }
        else if (path == "/set/clear") { mySet.clear(); jsonResponse = mySet.toJSON(); }

        else if (path == "/uset/state") jsonResponse = myUSet.toJSON();
        else if (path == "/uset/insert") { myUSet.insert_val(getParam(query, "val")); jsonResponse = myUSet.toJSON(); }
        else if (path == "/uset/delete") { myUSet.erase_val(getParam(query, "val")); jsonResponse = myUSet.toJSON(); }
        else if (path == "/uset/clear") { myUSet.clear(); jsonResponse = myUSet.toJSON(); }

        // إرسال رد HTTP مع صلاحية CORS للمتصفح
        string httpResponse =
            "HTTP/1.1 200 OK\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Content-Type: application/json\r\n"
            "Connection: close\r\n\r\n" +
            jsonResponse;

        send(clientSocket, httpResponse.c_str(), httpResponse.length(), 0);
        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}