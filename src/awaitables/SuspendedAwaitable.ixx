export module cppism.stc:awaitables.SuspendedAwaitable;
import :misc.CallbackHandle;

namespace cppism::stc {
using misc::CallbackHandle;

namespace awaitables {
export template <typename T>
class SuspendedAwaitable {
    std::shared_ptr<CallbackHandle<T>> _handle;
    std::optional<std::expected<T, std::exception_ptr>> _result;

  public:
    explicit SuspendedAwaitable(std::shared_ptr<CallbackHandle<T>> handle) :
        _handle(std::move(handle)),
        _result(std::nullopt) {
    }

    static bool await_ready() {
        return false;
    }

    void await_suspend(const std::coroutine_handle<> &handle) {
        _handle->setCallback([this, handle](std::expected<T, std::exception_ptr> value) -> void {
            _result.emplace(std::move(value));
            handle.resume();
        });
    }

    [[nodiscard]]
    T await_resume() {
        std::expected<T, std::exception_ptr> result(std::move(_result.value()));
        _result.reset();
        if (result.has_value())
            return result.value();
        std::rethrow_exception(result.error());
    }
};
}
}