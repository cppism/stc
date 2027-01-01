export module cppism.stc:promises.Promise;
import :promises.PromiseBase;
import :states.State;

namespace cppism::stc {
using states::State;

namespace promises {
template <typename T, template <typename> typename TTask>
class Promise : public PromiseBase {
    std::shared_ptr<State<T>> _state;

    template <typename... Args>
    explicit Promise(
        std::shared_ptr<State<T>> state,
        Args &&.../*unused*/
    ) :
        PromiseBase(state),
        _state(std::move(state)) {
    }

  public:
    template <typename... Args>
    explicit Promise(
        std::shared_ptr<ScopeContext> context,
        Args &&...args
    ) :
        Promise(std::make_shared<State<T>>(context), std::forward<Args>(args)...) {
        ScopeContext::setTlInstance(context);
    }

    template <typename TReceiver, typename... Args>
    Promise(
        const TReceiver & /*receiver*/,
        std::shared_ptr<ScopeContext> context,
        Args &&...args
    ) :
        Promise(context, std::forward<Args>(args)...) {
    }

    Promise() :
        Promise(std::make_shared<State<T>>(ScopeContext::getTlInstance())) {
    }

    [[nodiscard]]
    TTask<T> get_return_object() {
        return TTask<T>(_state);
    }

    void return_value(T value) {
        _state->result.emplace(std::move(value));
    }
};
}
}