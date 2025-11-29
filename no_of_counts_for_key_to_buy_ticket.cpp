#include <iostream>
#include "queue.cpp"
using namespace std;


int time_taken(int *a, int k, int size)
{
    myqueue<char> q1(size);
    for (int i = 0; i < size; i++)
    {
        q1.enqueue(i);
    }
    int time_count = 0;

    while (!q1.isempty())
    {
        int tmp = q1.dequeue();
        if (a[tmp] > 0)
        {
            a[tmp] = a[tmp] - 1;

            time_count++;
        }

        if (a[tmp] == 0 && tmp == k)
        {
            return time_count;
        }
        if(a[tmp]>0)
        {

            q1.enqueue(tmp);
        }

    }

    return -1;
}

int main()
{
    int *arr = new int[4];
    arr[0] = 2;
    arr[1] = 2;
    arr[2] = 2;
    int size=3;
    int key = 0;
    int result= time_taken(arr,key,size);
    if(result != -1)
        cout << result;
    return 0;
}

