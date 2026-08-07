#include <chrono>
#include <condition_variable>
#include <functional>
#include <future>
#include <iostream>
#include <mutex>
#include <queue>
#include <stdexcept>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

class ThreadPool
{
public:
    explicit ThreadPool(size_t thread_count) : stop_(false)
    {
        for (size_t i = 0; i < thread_count; ++i)
        {
            workers_.emplace_back([this]()
                                  {
                                      for (;;)
                                      {
                                          std::function<void()> task;

                                          {
                                              std::unique_lock<std::mutex> lock(mutex_);
                                              cv_.wait(lock, [this]()
                                                       { return stop_ || !tasks_.empty(); });

                                              if (stop_ && tasks_.empty())
                                              {
                                                  return;
                                              }

                                              task = std::move(tasks_.front());
                                              tasks_.pop();
                                          }

                                          task();
                                      } });
        }
    }

    template <class F, class... Args>
    auto enqueue(F &&f, Args &&...args)
        -> std::future<std::invoke_result_t<F, Args...>>
    {
        using return_type = std::invoke_result_t<F, Args...>;

        auto task = std::make_shared<std::packaged_task<return_type()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...));

        std::future<return_type> result = task->get_future();

        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (stop_)
            {
                throw std::runtime_error("enqueue on stopped ThreadPool");
            }

            tasks_.emplace([task]()
                           { (*task)(); });
        }

        cv_.notify_one();
        return result;
    }

    ~ThreadPool()
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }

        cv_.notify_all();

        for (std::thread &worker : workers_)
        {
            if (worker.joinable())
            {
                worker.join();
            }
        }
    }

private:
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool stop_;
};

int main()
{
    ThreadPool pool(4);

    std::vector<std::future<int>> futures;
    for (int i = 1; i <= 8; ++i)
    {
        futures.push_back(pool.enqueue([i]()
                                       {
                                           std::this_thread::sleep_for(std::chrono::milliseconds(50));
                                           return i * i;
                                       }));
    }

    for (auto &future : futures)
    {
        std::cout << future.get() << '\n';
    }

    return 0;
}
