export module cppism.stc:states.StateBase;
import :units.ScopeContext;

namespace cppism::stc {
using units::ScopeContext;

namespace states {
struct StateBase {
    std::shared_ptr<ScopeContext> scopeContext;
    std::exception_ptr exception;
    std::coroutine_handle<> continuation;
    bool isCompleted;

    explicit StateBase(std::shared_ptr<ScopeContext> scopeContext);

    StateBase(const StateBase &other);

    StateBase(StateBase &&other) noexcept;

    StateBase &operator=(const StateBase &other);

    StateBase &operator=(StateBase &&other) noexcept;

    virtual ~StateBase() noexcept;

    [[nodiscard]]
    virtual bool isReady() const;
};
}
}