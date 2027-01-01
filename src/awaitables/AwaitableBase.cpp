module cppism.stc;

namespace cppism::stc::awaitables {
AwaitableBase::AwaitableBase(std::shared_ptr<StateBase> state) :
    _state(std::move(state)) {
}

bool AwaitableBase::await_ready() const noexcept {
    return _state->isReady();
}

bool AwaitableBase::await_suspend(const std::coroutine_handle<> &handle) const noexcept {
    _state->continuation = handle;
    return !_state->isReady();
}

void AwaitableBase::onResume() const {
    ScopeContext::setTlInstance(_state->scopeContext);
    if (_state->exception)
        std::rethrow_exception(_state->exception);
}
}