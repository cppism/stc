export module cppism.stc:flows.Flow;
import :flows.Channel;

namespace cppism::stc::flows {
export template <typename T, typename TBuffer, typename TChannel>
    requires std::is_base_of_v<Channel<T, TBuffer>, TChannel>
class Flow {
  public:
    Flow() = default;

    Flow(const Flow &other) = default;

    Flow(Flow &&other) noexcept = default;

    Flow &operator=(const Flow &other) = default;

    Flow &operator=(Flow &&other) noexcept = default;

    virtual ~Flow() = default;

    std::generator<Task<T>> consume() {
        return createChannel().consume();
    }

  protected:
    virtual TChannel &createChannel() = 0;
};
}