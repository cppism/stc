export module cppism.stc:flows.StateBuffer;
import :awaitables.SuspendedAwaitable;
import :flows.MutableBuffer;

namespace cppism::stc::flows {
template <typename T>
class StateBuffer : public MutableBuffer<T> {
    std::shared_ptr<CallbackHandle<T>> _handle;
    std::optional<T> _value;

  public:
    StateBuffer() :
        _handle(nullptr),
        _value(std::nullopt) {
    }

    Task<T> pop() override {
        if (_value.has_value()) {
            T value(std::move(_value.value()));
            _value.reset();
            co_return value;
        }
        _handle = std::make_shared<CallbackHandle<T>>();
        co_return co_await SuspendedAwaitable<T>(_handle);
    }

    void push(T value) override {
        if (_handle == nullptr) {
            _value.emplace(std::move(value));
        } else {
            std::shared_ptr<CallbackHandle<T>> handle(nullptr);
            handle.swap(_handle);
            handle->resume(std::move(value));
        }
    }
};
}