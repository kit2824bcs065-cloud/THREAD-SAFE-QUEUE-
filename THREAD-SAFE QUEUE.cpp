 #include <iostream> 
#include <mutex> 
#include <thread> 
#include <queue> 
#include <chrono> 
using namespace std; 
class ThreadSafeQueue { 
private: 
    queue<int> q; 
    mutable mutex mtx;  
public: 
    void enqueue(int value) { 
        lock_guard<mutex> lock(mtx); 
        q.push(value); 
        cout << "Produced: " << value << endl; 
    } 
int dequeue() { 
        lock_guard<mutex> lock(mtx); 
        if (q.empty()) { 
            throw underflow_error("Queue is empty!"); 
        } 
        int value = q.front(); 
        q.pop(); 
        cout << "Consumed: " << value << endl; 
        return value; 
    } 
void display() const { 
        lock_guard<mutex> lock(mtx); 
        cout << "Queue contents: "; 
        queue<int> temp = q; 
 while (!temp.empty()) { 
cout << temp.front() << " "; 
temp.pop(); 
        } 
        cout << endl; 
    } 
}; 
int main() { 
ThreadSafeQueue tsq; 
thread producer([&]() { 
        for (int i = 1; i <= 5; ++i) { 
            tsq.enqueue(i); 
            this_thread::sleep_for(chrono::milliseconds(50)); 
        } 
    }); 
thread consumer([&]() { 
        this_thread::sleep_for(chrono::milliseconds(100)); 
        for (int i = 0; i < 5; ++i) { 
            try { 
                tsq.dequeue(); 
            } catch (const underflow_error& e) { 
                cout << e.what() << endl; 
            } 
            this_thread::sleep_for(chrono::milliseconds(80)); 
        } 
    }); 
producer.join(); 
consumer.join(); 
tsq.display(); 
    return 0; 
} 
