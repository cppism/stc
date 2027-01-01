export module cppism.stc:flows.MutableChannel;
import :flows.Channel;
import :flows.MutableBuffer;

namespace cppism::stc::flows {
export template <typename T, typename TBuffer>
    requires std::is_base_of_v<MutableBuffer<T>, TBuffer>
class MutableChannel : public Channel<T, TBuffer> {
    std::shared_ptr<TBuffer> _buffer;

  public:
    explicit MutableChannel(std::shared_ptr<TBuffer> buffer) :
        Channel<T, TBuffer>(buffer),
        _buffer(std::move(buffer)) {
    }

    void emit(T value) {
        _buffer->push(std::move(value));
    }
};
}