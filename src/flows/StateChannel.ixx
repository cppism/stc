export module cppism.stc:flows.StateChannel;
import :flows.MutableChannel;
import :flows.StateBuffer;

namespace cppism::stc::flows {
export template <typename T>
class StateChannel : public MutableChannel<T, StateBuffer<T>> {
  public:
    StateChannel() :
        MutableChannel<T, StateBuffer<T>>(std::make_shared<StateBuffer<T>>()) {
    }
};
}