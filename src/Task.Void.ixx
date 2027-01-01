export module cppism.stc:Task.Void;
import :Task;
import :awaitables.Awaitable.Void;

template <>
class cppism::stc::Task<void> : public TaskBase {
  public:
    using promise_type = Promise<void, Task>;

  private:
    std::shared_ptr<State<>> _state;

  public:
    explicit Task(std::shared_ptr<State<>> state) :
        TaskBase(state),
        _state(std::move(state)) {
    }

    Awaitable<> operator co_await() const {
        return Awaitable<>(_state);
    }
};