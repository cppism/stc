export module cppism.stc:flows.Buffer;
import :Task;

namespace cppism::stc::flows {
template <typename T>
class Buffer {
  public:
    Buffer() = default;

    Buffer(const Buffer &other) = default;

    Buffer(Buffer &&other) noexcept = default;

    Buffer &operator=(const Buffer &other) = default;

    Buffer &operator=(Buffer &&other) noexcept = default;

    virtual ~Buffer() = default;

    virtual Task<T> pop() = 0;
};
}