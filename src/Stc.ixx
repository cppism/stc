export module cppism.stc:Stc;
import :Task;
import :awaitables.ContextAwaitable;

namespace cppism::stc {
using awaitables::ContextAwaitable;

export struct Stc {
    Stc() = delete;

    template <typename T>
        requires std::is_base_of_v<Unit, T>
    [[nodiscard]]
    static Task<std::shared_ptr<T>> unit() {
        const std::shared_ptr<ScopeContext> scopeContext(co_await ContextAwaitable());
        for (const std::shared_ptr<Unit> &unit : scopeContext->units) {
            if (std::shared_ptr<T> result(std::dynamic_pointer_cast<T>(unit)); result != nullptr)
                co_return result;
        }
        throw std::runtime_error("Unit not found");
    }
};
}