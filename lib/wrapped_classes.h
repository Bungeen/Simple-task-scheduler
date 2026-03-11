#pragma once

#include <cstdint>
#include <memory>

#include "types_worker.h"


template<typename T, typename Original>
class FutureTask;

class TaskResultBase {
public:
    virtual ~TaskResultBase() = default;
};


template<typename T>
class TaskResult : public TaskResultBase {
public:
    using value_type = T;

    TaskResult (const T& data)
        : data_(data)
    {}

    T GetData() {
        return data_;
    }
private:
    T data_;
};

class CallableWrappedObjectBase {
public:
    virtual ~CallableWrappedObjectBase() = default;

    virtual std::unique_ptr<TaskResultBase> operator()() {
        return std::unique_ptr<TaskResultBase>(nullptr);
    }
};
template<typename Callable, typename Arg1, typename Arg2>
class CallableWrappedObject : public CallableWrappedObjectBase {
private:
    Callable callable_;
    conditional_t<is_array_v<remove_reference_t<Arg1>>, 
                      decay_t<Arg1>, 
                      remove_reference_t<Arg1>> arg1_;
    conditional_t<is_array_v<remove_reference_t<Arg2>>, 
                      decay_t<Arg2>, 
                      remove_reference_t<Arg2>> arg2_;
public:
    CallableWrappedObject(Callable&& callable, Arg1&& arg1, Arg2&& arg2)
        : callable_(forward<Callable>(callable))
        , arg1_(forward<Arg1>(arg1))
        , arg2_(forward<Arg2>(arg2))
    {}

    std::unique_ptr<TaskResultBase> operator()() override {
        if constexpr (is_member_function_pointer_v<Callable>) {
            auto tmp_result = InvokeMethod(callable_, arg1_, arg2_);
            return std::make_unique<TaskResult<decltype(tmp_result)>>(
                                                            tmp_result);
        } else {
            auto tmp_result = callable_(arg1_, arg2_);
            return std::make_unique<TaskResult<decltype(tmp_result)>>(
                                                            tmp_result);
        }
    }

private:
    template<typename Method, typename Obj, typename Arg>
    auto InvokeMethod(Method method, Obj&& obj, Arg&& arg) {
        if constexpr (is_pointer_v<decay_t<Obj>>) {
            return (obj->*method)(forward<Arg>(arg));
        } else {
            return (obj.*method)(forward<Arg>(arg));
        }
    }
};

template<typename Callable, typename Arg1>
class CallableWrappedObject<Callable, Arg1, void>
                            : public CallableWrappedObjectBase {
private:
    Callable callable_;
    conditional_t<is_array_v<remove_reference_t<Arg1>>, 
                    decay_t<Arg1>, 
                    remove_reference_t<Arg1>> arg1_;

public:
    CallableWrappedObject(Callable&& callable, Arg1&& arg1)
        : callable_(forward<Callable>(callable))
        , arg1_(forward<Arg1>(arg1))
    {}

    std::unique_ptr<TaskResultBase> operator()() override {
        if constexpr (is_member_function_pointer_v<Callable>) {
            auto tmp_result = InvokeMethod(callable_, arg1_);
            return std::make_unique<TaskResult<decltype(tmp_result)>>(
                                                            tmp_result);
        } else {
            auto tmp_result = callable_(arg1_);
            return std::make_unique<TaskResult<decltype(tmp_result)>>(
                                                            tmp_result);
        }
    }

private:
    template<typename Method, typename Obj>
    auto InvokeMethod(Method method, Obj&& obj) {
        if constexpr (is_pointer_v<decay_t<Obj>>) {
            return (obj->*method)();
        } else {
            return (obj.*method)();
        }
    }
};

template<typename Callable>
class CallableWrappedObject<Callable, void, void>
                            : public CallableWrappedObjectBase {
private:
    Callable callable_;
public:
    CallableWrappedObject(Callable&& callable)
        : callable_(forward<Callable>(callable))
    {}

    std::unique_ptr<TaskResultBase> operator()() override {
        auto tmp_result = callable_();
        return std::unique_ptr<TaskResultBase>(
                new TaskResult<decltype(tmp_result)>(tmp_result));
    }
};

template<typename Callable, typename Arg1, typename Arg2>
std::unique_ptr<CallableWrappedObjectBase> MakeCallableWrapper(
                            Callable&& callable, Arg1&& arg1, Arg2&& arg2) {
    return std::unique_ptr<CallableWrappedObjectBase>(
        new CallableWrappedObject<Callable, Arg1, Arg2>(
            forward<Callable>(callable),
            forward<Arg1>(arg1),
            forward<Arg2>(arg2)
        ));
}

template<typename Callable, typename Arg1>
std::unique_ptr<CallableWrappedObjectBase> MakeCallableWrapper(
                                            Callable&& callable, Arg1&& arg1) {
    return std::unique_ptr<CallableWrappedObjectBase>(
        new CallableWrappedObject<Callable, Arg1, void>(
            forward<Callable>(callable),
            forward<Arg1>(arg1)
        ));
}

template<typename Callable>
std::unique_ptr<CallableWrappedObjectBase> MakeCallableWrapper(
                                                        Callable&& callable) {
    return std::unique_ptr<CallableWrappedObjectBase>(
        new CallableWrappedObject<Callable, void, void>(
            forward<Callable>(callable)
        ));
}

