#pragma once

#include"System.h"

#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <memory>
#include <future>
#include <stdexcept>
#include <type_traits>
#include <tuple>
#include <utility>
#include<optional>

namespace App
{
    class ThreadIns
    {
    public:
        ThreadIns() = default;

        virtual ~ThreadIns()
        {
            join();
        }

        ThreadIns(const ThreadIns&) = delete;
        ThreadIns& operator=(const ThreadIns&) = delete;

        template<class Func>
        void start(Func&& func)
        {
            if (thread_.joinable())
            {
                return;
            }

            thread_ = std::thread(
                std::forward<Func>(func)
            );
        }

        void join()
        {
            if (thread_.joinable())
            {
                thread_.join();
            }
        }

        bool is_joinable() const
        {
            return thread_.joinable();
        }

    protected:
        std::thread thread_;
    };

    /* ==== Worker ==== */

    class TaskQueue
    {
    public:
        using Task = std::function<void()>;

        bool push(Task task)
        {
            {
                std::lock_guard lock(mutex_);

                if (stopping_)
                    return false;

                tasks_.push(std::move(task));
            }

            cv_.notify_one();
            return true;
        }

        bool pop(Task& task)
        {
            std::unique_lock lock(mutex_);

            cv_.wait(lock, [this]()
                {
                    return stopping_ || !tasks_.empty();
                });

            if (tasks_.empty())
                return false;

            task = std::move(tasks_.front());
            tasks_.pop();

            return true;
        }

        void shutdown()
        {
            {
                std::lock_guard lock(mutex_);
                stopping_ = true;
            }

            cv_.notify_all();
        }

    private:
        std::queue<Task> tasks_;
        std::mutex mutex_;
        std::condition_variable cv_;

        bool stopping_ = false;
    };


    class WorkerThread
    {
    public:
        explicit WorkerThread(
            std::shared_ptr<TaskQueue> queue
        )
            : queue_(std::move(queue)),
            thread_([this]()
                {
                    run();
                })
        {}

        ~WorkerThread()
        {
            join();
        }

        WorkerThread(const WorkerThread&) = delete;
        WorkerThread& operator=(const WorkerThread&) = delete;

        void join()
        {
            if (thread_.joinable())
                thread_.join();
        }

    private:
        std::shared_ptr<TaskQueue> queue_;
        std::thread thread_;

        void run()
        {
            TaskQueue::Task task;

            while (queue_->pop(task))
            {
                // submit経由のタスクはpackaged_taskで保護される
                task();
            }
        }
    };


    class WorkerManager
    {
    public:
        template<class Func>
        using WorkResult = std::future<std::invoke_result_t<Func>>;

        explicit WorkerManager(size_t worker_count)
            : queue_(std::make_shared<TaskQueue>())
        {
            if (worker_count == 0)
            {
                worker_count = 1;
            }

            workers_.reserve(worker_count);

            for (size_t i = 0; i < worker_count; ++i)
            {
                workers_.push_back(
                    std::make_unique<WorkerThread>(queue_)
                );
            }
        }

        ~WorkerManager()
        {
            shutdown();
        }

        WorkerManager(const WorkerManager&) = delete;
        WorkerManager& operator=(const WorkerManager&) = delete;

        template<class Func>
        auto submit(Func&& func)
        {
            using Result = std::invoke_result_t<Func>;
            using Future = WorkResult<Func>;

            auto task = std::make_shared<
                std::packaged_task<Result()>
            >(
                std::forward<Func>(func)
            );

            auto future = task->get_future();

            const bool accepted = queue_->push(
                [task]()
                {
                    (*task)();
                }
            );

            if (!accepted)
            {
                return std::optional<Future>{};
            }

            return std::optional<Future>{
                std::move(future)
            };
        }

        void shutdown()
        {
            if (stopped_)
            {
                return;
            }

            stopped_ = true;

            queue_->shutdown();

            for (auto& worker : workers_)
            {
                worker->join();
            }
        }

    private:
        std::shared_ptr<TaskQueue> queue_;

        std::vector<std::unique_ptr<WorkerThread>> workers_;

        bool stopped_ = false;
    };


    /* ==== Thread ==== */


    class ThreadManager;

    class LendingThread
    {
    public:
        LendingThread(
            std::weak_ptr<ThreadManager> manager,
            size_t id,
            std::weak_ptr<ThreadIns> thread
        )
            : manager_(std::move(manager)),
            id_(id),
            thread_(std::move(thread))
        {}

        ~LendingThread() noexcept;

        LendingThread(const LendingThread&) = delete;
        LendingThread& operator=(const LendingThread&) = delete;

        ThreadIns* get_ins()
        {
            auto thread = thread_.lock();

            if (!thread)
            {
                return nullptr;
            }

            return thread.get();
        }

    private:
        std::weak_ptr<ThreadManager> manager_;
        std::weak_ptr<ThreadIns> thread_;

        size_t id_;
    };


    class ThreadManager : public std::enable_shared_from_this<ThreadManager>
    {
    public:
        explicit ThreadManager(size_t size)
        {
            threads_.reserve(size);

            for (size_t i = 0; i < size; ++i)
            {
                threads_.push_back(
                    std::make_shared<ThreadIns>()
                );

                available_.push(i);
            }

            leased_.resize(size, false);
        }

        std::unique_ptr<LendingThread> allocate()
        {
            std::lock_guard lock(mutex_);

            if (!accepting_ || available_.empty())
            {
                return nullptr;
            }

            const size_t id = available_.front();
            available_.pop();

            leased_[id] = true;

            return std::make_unique<LendingThread>(
                shared_from_this(),
                id,
                threads_[id]
            );
        }

        void release(size_t id)
        {
            std::lock_guard lock(mutex_);

            if (id >= leased_.size() || !leased_[id])
            {
                return;
            }

            leased_[id] = false;

            if (accepting_)
            {
                available_.push(id);
            }
        }

        void shutdown()
        {
            std::vector<std::shared_ptr<ThreadIns>> threads;

            {
                std::lock_guard lock(mutex_);

                if (!accepting_)
                {
                    return;
                }

                accepting_ = false;
                available_ = {};

                threads = threads_;
            }

            for (auto& thread : threads)
            {
                thread->join();
            }
        }

        ~ThreadManager()
        {
            shutdown();
        }

    private:
        std::vector<std::shared_ptr<ThreadIns>> threads_;
        std::queue<size_t> available_;
        std::vector<bool> leased_;

        std::mutex mutex_;

        bool accepting_ = true;
    };


    inline LendingThread::~LendingThread() noexcept
    {
        if (auto thread = thread_.lock())
        {
            thread->join();
        }

        if (auto manager = manager_.lock())
        {
            manager->release(id_);
        }
    }



    class ThreadSystem : public ISystem
    {
    public:
        ThreadSystem(
            size_t thread_count,
            size_t worker_count
        )
            : thread_manager_(
                std::make_shared<ThreadManager>(thread_count)
            ),
            worker_manager_(
                std::make_unique<WorkerManager>(worker_count)
            )
        {
            name_ = "ThreadSystem";
        }

        bool init_system(SystemManager& manager) override
        {
            is_init = true;
            return true;
        }

        void update_system() override
        {

        }

        void shutdown_system() override
        {
            // 新規タスクを禁止し、登録済みタスクを完了
            worker_manager_->shutdown();

            // ThreadInsを終了
            thread_manager_->shutdown();
        }

        std::unique_ptr<LendingThread> allocate_thread()
        {
            return thread_manager_->allocate();
        }

        template<class Func>
        auto submit(Func&& func)
        {
            return worker_manager_->submit(
                std::forward<Func>(func)
            );
        }

    private:
        std::shared_ptr<ThreadManager> thread_manager_;

        std::unique_ptr<WorkerManager> worker_manager_;
    };
}