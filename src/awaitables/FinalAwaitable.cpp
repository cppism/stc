module cppism.stc;

namespace cppism::stc::awaitables {
FinalAwaitable::FinalAwaitable(std::shared_ptr<StateBase> state) :
    _state(std::move(state)) {
}

bool FinalAwaitable::await_ready() noexcept {
    return true;
}

std::coroutine_handle<> FinalAwaitable::await_suspend(const std::coroutine_handle<> &handle) noexcept {
    return handle;
}

void FinalAwaitable::await_resume() const noexcept {
    _state->isCompleted = true;
    _state->continuation.resume();
}
}