export module cppism.stc:misc.CallbackHandle;

import std;

namespace cppism::stc::misc {
export template <typename T>
class CallbackHandle {
    std::function<void(std::expected<T, std::exception_ptr> value)> _callback;

  public:
    void setCallback(std::function<void(std::expected<T, std::exception_ptr> value)> callback) {
        _callback = std::move(callback);
    }

    void resume(T value) const {
        _callback(std::move(value));
    }

    void resumeWithError(std::exception_ptr exception) const {
        _callback(std::unexpected<std::exception_ptr>(std::move(exception)));
    }
};
}