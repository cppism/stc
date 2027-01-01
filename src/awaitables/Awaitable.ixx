export module cppism.stc:awaitables.Awaitable;
import :awaitables.AwaitableBase;
import :states.State;

namespace cppism::stc {
using states::State;

namespace awaitables {
template <class T = void>
class Awaitable : public AwaitableBase {
    std::shared_ptr<State<T>> _state;

  public:
    explicit Awaitable(std::shared_ptr<State<T>> state) :
        AwaitableBase(state),
        _state(std::move(state)) {
    }

    [[nodiscard]]
    T await_resume() const {
        onResume();
        return std::move(_state->result.value());
    }
};
}
}