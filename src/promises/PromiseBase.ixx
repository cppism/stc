export module cppism.stc:promises.PromiseBase;
import :awaitables.FinalAwaitable;
import :states.StateBase;

namespace cppism::stc {
using awaitables::FinalAwaitable;
using states::StateBase;

namespace promises {
class PromiseBase {
    std::shared_ptr<StateBase> _state;

  protected:
    explicit PromiseBase(std::shared_ptr<StateBase> state);

  public:
    [[nodiscard]]
    static std::suspend_never initial_suspend() noexcept;

    [[nodiscard]]
    FinalAwaitable final_suspend() const noexcept;

    void unhandled_exception();
};
}
}