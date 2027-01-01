export module cppism.stc:awaitables.FinalAwaitable;
import :states.StateBase;

namespace cppism::stc {
using states::StateBase;

namespace awaitables {
class FinalAwaitable {
    std::shared_ptr<StateBase> _state;

  public:
    explicit FinalAwaitable(std::shared_ptr<StateBase> state);

    [[nodiscard]]
    static bool await_ready() noexcept;

    [[nodiscard]]
    static std::coroutine_handle<> await_suspend(const std::coroutine_handle<> &handle) noexcept;

    void await_resume() const noexcept;
};
}
}