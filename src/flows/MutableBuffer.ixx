export module cppism.stc:flows.MutableBuffer;
import :flows.Buffer;

namespace cppism::stc::flows {
template <typename T>
class MutableBuffer : public Buffer<T> {
  public:
    virtual void push(T value) = 0;
};
}