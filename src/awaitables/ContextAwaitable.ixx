export module cppism.stc:awaitables.ContextAwaitable;
import :units.ScopeContext;

import std;

namespace cppism::stc {
using units::ScopeContext;
using units::Unit;

namespace awaitables {
class ContextAwaitable {
  public:
    [[nodiscard]]
    static bool await_ready() noexcept;

    [[nodiscard]]
    static std::coroutine_handle<> await_suspend(const std::coroutine_handle<> &handle) noexcept;

    [[nodiscard]]
    static std::shared_ptr<ScopeContext> await_resume();
};
}
}