export module cppism.stc:states.State.Void;
import :states.State;

template <>
struct cppism::stc::states::State<void> : public StateBase {
    bool hasReturns;

    explicit State(std::shared_ptr<ScopeContext> scopeContext) :
        StateBase(std::move(scopeContext)),
        hasReturns(false) {
    }

    [[nodiscard]]
    bool isReady() const override {
        return StateBase::isReady() || hasReturns;
    }
};