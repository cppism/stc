export module cppism.stc:Task;
import :TaskBase;
import :awaitables.Awaitable;
import :promises.Promise;

namespace cppism::stc {
using awaitables::Awaitable;
using promises::Promise;

export template <typename T = void>
class Task : public TaskBase {
  public:
    using promise_type = Promise<T, Task>;

  private:
    std::shared_ptr<State<T>> _state;

  public:
    explicit Task(std::shared_ptr<State<T>> state) :
        TaskBase(state),
        _state(std::move(state)) {
    }

    Awaitable<T> operator co_await() const {
        return Awaitable<T>(_state);
    }
};
}