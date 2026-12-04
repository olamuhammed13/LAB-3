
//LAB 3: Apply Bubble Sorting, Selection Sorting, Binary Search on Linked List

#include <iostream>

using namespace std;


//Swap by reference
void Swap(int& x, int& y)
{
    int temp;
    temp =x;
    x=y;
    y=temp;
}

class Node
{
public:
    Node* prev;
    Node* next;
    int data;
    Node(int data)
    {
        this->data = data;
        this->next = NULL;
        this->prev = NULL;
    }
};

class LinkedList
{
    Node* head;
    Node* tail;
    int index;

public:
    //Parameterless Constructor
    LinkedList()
    {
        head = tail = NULL;
        index = -1;
    }

    //  Destructor
    ~LinkedList()
    {
        Node* current = head;
        Node* currentold = NULL;
        while (current != NULL)
        {
            currentold = current;
            current = current->next;
            removeNode(currentold->data);
        }
        head = tail = NULL;
    }

    void add(int data)
    {
        Node* node = new Node(data);
        index = index + 1;
        if (head == NULL)
        {
            head = tail = node;
        }
        else
        {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }

    void display()
    {
        Node* current = head;
        if (current == NULL)
        {
            cout << "Linked list Empty" << endl;
            return;
        }
        while (current != NULL)
        {
            cout << current->data << "\t";
            current = current->next;
        }
        cout << endl;
    }

    bool searchNodeBydata(int data)
    {
        Node* node = getNodeUsingData(data);
        return node != NULL;
    }

    void removeNode(int data)
    {
        Node* node = getNodeUsingData(data);
        if (node == NULL)
        {
            cout << "Element Not found to delete" << endl;
            return;
        }
        index = index - 1;
        if (node == head)
        {
            if (tail == node)
            {
                tail = head = NULL;
            }
            else
            {
                head = head->next;
                head->prev = NULL;
            }
        }
        else if (node == tail)
        {
            tail = node->prev;
            tail->next = NULL;
        }
        else
        {
            Node* C = node->next;
            Node* B = node->prev;
            C->prev = B;
            B->next = C;
        }
        delete node;
    }


    //1- insert node after given node
//        void InsertAfter(int data, int afterData);
    void InsertAfter(int data, int afterData)
    {
        Node* target = getNodeUsingData(afterData);
        if (target == NULL)
        {
            cout << "Node " << afterData << " not found, cannot insert after it" << endl;
            return;
        }


        if (target == tail)
        {
            add(data);
            return;
        }

        Node* newNode = new Node(data);
        Node* nextNode = target->next;

        newNode->prev = target;
        newNode->next = nextNode;
        target->next = newNode;
        nextNode->prev = newNode;

        index = index + 1;
    }

    // 2- insert node before given node
//	void InsertBefore(int data, int beforeData);
    void InsertBefore(int data, int beforeData)
    {
        Node* target = getNodeUsingData(beforeData);
        if (target == NULL)
        {
            cout << "Node " << beforeData << " not found, cannot insert before it" << endl;
            return;
        }

        Node* newNode = new Node(data);


        if (target == head)
        {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }


        else
        {
            Node* previousNode = target->prev;

            newNode->next = target;
            newNode->prev = previousNode;
            previousNode->next = newNode;
            target->prev = newNode;
        }

        index = index + 1;
    }

    //3- get number of nodes
//        int GetCount();
    int GetCount()
    {
        return index + 1;
    }

   // 4- get data in the given
    //   4.a- int GetDataByIndex(int index);
    int GetDataByIndex(int i)
    {
        if (i < 0 || i > index)
        {
            cout << "Index " << i << " out of range" << endl;
            return -1;
        }
        Node* current = head;
        for (int k = 0; k < i; k++)
        {
            current = current->next;
        }
        return current->data;
    }

    //4.b- Overloading Operator for []
    int operator[](int i)
    {
        return GetDataByIndex(i);
    }


    //Bubble Sort
    void BubbleSort()
    {
    int Size= GetCount();

    //if the linkedlist is empty or have one element
    if (head ==tail)
        return;
    for(int Counter=0;Counter<Size-1;Counter++)
    {
        int Flag=0;
        Node* curr = head;
        for(int i=0;i<Size-1-Counter;i++)
        {

            if(curr->data > curr->next->data)
            {
                Swap(curr->data,curr->next->data);
                Flag=1;
            }
            curr = curr->next;
        }
        if (Flag==0)
            break;
    }
    }

    //Selection Sort
    void SelectionSort()
    {
    if (head == tail)
        return;

    for (Node* i = head; i->next != NULL; i = i->next)
    {
        Node* min = i;

        for (Node* j = i->next; j != NULL; j = j->next)
        {
            if (j->data < min->data)
                min = j;
        }

        Swap(i->data, min->data);
    }
    }


    //Binary Search
    int BinarySearch(int Target)
    {
    int low = 0;
    int high = GetCount() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        int midValue = GetDataByIndex(mid);

        if (midValue == Target)
            return mid;
        else if (midValue < Target)
            low = mid + 1;
        else
            high = mid - 1;
    }

    //Not Found
    return -1;
    }


private:
    Node* getNodeUsingData(int data)
    {
        Node* current = head;
        while (current != NULL)
        {
            if (current->data == data)
                return current;
            current = current->next;
        }
        return NULL;
    }

};




int main()
{
    LinkedList l;
    l.add(4);
    l.add(3);
    l.add(2);
    l.add(1);


    cout<<"List 1:"<<endl;
    l.display();      // 4 3 2 1
    l.BubbleSort();
    cout<<"\nBUBBLE SORT"<<endl;
    l.display();      // 1 2 3 4

    l.removeNode(1);
    l.removeNode(2);
    l.removeNode(3);
    l.removeNode(4);

    l.add(40);
    l.add(30);
    l.add(20);
    l.add(10);

    cout<<"\n\nList :"<<endl;
    l.display();          // 40 30 20 10
    l.SelectionSort();
    cout<<"\nSELECTION SORT"<<endl;
    l.display();          // 10 20 30 40


    cout<<"\n\nBinary Search"<<endl;
    cout << l.BinarySearch(30) << endl;   // 2
    cout << l.BinarySearch(9) << endl;   // -1


    return 0;
}
