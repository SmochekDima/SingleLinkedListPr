#include <iostream>
using namespace std;

template<typename T_data>
class List {

    struct Node {
        Node* prev;
        T_data value;
        Node* next;
        Node(Node* prev, T_data value, Node* next) :prev(prev), value(value), next(next) {}

    };


    Node* head;
    Node* tail;
public:
    List()
    {
        head = nullptr;
        tail = nullptr;
    }
    bool IsEmpty()
    {
        return head == nullptr;
    }
    void AddToHead(T_data value) {
        Node* newNode = new Node(nullptr, value, head);

        if (IsEmpty())
        {
            head = tail = newNode;
        }
        head->prev = newNode;
        head = newNode;
    }
    void AddToTAil(T_data value)
    {
        Node* newNode = new Node(tail, value, nullptr);

        if (head == nullptr)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }
    void DeleteFromHead() {
        if (IsEmpty()) return;
        if (head == tail) {
            delete head;
            tail = nullptr;
        }
        else {
            head = head->next;
            delete head->prev;
            head->prev = nullptr;
        }
    }
    void DeleteFromTail()
    {
        if (IsEmpty()) return;
        if (head->next == nullptr)
        {
            delete head;
            head = nullptr;
        }
        else {
            tail = tail->prev;
            delete tail->next;
            tail->next = nullptr;

        }
    }
    T_data getElement(int pos)//3
    {
        Node* current = head;
        int i = 1;

        while (current != nullptr)
        {
            if (pos == i) return current->value;
            current = current->next;
            i++;
        }
    }
    T_data operator[](int pos)//3
    {
        Node* current = head;
        int i = 1;

        while (current != nullptr)
        {
            if (pos == i) return current->value;
            current = current->next;
            i++;
        }
    }
    void PrintList()
    {
        /* Node* current = head;
         while (current != nullptr)
         {
             cout << current->value << " ";
             current = current->next;
         }*/


        for (Node* i = head; i != nullptr; i = i->next)
        {
            cout << i->value << " ";
        }
        cout << endl;
    }
    ~List()
    {
        Node* current = nullptr;
        while (head != nullptr) {
            current = head;
            head = head->next;
            delete current;
        }
    }
};

struct Vagon {
    int number;
    int places;
    int passangers;
};
class Train
{
    string model;
    int countVagons;
    List<Vagon> vagons;
public:
    Train()
    {
        model = "";
        countVagons = 0;
    }
    Train(string model) {
        this->model = model;
        countVagons = 0;
    }
    void AddVagonToHead(Vagon v) {
        vagons.AddToHead(v);
        countVagons++;
    }
    void AddVagonToTail(Vagon v) {
        vagons.AddToTAil(v);
        countVagons++;
    }
    void DeleteVagonFromHead() {
        if (countVagons > 0) {
            vagons.DeleteFromHead();
            countVagons--;
        }
    }
    void DeleteVagonFromTail() {
        if (countVagons > 0) {
            vagons.DeleteFromTail();
            countVagons--;
        }
    }
    void Show() {
        cout << "Model: " << model << endl;
        cout << "Count vagons: " << countVagons << endl;
        for (int i = 1; i <= countVagons; i++) {
            Vagon v = vagons.getElement(i);
            cout << "Vagon #" << v.number<<endl;
            cout << "Places: " << v.places << endl;
            cout << "Passangers: " << v.passangers << endl;
        }
    }
};
int main()
{
    Train t("Intercity");

    Vagon v1 = { 1, 50, 45 };
    Vagon v2 = { 2, 60, 58 };

    t.AddVagonToTail(v1);
    t.AddVagonToTail(v2);
    t.Show();
    cout << endl;
    cout << "========================================================"<<endl;
    cout << endl;
    t.DeleteVagonFromTail();
    t.Show();
}