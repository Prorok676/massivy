#include <iostream>
#include <stdexcept>
#include <windows.h>
class LinkedList 
{
private:
    struct Node 
    {
        int data;
        Node* next;

        Node(int val) : data(val), next(nullptr) {}
    };

    Node* head;

public:
    LinkedList() : head(nullptr) {}

    // Деструктор для очистки памяти
    ~LinkedList() 
    {
        Node* current = head;
        while (current != nullptr)
        {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }

    // Добавление элемента в начало
    void pushFront(int data) 
    {
        Node* newNode = new Node(data);
        newNode->next = head;
        head = newNode;
    }

    // Добавление элемента в конец
    void pushBack(int data) 
    {
        Node* newNode = new Node(data);
        if (head == nullptr) 
        {
            head = newNode;
            return;
        }

        Node* current = head;
        while (current->next != nullptr) 
        {
            current = current->next;
        }
        current->next = newNode;
    }

    // Удаление первого элемента
    void popFront() 
    {
        if (head == nullptr) 
        {
            throw std::out_of_range("List is empty");
        }
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    // Удаление элемента по значению (первого вхождения)
    void remove(int data) 
    {
        if (head == nullptr) 
        {
            return;
        }

        if (head->data == data) 
        {
            popFront();
            return;
        }

        Node* current = head;
        while (current->next != nullptr && current->next->data != data) 
        {
            current = current->next;
        }

        if (current->next != nullptr) 
        {
            Node* temp = current->next;
            current->next = current->next->next;
            delete temp;
        }
    }

    // Вывод списка
    void display() const 
    {
        Node* current = head;
        while (current != nullptr) 
        {
            std::cout << current->data << " -> ";
            current = current->next;
        }
        std::cout << "nullptr" << std::endl;
    }
};

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    LinkedList list;

    std::cout << "Добавление элементов: " << std::endl;
    list.pushFront(10);  // 10 -> nullptr
    list.pushBack(20);   // 10 -> 20 -> nullptr
    list.pushFront(5);   // 5 -> 10 -> 20 -> nullptr
    list.pushBack(30);   // 5 -> 10 -> 20 -> 30 -> nullptr
    list.display(); // 5 -> 10 -> 20 -> 30 -> nullptr

    std::cout << "\nУдаление первого элемента (5): " << std::endl;
    list.popFront();
    list.display(); // 10 -> 20 -> 30 -> nullptr

    std::cout << "\nПовторное добавление 10 элементов для проверки удаления: " << std::endl;
    list.pushFront(10); // 10 -> 10 -> 20 -> 30 -> nullptr
    list.display();

    std::cout << "\nУдаление первых 10: " << std::endl;
    list.remove(10);
    list.display(); // 10 -> 20 -> 30 -> nullptr

    std::cout << "\nУдаление 20: " << std::endl;
    list.remove(20);
    list.display(); // 10 -> 30 -> nullptr

    std::cout << "\nУдаление 30: " << std::endl;
    list.remove(30);
    list.display(); // 10 -> nullptr

    std::cout << "\nУдаление 10: " << std::endl;
    list.popFront();
    list.display(); // nullptr

    // list очистится автоматически при выходе из main благодаря деструктору.

    return 0;
}