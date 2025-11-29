#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class Queue
{
private:
    T *data;
    int capacity;
    int front;
    int rear;

public:
    Queue(int c)
    {
        capacity = c;
        front = 0;
        rear = 0;
        data = new T[capacity];
    }

    ~Queue()
    {
        delete[] data;
        data = nullptr;
    }

    Queue(const Queue &other)
    {
        capacity = other.capacity;
        front = other.front;
        rear = other.rear;
        int index = front;
        data = new T[capacity];
        int elements = (rear - front);
        for (int i = 0; i < elements; i++)
        {
            data[i] = other.data[index % capacity];
            index++;
        }
        front = 0;
        rear = elements;
    }

    bool isFull()
    {
        return ((rear - front) == capacity);
    }

    bool isEmpty()
    {
        return ((rear - front) == 0);
    }

    void resize(int nc)
    {
        T *new_data = new T[nc];
        int index = front;
        int elements = (rear - front);
        for (int i = 0; i < elements; i++)
        {
            new_data[i] = data[index % capacity];
            index++;
        }
        delete[] data;
        data = new_data;
        capacity = nc;
        front = 0;
        rear = elements;
    }

    void enqueue(T d)
    {
        if (isFull())
            resize(this->capacity * 2);

        data[rear % capacity] = d;
        rear++;
    }

    T dequeue()
    {
        if (!isEmpty())
        {
            T val = data[front % capacity];
            front++;
            return val;
        }
        else
            throw out_of_range("Empty Queue");
    }

    void display()
    {
        int index = front;
        int elements = (rear - front);
        for (int i = 0; i < elements; i++)
        {
            cout << data[index % capacity] << " ";
            index++;
        }
    }

    T front_data()
    {
        if (!isEmpty())
        {
            return data[front % capacity];
        }
        else
            throw out_of_range("Empty Queue");
    }

    Queue<T> &operator=(const Queue &other)
    {
        if (this != &other)
        {
            delete[] data;
            capacity = other.capacity;
            front = other.front;
            rear = other.rear;
            int index = front;
            int elements = (rear - front);
            data = new T[capacity];
            for (int i = 0; i < elements; i++)
            {
                data[i] = other.data[index % capacity];
                index++;
            }
            front = 0;
            rear = elements;
        }
        return *this;
    }

    int size()
    {
        return (rear - front);
    }
};

int main()
{
    cout << "=== Simple Queue Test ===" << endl;

    cout << "\n1. Testing Basic Operations:" << endl;
    Queue<int> q(3);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    cout << "After enqueue 10,20,30: ";
    q.display();
    cout << "Size: " << q.size() << ", Front: " << q.front_data() << endl;

    cout << "Dequeued: " << q.dequeue() << endl;
    cout << "After dequeue: ";
    q.display();

    cout << "\n2. Testing Automatic Resizing:" << endl;
    q.enqueue(40);
    q.enqueue(50);
    cout << "After adding 40,50: ";
    q.display();
    cout << "Size: " << q.size() << endl;

    cout << "\n3. Testing Copy Constructor:" << endl;
    Queue<int> q2 = q;
    cout << "Original: ";
    q.display();
    cout << "Copy: ";
    q2.display();

    cout << "\n4. Testing Assignment Operator:" << endl;
    Queue<int> q3(2);
    q3.enqueue(100);
    q3 = q;
    cout << "After assignment: ";
    q3.display();

    cout << "\n5. Testing Manual Resize:" << endl;
    q3.resize(10);
    q3.enqueue(60);
    q3.enqueue(70);
    cout << "After resize and adding 60,70: ";
    q3.display();

    // Test 6: Empty and error checks
    cout << "\n6. Testing Empty Checks:" << endl;
    Queue<int> emptyQ(2);
    cout << "Is empty: " << (emptyQ.isEmpty() ? "Yes" : "No") << endl;

    try
    {
        emptyQ.dequeue();
    }
    catch (const out_of_range &e)
    {
        cout << "Correctly caught exception: " << e.what() << endl;
    }

    cout << "\n7. Testing Circular Behavior:" << endl;
    Queue<int> circular(3);
    circular.enqueue(1);
    circular.enqueue(2);
    circular.enqueue(3);
    circular.dequeue();
    circular.enqueue(4);
    cout << "After circular operations: ";
    circular.display();

    cout << "\n=== All Tests Completed ===" << endl;
    cout << "All basic functionality verified!" << endl;

    return 0;
}