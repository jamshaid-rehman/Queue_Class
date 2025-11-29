#include <iostream>
#include <stdexcept>
#include <array>
using namespace std;

template <typename T>
class myqueue
{
private:
    T *data;
    int capacity;
    int noofelements;
    int front;
    int rear;

public:
    myqueue(int c = 10) : capacity(c), noofelements(0)
    {
        front = 0;
        rear = 0;
        data = new T[capacity];
    }

    ~myqueue()
    {
        delete[] data;
    }

    myqueue(const myqueue &other)
    {
        capacity = other.capacity;
        noofelements = other.noofelements;
        data = new T[capacity];
        for (int i = 0; i < noofelements; i++)
        {
            data[i] = other.data[i];
        }
    }

    myqueue &operator=(const myqueue &other)
    {
        if (this != &other)
        {
            delete[] data;
            capacity = other.capacity;
            noofelements = other.noofelements;
            data = new T[capacity];
            for (int i = 0; i < noofelements; i++)
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    void enqueue(T val)
    {
        if (!isfull())
        {
            data[rear] = val;
            rear = (rear + 1) % capacity;
            noofelements++;
        }
        else
        {
            throw overflow_error("Queue is full!");
        }
    }

    T dequeue()
    {
        if (!isempty())
        {
            T rem = data[front];
            front = (front + 1) % capacity;
            noofelements--;
            return rem;
        }
        else
        {
            throw underflow_error("Queue is empty!");
        }
    }

    bool isfull() const
    {
        return (noofelements == capacity);
    }

    bool isempty() const
    {
        return (noofelements == 0);
    }

    T queuefront() const
    {
        if (isempty())
            throw underflow_error("Queue is empty!");
        return data[0];
    }

    T queuerear() const
    {
        if (isempty())
            throw underflow_error("Queue is empty!");
        return data[noofelements - 1];
    }

    void display() const
    {
        for (int i = 0; i < noofelements; i++)
        {
            cout << data[(i + front) % capacity] << " ";
        }
    }

    void resize(int cap = 10)
    {
        if (cap<=capacity)
        {
             throw invalid_argument("shouild be greater than previous queue");
        }
        else
        {
         T *newdata = new T[cap];
         for(int i=0;i<noofelements;i++)
         {
            newdata[i]= data[(i+front)%capacity];
         }

         for(int i=0;i<capacity;i++)
         {
            delete [] data;
         }
         data =newdata;
         capacity= cap;
         front = 0;
         rear=noofelements;
        }
  
    }
   

};



