#include <iostream>
#include <limits>
using namespace std;

#define SIZE 5 // Fixed size of the queue

class CircularQueue
{
private:
    int arr[SIZE];
    int front, rear;

public:
    CircularQueue()
    {
        front = -1;
        rear = -1;
    }

    // Check if queue is full
    bool isFull()
    {
        return (rear + 1) % SIZE == front;
    }

    // Check if queue is empty
    bool isEmpty()
    {
        return front == -1;
    }

    // Insertion (Enqueue)
    void enqueue(int value)
    {
        if (isFull())
        {
            cout << "Queue is Full (Overflow)\n";
            return;
        }
        if (front == -1)
            front = 0;
        rear = (rear + 1) % SIZE;
        arr[rear] = value;
        cout << value << " inserted into queue\n";
    }

    // Deletion (Dequeue)
    void dequeue()
    {
        if (isEmpty())
        {
            cout << "Queue is Empty (Underflow)\n";
            return;
        }
        int data = arr[front];
        if (front == rear) // only one element
            front = rear = -1;
        else
            front = (front + 1) % SIZE;
        cout << data << " deleted from queue\n";
    }

    // Display queue
    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is Empty\n";
            return;
        }
        cout << "Queue elements: ";
        int i = front;
        while (true)
        {
            cout << arr[i] << " ";
            if (i == rear)
                break;
            i = (i + 1) % SIZE;
        }
        cout << endl;
    }
};

int main()
{
    CircularQueue q;
    int choice, value;

    do
    {
        cout << "\n--- Circular Queue Menu ---\n";
        cout << "1. Enqueue (Insert)\n";
        cout << "2. Dequeue (Delete)\n";
        cout << "3. Display\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            choice = 0;
            continue;
        }

        switch (choice)
        {
        case 1:
            cout << "Enter value to insert: ";
            if (cin >> value)
                q.enqueue(value);
            else
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid value.\n";
            }
            break;
        case 2:
            q.dequeue();
            break;
        case 3:
            q.display();
            break;
        case 4:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}