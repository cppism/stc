export module cppism.stc:flows.MutableFlow;
import :flows.Flow;
import :flows.MutableChannel;

namespace cppism::stc::flows {
export template <typename T, typename TBuffer, typename TChannel>
    requires std::is_base_of_v<MutableChannel<T, TBuffer>, TChannel>
class MutableFlow : public Flow<T, TBuffer, TChannel> {
    std::list<TChannel> _channels;

  public:
    virtual void emit(const T &value) {
        for (TChannel &channel : _channels) {
            channel.emit(value);
        }
    }

  protected:
    TChannel &createChannel() override {
        return _channels.emplace_back();
    }
};
}