#include <iostream>

using namespace std;

template <typename T>
void hoanDoi(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

template <typename T>
class Node {
public:
    T data;
    Node<T>* next;

    Node(const T& val) : data(val), next(nullptr) {}
    Node(const T& val, Node<T>* nxt) : data(val), next(nxt) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

public:
    class Iterator {
    private:
        Node<T>* current;
    public:
        Iterator(Node<T>* node = nullptr) : current(node) {}

        T& operator*() { return current->data; }
        const T& operator*() const { return current->data; }
        T* operator->() { return &(current->data); }
        const T* operator->() const { return &(current->data); }

        Iterator& operator++() {
            if (current != nullptr) current = current->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            if (current != nullptr) current = current->next;
            return temp;
        }

        bool operator==(const Iterator& other) const { return current == other.current; }
        bool operator!=(const Iterator& other) const { return current != other.current; }

        Node<T>* getNode() const { return current; }
    };

    class ConstIterator {
    private:
        const Node<T>* current;
    public:
        ConstIterator(const Node<T>* node = nullptr) : current(node) {}

        const T& operator*() const { return current->data; }
        const T* operator->() const { return &(current->data); }

        ConstIterator& operator++() {
            if (current != nullptr) current = current->next;
            return *this;
        }

        ConstIterator operator++(int) {
            ConstIterator temp = *this;
            if (current != nullptr) current = current->next;
            return temp;
        }

        bool operator==(const ConstIterator& other) const { return current == other.current; }
        bool operator!=(const ConstIterator& other) const { return current != other.current; }

        const Node<T>* getNode() const { return current; }
    };

    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    LinkedList(const LinkedList<T>& other) : head(nullptr), tail(nullptr), count(0) {
        Node<T>* cur = other.head;
        while (cur != nullptr) {
            push_back(cur->data);
            cur = cur->next;
        }
    }

    LinkedList(LinkedList<T>&& other) noexcept : head(other.head), tail(other.tail), count(other.count) {
        other.head = nullptr;
        other.tail = nullptr;
        other.count = 0;
    }

    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this != &other) {
            clear();
            Node<T>* cur = other.head;
            while (cur != nullptr) {
                push_back(cur->data);
                cur = cur->next;
            }
        }
        return *this;
    }

    LinkedList<T>& operator=(LinkedList<T>&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            count = other.count;
            other.head = nullptr;
            other.tail = nullptr;
            other.count = 0;
        }
        return *this;
    }

    ~LinkedList() {
        clear();
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }

    void push_back(const T& val) {
        Node<T>* newNode = new Node<T>(val);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    void clear() {
        Node<T>* cur = head;
        while (cur != nullptr) {
            Node<T>* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
        head = tail = nullptr;
        count = 0;
    }

    T& operator[](int index) {
        if (index < 0 || index >= count) {
            throw LoiVuotKhoang("Chi so vuot qua pham vi danh sach lien ket!");
        }
        Node<T>* cur = head;
        for (int i = 0; i < index; ++i) {
            cur = cur->next;
        }
        return cur->data;
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= count) {
            throw LoiVuotKhoang("Chi so vuot qua pham vi danh sach lien ket!");
        }
        Node<T>* cur = head;
        for (int i = 0; i < index; ++i) {
            cur = cur->next;
        }
        return cur->data;
    }

    Iterator erase(Iterator it) {
        Node<T>* target = it.getNode();
        if (target == nullptr || head == nullptr) return end();

        Node<T>* nextNode = target->next;

        if (target == head) {
            head = head->next;
            if (head == nullptr) tail = nullptr;
            delete target;
            count--;
            return Iterator(nextNode);
        }

        Node<T>* prev = head;
        while (prev != nullptr && prev->next != target) {
            prev = prev->next;
        }

        if (prev != nullptr) {
            prev->next = target->next;
            if (target == tail) tail = prev;
            delete target;
            count--;
            return Iterator(nextNode);
        }

        return end();
    }

    template <typename Compare>
    void sort(Compare cmp) {
        if (head == nullptr || head->next == nullptr) return;

        for (Node<T>* i = head; i->next != nullptr; i = i->next) {
            for (Node<T>* j = i->next; j != nullptr; j = j->next) {
                if (cmp(j->data, i->data)) {
                    hoanDoi(i->data, j->data);
                }
            }
        }
    }

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }

    ConstIterator begin() const { return ConstIterator(head); }
    ConstIterator end() const { return ConstIterator(nullptr); }
};
