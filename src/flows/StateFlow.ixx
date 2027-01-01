export module cppism.stc:flows.StateFlow;
import :flows.MutableFlow;
import :flows.StateChannel;

namespace cppism::stc::flows {
export template <typename T>
class StateFlow : public MutableFlow<T, StateBuffer<T>, StateChannel<T>> {
    using base = MutableFlow<T, StateBuffer<T>, StateChannel<T>>;

    T _current;

  public:
    explicit StateFlow(T initialValue) :
        _current(std::move(initialValue)) {
    }

    void emit(const T &value) override {
        _current = value;
        base::emit(value);
    }

  protected:
    StateChannel<T> &createChannel() override {
        StateChannel<T> &channel(base::createChannel());
        channel.emit(_current);
        return channel;
    }
};
}