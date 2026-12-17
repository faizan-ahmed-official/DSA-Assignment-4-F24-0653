#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <climits>
using namespace std;
const string STUDENT_NAME = "Faizan Ahmed";
const string ROLL_NUMBER = "F24-0653";
const int RR = 53;
const int HASH_SIZE = 11 + (RR % 5);
const int START_VERTEX = RR % 7;
const int DEST_VERTEX = (RR + 3) % 7;
const int KEY_COUNT = 10;
const int LOCATION_COUNT = 7;
const int COURSE_COUNT = 6;
void showBanner() {
    time_t now = time(0);
    tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    cout << "\n====================================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                 ASSIGNMENT 4\n";
    cout << "====================================================\n";
    cout << "Student Name : " << STUDENT_NAME << '\n';
    cout << "Roll Number  : " << ROLL_NUMBER << '\n';
    cout << "Date         : " << put_time(&localTime, "%d-%m-%Y") << '\n';
    cout << "Time         : " << put_time(&localTime, "%I:%M:%S %p") << '\n';
    cout << "====================================================\n";
}
void showParameters() {
    cout << "\nPERSONALIZED PARAMETERS\n";
    cout << "RR = " << RR << '\n';
    cout << "T = 5, U = 3\n";
    cout << "Hash table size = 11 + (53 % 5) = " << HASH_SIZE << '\n';
    cout << "Graph start vertex = 53 % 7 = " << START_VERTEX << '\n';
    cout << "Graph destination = (53 + 3) % 7 = " << DEST_VERTEX << '\n';
    cout << "BST keys: ";
    for (int i = 0; i < KEY_COUNT; i++)
        cout << (RR + 13 * i) % 100 << " ";
    cout << '\n';
}
void line() {
    cout << "\n----------------------------------------------------\n";
}
struct HashNode {
    string key;
    HashNode* next;
    HashNode(string value) {
        key = value;
        next = nullptr;
    }
};
class ChainingHashTable {
private:
    HashNode* table[HASH_SIZE];
    int hashFunction(const string& key) {
        int sum = 0;
        for (int i = 0; i < static_cast<int>(key.length()); i++)
            sum += static_cast<unsigned char>(key[i]);
        return (sum + RR) % HASH_SIZE;
    }
public:
    ChainingHashTable() {
        for (int i = 0; i < HASH_SIZE; i++)
            table[i] = nullptr;
    }
    ~ChainingHashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
    void insert(const string& key) {
        int index = hashFunction(key);
        bool collision = (table[index] != nullptr);
        HashNode* node = new HashNode(key);
        node->next = table[index];
        table[index] = node;
        cout << "Inserted: " << key
             << " | Index: " << index;
        if (collision)
            cout << " | Collision: Yes (chaining)";
        cout << '\n';
    }
    bool search(const string& key) {
        int index = hashFunction(key);
        HashNode* current = table[index];
        while (current != nullptr) {
            if (current->key == key) {
                cout << "Found \"" << key
                     << "\" at index " << index << ".\n";
                return true;
            }
            current = current->next;
        }
        cout << "\"" << key << "\" was not found.\n";
        return false;
    }
    bool remove(const string& key) {
        int index = hashFunction(key);
        HashNode* current = table[index];
        HashNode* previous = nullptr;
        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr)
                    table[index] = current->next;
                else
                    previous->next = current->next;
                delete current;
                cout << "Deleted: " << key
                     << " from index " << index << '\n';
                return true;
            }
            previous = current;
            current = current->next;
        }
        cout << "Key not found. Nothing deleted.\n";
        return false;
    }
    void display() {
        cout << "\nSEPARATE CHAINING HASH TABLE\n";
        int storedKeys = 0;
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "[" << i << "] -> ";
            HashNode* current = table[i];
            while (current != nullptr) {
                cout << current->key << " -> ";
                storedKeys++;
                current = current->next;
            }
            cout << "NULL\n";
        }
        cout << "Stored keys: " << storedKeys << '\n';
        cout << "Load factor: "
             << static_cast<double>(storedKeys) / HASH_SIZE
             << '\n';
    }
};
class LinearProbingHashTable {
private:
    string table[HASH_SIZE];
    bool occupied[HASH_SIZE];
    int hashFunction(const string& key) {
        int sum = 0;
        for (int i = 0; i < static_cast<int>(key.length()); i++)
            sum += static_cast<unsigned char>(key[i]);
        return (sum + RR) % HASH_SIZE;
    }
public:
    LinearProbingHashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            table[i] = "";
            occupied[i] = false;
        }
    }
    void insert(const string& key) {
        int index = hashFunction(key);
        int originalIndex = index;
        int collisions = 0;
        while (occupied[index]) {
            collisions++;
            index = (index + 1) % HASH_SIZE;
            if (index == originalIndex) {
                cout << "Hash table is full. Cannot insert "
                     << key << '\n';
                return;
            }
        }
        table[index] = key;
        occupied[index] = true;
        cout << "Inserted: " << key
             << " | Initial index: " << originalIndex
             << " | Final index: " << index
             << " | Collisions: " << collisions << '\n';
    }
    bool search(const string& key) {
        int index = hashFunction(key);
        int originalIndex = index;
        while (occupied[index]) {
            if (table[index] == key) {
                cout << "Found \"" << key
                     << "\" at index " << index << ".\n";
                return true;
            }
            index = (index + 1) % HASH_SIZE;
            if (index == originalIndex)
                break;
        }
        cout << "\"" << key << "\" was not found.\n";
        return false;
    }
    void display() {
        cout << "\nLINEAR PROBING HASH TABLE\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "[" << i << "] -> ";
            if (occupied[i])
                cout << table[i];
            else
                cout << "EMPTY";
            cout << '\n';
        }
    }
};
void runHashing() {
    line();
    cout << "PART 1: HASHING\n";
    string keys[KEY_COUNT] = {
        "University of Haripur",
        "DHQ Hospital Haripur",
        "Haripur Main Bazaar",
        "Haripur Bus Stand",
        "Khalabat Township",
        "TMA Office Haripur",
        "Haripur Public School",
        "Haripur Sports Complex",
        "Noor Masjid Haripur",
        "Home of Faizan Ahmed"
    };
    cout << "\nA. SEPARATE CHAINING\n";
    ChainingHashTable chaining;
    for (int i = 0; i < KEY_COUNT; i++)
        chaining.insert(keys[i]);
    chaining.display();
    cout << "\nSearching an existing key:\n";
    chaining.search("University of Haripur");
    cout << "\nSearching a missing key:\n";
    chaining.search("Unknown Location");
    cout << "\nDeleting a key:\n";
    chaining.remove("Haripur Public School");
    chaining.display();
    cout << "\nB. LINEAR PROBING\n";
    LinearProbingHashTable probing;
    for (int i = 0; i < KEY_COUNT; i++)
        probing.insert(keys[i]);
    probing.display();
    cout << "\nSearching an existing key:\n";
    probing.search("University of Haripur");
    cout << "\nSearching a missing key:\n";
    probing.search("Unknown Location");
    cout << "\nComparison:\n";
    cout << "Separate chaining stores collided keys in linked lists.\n";
    cout << "Linear probing searches for the next available array slot.\n";
    cout << "Chaining can store multiple keys at one index.\n";
    cout << "Linear probing may create clusters of occupied slots.\n";
}
struct TreeNode {
    int key;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int value) {
        key = value;
        left = nullptr;
        right = nullptr;
    }
};
class BinarySearchTree {
private:
    TreeNode* root;
    TreeNode* insertNode(TreeNode* node, int key) {
        if (node == nullptr)
            return new TreeNode(key);
        if (key < node->key)
            node->left = insertNode(node->left, key);
        else if (key > node->key)
            node->right = insertNode(node->right, key);
        return node;
    }
    bool searchNode(TreeNode* node, int key) {
        if (node == nullptr)
            return false;
        if (node->key == key)
            return true;
        if (key < node->key)
            return searchNode(node->left, key);
        return searchNode(node->right, key);
    }
    void inorder(TreeNode* node) {
        if (node == nullptr)
            return;
        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }
    void preorder(TreeNode* node) {
        if (node == nullptr)
            return;
        cout << node->key << " ";
        preorder(node->left);
        preorder(node->right);
    }
    void postorder(TreeNode* node) {
        if (node == nullptr)
            return;
        postorder(node->left);
        postorder(node->right);
        cout << node->key << " ";
    }
    int height(TreeNode* node) {
        if (node == nullptr)
            return -1;
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);
        return 1 + (leftHeight > rightHeight
                    ? leftHeight : rightHeight);
    }
    TreeNode* minimumNode(TreeNode* node) {
        while (node != nullptr && node->left != nullptr)
            node = node->left;
        return node;
    }
    TreeNode* maximumNode(TreeNode* node) {
        while (node != nullptr && node->right != nullptr)
            node = node->right;
        return node;
    }
    TreeNode* deleteNode(TreeNode* node, int key) {
        if (node == nullptr)
            return nullptr;
        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        } else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        } else {
            if (node->left == nullptr) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            TreeNode* successor = minimumNode(node->right);
            node->key = successor->key;
            node->right = deleteNode(node->right, successor->key);
        }
        return node;
    }
    void displayTree(TreeNode* node, int space) {
        if (node == nullptr)
            return;
        space += 6;
        displayTree(node->right, space);
        cout << '\n';
        for (int i = 6; i < space; i++)
            cout << ' ';
        cout << node->key << '\n';
        displayTree(node->left, space);
    }
    void destroy(TreeNode* node) {
        if (node == nullptr)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
public:
    BinarySearchTree() {
        root = nullptr;
    }
    ~BinarySearchTree() {
        destroy(root);
    }
    void insert(int key) {
        root = insertNode(root, key);
    }
    bool search(int key) {
        return searchNode(root, key);
    }
    void remove(int key) {
        root = deleteNode(root, key);
    }
    void showTraversals() {
        cout << "Inorder: ";
        inorder(root);
        cout << "\nPreorder: ";
        preorder(root);
        cout << "\nPostorder: ";
        postorder(root);
        cout << '\n';
    }
    void showMinMax() {
        if (root == nullptr) {
            cout << "Tree is empty.\n";
            return;
        }
        cout << "Minimum value: "
             << minimumNode(root)->key << '\n';
        cout << "Maximum value: "
             << maximumNode(root)->key << '\n';
    }
    void showHeight() {
        cout << "Tree height (in edges): "
             << height(root) << '\n';
    }
    void display() {
        if (root == nullptr) {
            cout << "Tree is empty.\n";
            return;
        }
        displayTree(root, 0);
        cout << '\n';
    }
};
void runBST() {
    line();
    cout << "PART 2: BINARY SEARCH TREE\n";
    BinarySearchTree bst;
    int keys[KEY_COUNT];
    cout << "\nGenerated keys:\n";
    for (int i = 0; i < KEY_COUNT; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << keys[i] << " ";
        bst.insert(keys[i]);
    }
    cout << "\n\nOriginal BST structure:\n";
    bst.display();
    cout << "\nTree traversals:\n";
    bst.showTraversals();
    cout << "\nMinimum and maximum:\n";
    bst.showMinMax();
    cout << "\nTree height:\n";
    bst.showHeight();
    cout << "\nSearching key_5 = "
         << keys[5] << '\n';
    if (bst.search(keys[5]))
        cout << "Key found in the BST.\n";
    else
        cout << "Key not found in the BST.\n";
    cout << "\nDeleting root key_0 = "
         << keys[0] << '\n';
    bst.remove(keys[0]);
    cout << "\nUpdated BST structure:\n";
    bst.display();
    cout << "Updated inorder traversal: ";
    bst.showTraversals();
}
struct Edge {
    int destination;
    double weight;
    Edge* next;
    Edge(int dest, double w) {
        destination = dest;
        weight = w;
        next = nullptr;
    }
};
class WeightedGraph {
public:
    string locations[LOCATION_COUNT] = {
        "DHQ Hospital Haripur",
        "Haripur Bus Stand",
        "Haripur Main Bazaar",
        "Khalabat Township",
        "Noor Masjid Haripur",
        "TMA Office Haripur",
        "University of Haripur"
    };
private:
    Edge* adjacency[LOCATION_COUNT];
    void addDirectedEdge(int source, int destination, double weight) {
        Edge* newEdge = new Edge(destination, weight);
        newEdge->next = adjacency[source];
        adjacency[source] = newEdge;
    }
    void dfsVisit(int vertex, bool visited[]) {
        visited[vertex] = true;
        cout << locations[vertex] << '\n';
        bool processed[LOCATION_COUNT] = {};
        while (true) {
            int selected = -1;
            Edge* current = adjacency[vertex];
            while (current != nullptr) {
                int neighbor = current->destination;
                if (!visited[neighbor] && !processed[neighbor]) {
                    if (selected == -1 ||
                        locations[neighbor] < locations[selected]) {
                        selected = neighbor;
                    }
                }
                current = current->next;
            }
            if (selected == -1)
                break;
            processed[selected] = true;
            dfsVisit(selected, visited);
        }
    }
public:
    WeightedGraph() {
        for (int i = 0; i < LOCATION_COUNT; i++)
            adjacency[i] = nullptr;
        addUndirectedEdge(0, 1, 1.5);
        addUndirectedEdge(0, 2, 1.2);
        addUndirectedEdge(0, 4, 2.0);
        addUndirectedEdge(1, 2, 0.8);
        addUndirectedEdge(1, 3, 5.0);
        addUndirectedEdge(2, 4, 1.0);
        addUndirectedEdge(2, 5, 1.4);
        addUndirectedEdge(3, 5, 4.5);
        addUndirectedEdge(3, 6, 6.0);
        addUndirectedEdge(4, 5, 1.1);
        addUndirectedEdge(5, 6, 3.5);
    }
    ~WeightedGraph() {
        for (int i = 0; i < LOCATION_COUNT; i++) {
            Edge* current = adjacency[i];
            while (current != nullptr) {
                Edge* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
    void addUndirectedEdge(int source, int destination, double weight) {
        addDirectedEdge(source, destination, weight);
        addDirectedEdge(destination, source, weight);
    }
    Edge* getAdjacency(int vertex) {
        return adjacency[vertex];
    }
    void displayLocations() {
        cout << "\nGRAPH LOCATIONS\n";
        for (int i = 0; i < LOCATION_COUNT; i++)
            cout << i << " -> " << locations[i] << '\n';
    }
    void displayGraph() {
        cout << "\nWEIGHTED ADJACENCY LIST\n";
        for (int i = 0; i < LOCATION_COUNT; i++) {
            cout << locations[i] << " -> ";
            Edge* current = adjacency[i];
            while (current != nullptr) {
                cout << "[" << locations[current->destination]
                     << ", " << current->weight << " km] -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
    }
    void BFS(int start) {
        bool visited[LOCATION_COUNT] = {};
        int queue[LOCATION_COUNT];
        int front = 0;
        int rear = 0;
        visited[start] = true;
        queue[rear++] = start;
        cout << "\nBREADTH FIRST SEARCH (BFS)\n";
        while (front < rear) {
            int vertex = queue[front++];
            cout << locations[vertex] << '\n';
            bool added[LOCATION_COUNT] = {};
            while (true) {
                int selected = -1;
                Edge* current = adjacency[vertex];
                while (current != nullptr) {
                    int neighbor = current->destination;
                    if (!visited[neighbor] && !added[neighbor]) {
                        if (selected == -1 ||
                            locations[neighbor] < locations[selected]) {
                            selected = neighbor;
                        }
                    }
                    current = current->next;
                }
                if (selected == -1)
                    break;
                added[selected] = true;
                visited[selected] = true;
                queue[rear++] = selected;
            }
        }
    }
    void DFS(int start) {
        bool visited[LOCATION_COUNT] = {};
        cout << "\nDEPTH FIRST SEARCH (DFS)\n";
        dfsVisit(start, visited);
    }
};
struct HeapNode {
    double distance;
    int vertex;
};
class MinHeap {
private:
    HeapNode heap[200];
    int heapSize;
    bool smaller(const HeapNode& a, const HeapNode& b) {
        if (a.distance == b.distance)
            return a.vertex < b.vertex;
        return a.distance < b.distance;
    }
    void swapNodes(int a, int b) {
        HeapNode temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (smaller(heap[index], heap[parent])) {
                swapNodes(index, parent);
                index = parent;
            } else {
                break;
            }
        }
    }
    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;
            if (left < heapSize && smaller(heap[left], heap[smallest]))
                smallest = left;
            if (right < heapSize && smaller(heap[right], heap[smallest]))
                smallest = right;
            if (smallest == index)
                break;
            swapNodes(index, smallest);
            index = smallest;
        }
    }
public:
    MinHeap() {
        heapSize = 0;
    }
    bool isEmpty() {
        return heapSize == 0;
    }
    void insert(double distance, int vertex) {
        if (heapSize >= 200) {
            cout << "Heap capacity reached.\n";
            return;
        }
        heap[heapSize].distance = distance;
        heap[heapSize].vertex = vertex;
        heapifyUp(heapSize);
        heapSize++;
    }
    HeapNode extractMin() {
        HeapNode result = heap[0];
        heap[0] = heap[heapSize - 1];
        heapSize--;
        if (heapSize > 0)
            heapifyDown(0);
        return result;
    }
    void display() {
        cout << "Heap array: ";
        for (int i = 0; i < heapSize; i++) {
            cout << "(" << heap[i].vertex
                 << ", " << heap[i].distance << ") ";
        }
        if (heapSize == 0)
            cout << "EMPTY";
        cout << '\n';
    }
};
void showHeapOperation(
    MinHeap& heap,
    int& operationCount,
    const string& operationName) {
    operationCount++;
    if (operationCount <= 5) {
        cout << "\nHeap operation " << operationCount
             << ": " << operationName << '\n';
        heap.display();
    }
}
void runDijkstra(WeightedGraph& graph) {
    line();
    cout << "PART 4: DIJKSTRA SHORTEST PATH\n";
    double distance[LOCATION_COUNT];
    int predecessor[LOCATION_COUNT];
    for (int i = 0; i < LOCATION_COUNT; i++) {
        distance[i] = 1e18;
        predecessor[i] = -1;
    }
    MinHeap heap;
    int operationCount = 0;
    distance[START_VERTEX] = 0;
    heap.insert(0, START_VERTEX);
    showHeapOperation(heap, operationCount, "Initial insert");
    while (!heap.isEmpty()) {
        HeapNode current = heap.extractMin();
        showHeapOperation(heap, operationCount, "Extract minimum");
        int vertex = current.vertex;
        if (current.distance > distance[vertex])
            continue;
        Edge* edge = graph.getAdjacency(vertex);
        while (edge != nullptr) {
            int neighbor = edge->destination;
            double newDistance = distance[vertex] + edge->weight;
            if (newDistance < distance[neighbor]) {
                distance[neighbor] = newDistance;
                predecessor[neighbor] = vertex;
                heap.insert(newDistance, neighbor);
                showHeapOperation(heap, operationCount, "Insert updated distance");
            }
            edge = edge->next;
        }
    }
    cout << "\nSHORTEST DISTANCES FROM START LOCATION\n";
    for (int i = 0; i < LOCATION_COUNT; i++) {
        cout << graph.locations[i] << " : ";
        if (distance[i] >= 1e18)
            cout << "Unreachable\n";
        else
            cout << fixed << setprecision(2)
                 << distance[i] << " km\n";
    }
    cout << "\nPERSONALIZED DESTINATION PATH\n";
    cout << "Start: " << graph.locations[START_VERTEX] << '\n';
    cout << "Destination: " << graph.locations[DEST_VERTEX] << '\n';
    if (distance[DEST_VERTEX] >= 1e18) {
        cout << "Destination is unreachable.\n";
    } else {
        int path[LOCATION_COUNT];
        int pathSize = 0;
        int current = DEST_VERTEX;
        while (current != -1 && pathSize < LOCATION_COUNT) {
            path[pathSize++] = current;
            current = predecessor[current];
        }
        cout << "Path: ";
        for (int i = pathSize - 1; i >= 0; i--) {
            cout << graph.locations[path[i]];
            if (i > 0)
                cout << " -> ";
        }
        cout << "\nTotal distance: "
             << fixed << setprecision(2)
             << distance[DEST_VERTEX] << " km\n";
    }
    cout << "\nMin-heap explanation:\n";
    cout << "A min-heap keeps the smallest tentative distance at its root.\n";
    cout << "Dijkstra extracts the nearest unprocessed location first.\n";
    cout << "Insertion and extraction take O(log V) time.\n";
    cout << "It makes shortest-path processing efficient.\n";
}
class CourseGraph {
private:
    string courses[COURSE_COUNT] = {
        "Programming Fundamentals",
        "Object Oriented Programming",
        "Data Structures",
        "Database Systems",
        "Algorithms",
        "Software Engineering"
    };
    int adjacency[COURSE_COUNT][COURSE_COUNT];
    int indegree[COURSE_COUNT];
public:
    CourseGraph() {
        for (int i = 0; i < COURSE_COUNT; i++) {
            indegree[i] = 0;
            for (int j = 0; j < COURSE_COUNT; j++)
                adjacency[i][j] = 0;
        }
        addEdge(0, 1);
        addEdge(0, 2);
        addEdge(1, 2);
        addEdge(1, 3);
        addEdge(2, 4);
        addEdge(3, 4);
        addEdge(4, 5);
    }
    void addEdge(int source, int destination) {
        if (adjacency[source][destination] == 0) {
            adjacency[source][destination] = 1;
            indegree[destination]++;
        }
    }
    void displayGraph() {
        cout << "\nCOURSE DEPENDENCY GRAPH\n";
        for (int i = 0; i < COURSE_COUNT; i++) {
            cout << courses[i] << " -> ";
            for (int j = 0; j < COURSE_COUNT; j++) {
                if (adjacency[i][j])
                    cout << courses[j] << " | ";
            }
            cout << '\n';
        }
    }
    bool topologicalSort() {
        int temporaryIndegree[COURSE_COUNT];
        for (int i = 0; i < COURSE_COUNT; i++)
            temporaryIndegree[i] = indegree[i];
        int queue[COURSE_COUNT];
        int front = 0;
        int rear = 0;
        cout << "\nInitial indegrees:\n";
        for (int i = 0; i < COURSE_COUNT; i++) {
            cout << courses[i] << " : "
                 << temporaryIndegree[i] << '\n';
            if (temporaryIndegree[i] == 0)
                queue[rear++] = i;
        }
        cout << "\nKahn's Algorithm:\n";
        int processed = 0;
        while (front < rear) {
            int vertex = queue[front++];
            cout << "Processed: " << courses[vertex] << '\n';
            processed++;
            for (int neighbor = 0; neighbor < COURSE_COUNT; neighbor++) {
                if (adjacency[vertex][neighbor]) {
                    temporaryIndegree[neighbor]--;
                    cout << "Updated indegree of "
                         << courses[neighbor] << " = "
                         << temporaryIndegree[neighbor] << '\n';
                    if (temporaryIndegree[neighbor] == 0)
                        queue[rear++] = neighbor;
                }
            }
        }
        if (processed != COURSE_COUNT) {
            cout << "\nCycle detected! Topological ordering is impossible.\n";
            return false;
        }
        cout << "\nTopological sorting completed successfully.\n";
        cout << "All " << COURSE_COUNT
             << " courses were processed. No cycle exists.\n";
        return true;
    }
    void addReverseEdgeAndCheckCycle() {
        cout << "\nAdding reverse edge to create a cycle:\n";
        cout << "Original edge: Programming Fundamentals -> OOP\n";
        cout << "New reverse edge: OOP -> Programming Fundamentals\n";
        addEdge(1, 0);
        cout << "\nRunning Kahn's algorithm again:\n";
        topologicalSort();
    }
};
void runTopologicalSort() {
    line();
    cout << "PART 5: TOPOLOGICAL SORTING AND CYCLE DETECTION\n";
    CourseGraph courses;
    courses.displayGraph();
    cout << "\nFIRST RUN: ACYCLIC GRAPH\n";
    courses.topologicalSort();
    cout << "\nSECOND RUN: GRAPH AFTER ADDING REVERSE EDGE\n";
    courses.addReverseEdgeAndCheckCycle();
}
void runCompleteAssignment() {
    showParameters();
    runHashing();
    runBST();
    WeightedGraph graph;
    line();
    cout << "PART 3: GRAPH TRAVERSAL\n";
    graph.displayLocations();
    graph.displayGraph();
    graph.BFS(START_VERTEX);
    graph.DFS(START_VERTEX);
    runDijkstra(graph);
    runTopologicalSort();
}
int main() {
    showBanner();
    int choice;
    do {
        cout << "\n\n========== ASSIGNMENT 4 MAIN MENU ==========\n";
        cout << "1. Hashing (Chaining and Linear Probing)\n";
        cout << "2. Binary Search Tree\n";
        cout << "3. Graph, BFS and DFS\n";
        cout << "4. Dijkstra and Min-Heap\n";
        cout << "5. Topological Sorting and Cycle Detection\n";
        cout << "6. Display Personalized Parameters\n";
        cout << "7. Run Complete Assignment\n";
        cout << "0. Exit\n";
        cout << "============================================\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }
        switch (choice) {
        case 1:
            runHashing();
            break;
        case 2:
            runBST();
            break;
        case 3: {
            WeightedGraph graph;
            line();
            cout << "PART 3: GRAPH, BFS AND DFS\n";
            graph.displayLocations();
            graph.displayGraph();
            graph.BFS(START_VERTEX);
            graph.DFS(START_VERTEX);
            break;
        }
        case 4: {
            WeightedGraph graph;
            runDijkstra(graph);
            break;
        }
        case 5:
            runTopologicalSort();
            break;
        case 6:
            showParameters();
            break;
        case 7:
            runCompleteAssignment();
            break;
        case 0:
            cout << "\nExiting Assignment 4. Thank you!\n";
            break;
        default:
            cout << "\nInvalid choice. Please try again.\n";
        }
    } while (choice != 0);
    return 0;
}
