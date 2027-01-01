export module cppism.stc:flows.Channel;
import :flows.Buffer;

namespace cppism::stc::flows {
export template <typename T, typename TBuffer>
    requires std::is_base_of_v<Buffer<T>, TBuffer>
class Channel {
    std::shared_ptr<TBuffer> _buffer;

  public:
    explicit Channel(std::shared_ptr<TBuffer> buffer) :
        _buffer(std::move(buffer)) {
    }

    Channel(const Channel &other) = default;

    Channel(Channel &&other) noexcept = default;

    Channel &operator=(const Channel &other) = default;

    Channel &operator=(Channel &&other) noexcept = default;

    virtual ~Channel() = default;

    std::generator<Task<T>> consume() {
        while (true) {
            co_yield _buffer->pop();
        }
    }
};
}