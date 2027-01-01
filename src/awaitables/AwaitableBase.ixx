export module cppism.stc:awaitables.AwaitableBase;
import :states.StateBase;

namespace cppism::stc {
using states::StateBase;

namespace awaitables {
class AwaitableBase {
    std::shared_ptr<StateBase> _state;

  public:
    explicit AwaitableBase(std::shared_ptr<StateBase> state);

    [[nodiscard]]
    bool await_ready() const noexcept;

    [[nodiscard]]
    bool await_suspend(const std::coroutine_handle<> &handle) const noexcept;

  protected:
    void onResume() const;
};
}
}