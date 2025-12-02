#include <iostream>
#include <stdexcept>
#include <random>
#include <string>
#include <utility>
#include <limits>

using namespace std;

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        Node(T data) : data(data), next(nullptr), prev(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size;

public:
    // 1 Constructor
    LinkedList() : head(nullptr), tail(nullptr), size(0) {}

    // 2 Copy constructor
    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), size(0) {
        Node* current = other.head;
        while (current != nullptr) {
            push_tail(current->data);
            current = current->next;
        }
    }

    // 3 Constructor, random fill
    LinkedList(size_t count, T min_val, T max_val) : head(nullptr), tail(nullptr), size(0) {
        if (count == 0) return;

        random_device rd;
        mt19937 gen(rd());

        if constexpr (is_integral_v<T>) {
            uniform_int_distribution<T> dist(min_val, max_val);
            for (size_t i = 0; i < count; ++i) {
                push_tail(dist(gen));
            }
        }
        else if constexpr (is_floating_point_v<T>) {
            uniform_real_distribution<T> dist(min_val, max_val);
            for (size_t i = 0; i < count; ++i) {
                push_tail(dist(gen));
            }
        }
    }

    // 4 Destructor
    ~LinkedList() {
        clear();
    }

    // 5 Assigment operator
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            Node* current = other.head;
            while (current != nullptr) {
                push_tail(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    // 6 Add element to tail
    void push_tail(const T& value) {
        Node* new_node = new Node(value);
        if (head == nullptr) {
            head = tail = new_node;
        }
        else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        ++size;
    }

    // 7 Add list to tail
    void push_tail(const LinkedList& other) {
        Node* current = other.head;
        while (current != nullptr) {
            push_tail(current->data);
            current = current->next;
        }
    }

    // 8 Add element to head
    void push_head(const T& value) {
        Node* new_node = new Node(value);
        if (head == nullptr) {
            head = tail = new_node;
        }
        else {
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
        ++size;
    }

    // 9 Add list to head
    void push_head(const LinkedList& other) {
        Node* current = other.tail;
        while (current != nullptr) {
            push_head(current->data);
            current = current->prev;
        }
    }

    // 10 Remove element from head
    void pop_head() {
        if (head == nullptr) {
            throw runtime_error("Cannot pop from an empty list");
        }
        Node* temp = head;
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }
        delete temp;
        --size;
    }

    // 11 Remove element from tail
    void pop_tail() {
        if (tail == nullptr) {
            throw runtime_error("Cannot pop from an empty list");
        }
        Node* temp = tail;
        tail = tail->prev;
        if (tail != nullptr) {
            tail->next = nullptr;
        }
        else {
            head = nullptr;
        }
        delete temp;
        --size;
    }

    // 12 Remove all nodes with set value
    void delete_node(const T& value) {
        Node* current = head;
        while (current != nullptr) {
            Node* next_node = current->next;
            if (current->data == value) {
                if (current->prev != nullptr) {
                    current->prev->next = current->next;
                }
                else {
                    head = current->next;
                }
                if (current->next != nullptr) {
                    current->next->prev = current->prev;
                }
                else {
                    tail = current->prev;
                }
                delete current;
                --size;
            }
            current = next_node;
        }
    }

    // 13 Functor operator (write)
    T& operator[](size_t index) {
        return get_node(index)->data;
    }

    // 14 Functor operator const (read)
    const T& operator[](size_t index) const {
        return get_node(index)->data;
    }

    // Utility
    size_t get_size() const { return size; }
    bool is_empty() const { return size == 0; }

    // Print list
    void print() const {
        Node* current = head;
        cout << "[";
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) {
                cout << " - ";
            }
            current = current->next;
        }
        cout << "]" << endl;
    }

private:
    // Private method to clear list
    void clear() {
        while (head != nullptr) {
            pop_head();
        }
    }

    // Private method to get element by index
    Node* get_node(size_t index) const {
        if (index >= size) {
            throw out_of_range("Index is out of range");
        }
        Node* current = head;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current;
    }
};

// --- TASK 7 BASIC LEVEL ---
void run_playlist(const LinkedList<string>& playlist) {
    if (playlist.is_empty()) {
        cout << "Playlist is empty. Nothing to play." << endl;
        return;
    }

    size_t current_index = 0;
    bool shuffle_mode = false;
    char command = '\0';

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<size_t> dist(0, playlist.get_size() - 1);

    cout << "\n--- Music Playlist Started ---" << endl;

    while (command != 'q') {
        cout << "\n------------------------------------" << endl;
        cout << "Mode: " << (shuffle_mode ? "Shuffle" : "Normal") << endl;
        cout << "Now Playing: " << playlist[current_index] << endl;
        cout << "------------------------------------" << endl;
        cout << "Commands: (n)ext, (p)revious, (s)huffle mode, (q)uit" << endl;
        cout << "> ";
        cin >> command;

        switch (command) {
        case 'n':
            if (shuffle_mode) {
                current_index = dist(gen);
            }
            else {
                current_index = (current_index + 1) % playlist.get_size();
            }
            break;
        case 'p':
            if (shuffle_mode) {
                current_index = dist(gen);
            }
            else {
                if (current_index == 0) {
                    current_index = playlist.get_size() - 1;
                }
                else {
                    --current_index;
                }
            }
            break;
        case 's':
            shuffle_mode = !shuffle_mode;
            cout << "Shuffle mode " << (shuffle_mode ? "ON" : "OFF") << "." << endl;
            break;
        case 'q':
            cout << "Closing playlist..." << endl;
            break;
        default:
            cout << "Unknown command." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }
}


int main() {
    try {
        cout << "=== Demonstrating LinkedList ===" << endl;

        LinkedList<int> list1;
        list1.push_tail(10);
        list1.push_tail(20);
        list1.push_head(0);
        list1.push_tail(30);
        cout << "List 1 after pushes: ";
        list1.print(); // [0 - 10 - 20 - 30]

        // Copy constructor
        LinkedList<int> list2 = list1;
        cout << "List 2 (copy of List 1): ";
        list2.print();

        // Assigment operator
        LinkedList<int> list3;
        list3 = list1;
        cout << "List 3 (assigned from List 1): ";
        list3.print();

        // Functor operator (write and read)
        cout << "Element at index 2 of List 1: " << list1[2] << endl;
        list1[2] = 25;
        cout << "List 1 after modification list1[2] = 25: ";
        list1.print(); // [0 - 10 - 25 - 30]

        // pop_head pop_tail
        list1.pop_head();
        list1.pop_tail();
        cout << "List 1 after pop_head and pop_tail: ";
        list1.print(); // [10 - 25]

        // Constructor, random fill
        LinkedList<int> random_list(5, 1, 100);
        cout << "Random list of 5 elements (1-100): ";
        random_list.print();

        // Add list to list
        list1.push_tail(random_list);
        cout << "List 1 after pushing tail of random_list: ";
        list1.print();

        list1.push_head(list2);
        cout << "List 1 after pushing head of list2: ";
        list1.print();

        // Remove all nodes with set value
        list1.push_tail(10);
        list1.push_tail(10);
        cout << "List 1 before deleting all 10s: ";
        list1.print();
        list1.delete_node(10);
        cout << "List 1 after deleting all 10s: ";
        list1.print();

        // Exeption test
        cout << "\n=== Testing Exception ===" << endl;
        try {
            cout << "Accessing out of bounds index..." << endl;
            list1[999] = 5;
        }
        catch (const out_of_range& e) {
            cout << "Successfully caught exception: " << e.what() << endl;
        }

        LinkedList<int> empty_list;
        try {
            cout << "Popping from empty list..." << endl;
            empty_list.pop_tail();
        }
        catch (const runtime_error& e) {
            cout << "Successfully caught exception: " << e.what() << endl;
        }

        // --- Playlist demo ---
        LinkedList<string> my_playlist;
        my_playlist.push_tail("1 - 1");
        my_playlist.push_tail("2 - 2");
        my_playlist.push_tail("3 - 3");
        my_playlist.push_tail("4 - 4");
        my_playlist.push_tail("5 - 5");

        run_playlist(my_playlist);

    }
    catch (const exception& e) {
        cerr << "An unexpected error occurred: " << e.what() << endl;
        return 1;
    }

    return 0;
}
