//////////////////////
// 生产者消费者
#include <iostream>     // cout, endl
#include <thread>       // std::thread
#include <mutex>        // std::mutex, std::unique_lock
#include <condition_variable> // std::condition_variable
#include <queue>        // std::queue
using namespace std;

template <class T>
class BlockingQueue {
public:
    void push(T v) {
        unique_lock<mutex> lk(m_);
        q_.push(std::move(v));
        cv_.notify_one();
    }
    // 队列关闭后，pop 返回 false 让消费者退出
    bool pop(T& out) {
        unique_lock<mutex> lk(m_);
        cv_.wait(lk, [&]{ return closed_ || !q_.empty(); });
        if (q_.empty()) return false;      // closed 且已空
        out = std::move(q_.front()); q_.pop();
        return true;
    }
    void close() {
        unique_lock<mutex> lk(m_);
        closed_ = true;
        cv_.notify_all();
    }
private:
    queue<T> q_;
    mutex m_;
    condition_variable cv_;
    bool closed_ = false;
};

int main() {
    BlockingQueue<int> bq;

    // 2 个生产者：各生产 10 个任务
    vector<thread> producers;
    for (int p = 0; p < 2; ++p) {
        producers.emplace_back([p, &bq]{
            for (int i = 0; i < 10; ++i) {
                int item = p * 100 + i;     // 区分不同生产者
                bq.push(item);
                // 模拟生产耗时
                this_thread::sleep_for(10ms);
            }
        });
    }

    // 3 个消费者：不断 pop，直至队列关闭且取空
    vector<thread> consumers;
    for (int c = 0; c < 3; ++c) {
        consumers.emplace_back([c, &bq]{
            int x;
            while (bq.pop(x)) {
                // 处理任务（这里用打印代替）
                // 实战中这里放你的计算/IO/算法逻辑
                cout << "[Consumer " << c << "] got " << x << "\n";
                this_thread::sleep_for(20ms); // 模拟消费耗时
            }
            cout << "[Consumer " << c << "] exit\n";
        });
    }

    // 等生产者结束 -> 关闭队列 -> 等消费者自然退出
    for (auto& t : producers) t.join();
    bq.close();
    for (auto& t : consumers) t.join();
}

////////////////////////////////
// 线程池
#include <iostream>             // std::cout, std::endl
#include <vector>               // std::vector
#include <queue>                // std::queue
#include <thread>               // std::thread
#include <mutex>                // std::mutex, std::unique_lock
#include <condition_variable>   // std::condition_variable
#include <functional>           // std::function
#include <future>               // std::future, std::packaged_task
#include <memory>               // std::shared_ptr
using namespace std;

class ThreadPool {
public:
    ThreadPool(size_t n) {
        for (size_t i = 0; i < n; ++i)
            workers.emplace_back([this] {
                while (true) {
                    function<void()> task;
                    {   // 取任务
                        unique_lock<mutex> lk(m);
                        cv.wait(lk, [this] { return stop || !tasks.empty(); });
                        if (stop && tasks.empty()) return;
                        task = move(tasks.front()); tasks.pop();
                    }
                    task(); // 执行任务
                }
            });
    }
    template<class F> void enqueue(F&& f) {
        {   // 放任务
            unique_lock<mutex> lk(m);
            tasks.emplace(forward<F>(f));
        }
        cv.notify_one();
    }
    ~ThreadPool() {
        { unique_lock<mutex> lk(m); stop = true; }
        cv.notify_all();
        for (auto &t : workers) t.join();
    }
private:
    vector<thread> workers;
    queue<function<void()>> tasks;
    mutex m;
    condition_variable cv;
    bool stop = false;
};

int main() {
    ThreadPool pool(4);
    for (int i = 0; i < 8; ++i)
        pool.enqueue([i] {
            cout << "Task " << i << " in thread " 
                 << this_thread::get_id() << "\n";
            this_thread::sleep_for(100ms);
        });
}



/////////////////////
// 单例
#include <iostream>
#include <mutex>

class Singleton {
private:
    // 私有构造函数，防止外部创建对象
    Singleton() {
        std::cout << "Singleton 构造函数调用" << std::endl;
    }

    // 禁止拷贝和赋值
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

public:
    // 获取唯一实例
    static Singleton& getInstance() {
        // C++11 及以上，局部静态变量天然线程安全
        static Singleton instance;
        return instance;
    }

    void doSomething() {
        std::cout << "Singleton 正在执行操作" << std::endl;
    }
};

int main() {
    // 获取单例对象并调用方法
    Singleton::getInstance().doSomething();
    Singleton::getInstance().doSomething();

    return 0;
}


///////////////////
// 快速排序   快排
#include <iostream>
#include <vector>
using namespace std;

void quickSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int pivot = arr[right];  // 选最后一个元素为基准
    int i = left - 1;
    for (int j = left; j < right; ++j) {
        if (arr[j] < pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[right]);

    // 递归排序左右子数组
    quickSort(arr, left, i);
    quickSort(arr, i + 2, right);
}

int main() {
    vector<int> arr = {9, 3, 7, 1, 8, 2, 5};
    
    cout << "排序前: ";
    for (int num : arr) cout << num << " ";
    cout << endl;
    
    quickSort(arr, 0, arr.size() - 1);
    
    cout << "排序后: ";
    for (int num : arr) cout << num << " ";
    cout << endl;

    return 0;
}






