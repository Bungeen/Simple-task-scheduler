#pragma once

#include <cstdint>
#include <vector>
#include <memory>
#include <stdexcept>

#include "types_worker.h"
#include "wrapped_classes.h"

enum class TaskStatus : uint8_t {
    kNotDone,
    kDoing,
    kDone
};

enum class TaskType : uint8_t {
    kZeroArgs,
    kOneArg,
    kTwoArgs,
};

class TaskBase {
public:
    virtual ~TaskBase() = default;

    void Execute() {
        if (status_ == TaskStatus::kDoing) {
            throw std::runtime_error("Cycle in tasks");
        }
        if (status_ == TaskStatus::kDone) {
            return;
        }
        status_ = TaskStatus::kDoing;
        result_ = (*callable_)();
        status_ = TaskStatus::kDone;
    }

    template<typename T, typename Original>
    T GetResult() {
        if (status_ == TaskStatus::kDoing) {
            throw std::runtime_error("Cycle in tasks");
        }
        if (status_ == TaskStatus::kDone) {
            auto* derived = dynamic_cast<TaskResult<Original>*>(result_.get());
            if (!derived) throw std::runtime_error("Bad cast");
            return static_cast<T>(derived->GetData());
        }
        
        try {
            Execute();
        } catch (...) {
            status_ = TaskStatus::kNotDone;
            throw;
        }

        status_ = TaskStatus::kDone;
        auto* derived = dynamic_cast<TaskResult<Original>*>(result_.get());
        if (!derived) throw std::runtime_error("Bad cast");
        return static_cast<T>(derived->GetData());
    }

protected:
    TaskType type_;

    TaskStatus status_;

    std::unique_ptr<TaskResultBase> result_ = nullptr;

    std::unique_ptr<CallableWrappedObjectBase> callable_;
};

template<typename Function>
class Task : public TaskBase {
public:
    using function_type = Function;
    template<typename T1, typename T2>
    Task(Function&& callable, T1&& first_argument, T2&& second_argument)
        : TaskBase()
    {
        callable_ = MakeCallableWrapper(
                        forward<Function>(callable),
                        forward<T1>(first_argument),
                        forward<T2>(second_argument));
        status_ = TaskStatus::kNotDone;
        type_ = TaskType::kTwoArgs;
    }

    template<typename T1>
    Task(Function&& callable, T1&& first_argument)
        : TaskBase()
    {
        callable_ = MakeCallableWrapper(
                        forward<Function>(callable),
                        forward<T1>(first_argument));
        status_ = TaskStatus::kNotDone;
        type_ = TaskType::kOneArg;
    }

    Task(Function&& callable)
        : TaskBase()
    {
        callable_ = MakeCallableWrapper(forward<Function>(callable));
        status_ = TaskStatus::kNotDone;
        type_ = TaskType::kZeroArgs;
    }

    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
private:
};
template<typename T, typename Original>
class FutureTask {
public:
    FutureTask(TaskBase* local_task)
        : local_task_(local_task)
    {}

    T GetResult() {
        return local_task_->template GetResult<T, Original>();
    }

    operator T() {
        return GetResult();
    }
private:
    TaskBase* local_task_;
};




class TTaskScheduler {
private:
    std::vector<std::unique_ptr<TaskBase>> data_;

    template<typename T>
    struct TaskIndex {
        size_t index_;
        using value_type = T;
    };

    size_t size_;
public:
    TTaskScheduler()
        : size_(0ui64)
    {}

    template<typename Function, typename T1, typename T2>
    auto add(Function&& function, T1&& first_argument, T2&& second_argument) {
        data_.emplace_back(std::unique_ptr<TaskBase>(
            new Task<Function>(
                forward<Function>(function),
                forward<T1>(first_argument),
                forward<T2>(second_argument)
            )));

        ++size_;

        if constexpr (is_member_function_pointer_v<Function>) {
            if constexpr (is_pointer_v<decay_t<T1>>) {
                using ResultType = decltype((
                    declval<T1>()->*declval<Function>())(declval<T2>()));
                return TaskIndex<ResultType>(size_ - 1);
            } else {
                using ResultType = decltype((
                    declval<T1>().*declval<Function>())(declval<T2>()));
                return TaskIndex<ResultType>(size_ - 1);
            }
        } else {
            using ResultType = decltype(
                declval<Function>()(declval<T1>(), declval<T2>()));
            return TaskIndex<ResultType>(size_ - 1);
        }
        
    }

    template<typename Function, typename T1>
    auto add(Function&& function, T1&& first_argument) {
        data_.emplace_back(std::unique_ptr<TaskBase>(
            new Task(
                forward<Function>(function),
                forward<T1>(first_argument)
            )));

        ++size_;

        if constexpr (is_member_function_pointer_v<Function>) {
            if constexpr (is_pointer_v<decay_t<T1>>) {
                using ResultType = decltype((
                    declval<T1>()->*declval<Function>())());
                return TaskIndex<ResultType>(size_ - 1);
            } else {
                using ResultType = decltype((
                    declval<T1>().*declval<Function>())());
                return TaskIndex<ResultType>(size_ - 1);
            }
        } else {
            using ResultType = decltype(
                declval<Function>()(declval<T1>()));
            return TaskIndex<ResultType>(size_ - 1);
        }
    }

    template<typename Function>
    auto add(Function&& function) {

        using ResultType = decltype(forward<Function>(function)());

        data_.emplace_back(std::unique_ptr<TaskBase>(
            new Task(forward<Function>(function))));

        ++size_;

        using ResultType = decltype(declval<Function>()());
        return TaskIndex<ResultType>(size_ - 1);
    }

    template<typename T, typename TaskIndexCustom>
    FutureTask<T, typename TaskIndexCustom::value_type> getFutureResult(
                                                TaskIndexCustom index) {
        return FutureTask<T, typename TaskIndexCustom::value_type>(
                                            data_[index.index_].get());
    }

    template<typename T, typename TaskIndexCustom>
    T getResult(TaskIndexCustom index) {
        return data_[index.index_].get()->GetResult<
                            T, typename TaskIndexCustom::value_type>();
    }

    void executeAll() {
        for (size_t i = 0; i < size_; ++i) {
            data_[i].get()->Execute();
        }
    }
};