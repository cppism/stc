module cppism.stc;

namespace cppism::stc::awaitables {
bool ContextAwaitable::await_ready() noexcept {
    return true;
}

std::coroutine_handle<> ContextAwaitable::await_suspend(const std::coroutine_handle<> &handle) noexcept {
    return handle;
}

std::shared_ptr<ScopeContext> ContextAwaitable::await_resume() {
    return ScopeContext::getTlInstance();
}
}