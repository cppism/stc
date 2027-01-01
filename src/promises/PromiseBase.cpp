module cppism.stc;

namespace cppism::stc::promises {
PromiseBase::PromiseBase(std::shared_ptr<StateBase> state) :
    _state(std::move(state)) {
}

std::suspend_never PromiseBase::initial_suspend() noexcept {
    return std::suspend_never();
}

FinalAwaitable PromiseBase::final_suspend() const noexcept {
    return FinalAwaitable(_state);
}

void PromiseBase::unhandled_exception() {
    _state->exception = std::current_exception();
}
}