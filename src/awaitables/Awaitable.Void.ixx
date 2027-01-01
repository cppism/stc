export module cppism.stc:awaitables.Awaitable.Void;
import :awaitables.Awaitable;
import :states.State.Void;

template <>
class cppism::stc::awaitables::Awaitable<void> : public AwaitableBase {
    std::shared_ptr<State<>> _state;

  public:
    explicit Awaitable(std::shared_ptr<State<>> state) :
        AwaitableBase(state),
        _state(std::move(state)) {
    }

    void await_resume() const {
        onResume();
    }
};