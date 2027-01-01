export module cppism.stc:promises.Promise.Void;
import :promises.Promise;
import :states.State.Void;

template <template <typename> typename TTask>
class cppism::stc::promises::Promise<void, TTask> : public PromiseBase {
    std::shared_ptr<State<>> _state;

    template <typename... Args>
    explicit Promise(
        std::shared_ptr<State<>> state,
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
        Promise(std::make_shared<State<>>(context), std::forward<Args>(args)...) {
        ScopeContext::setTlInstance(context);
    }

    template <typename TReceiver, typename... Args>
    explicit Promise(
        const TReceiver & /*receiver*/,
        std::shared_ptr<ScopeContext> context,
        Args &&...args
    ) :
        Promise(context, std::forward<Args>(args)...) {
    }

    Promise() :
        Promise(std::make_shared<State<>>(ScopeContext::getTlInstance())) {
    }

    [[nodiscard]]
    TTask<void> get_return_object() const {
        return TTask<void>(_state);
    }

    void return_void() {
        _state->hasReturns = true;
    }
};