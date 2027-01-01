export module cppism.stc:states.State;
import :states.StateBase;

namespace cppism::stc::states {
template <typename TResult = void>
struct State : public StateBase {
    std::optional<TResult> result;

    explicit State(std::shared_ptr<ScopeContext> scopeContext) :
        StateBase(std::move(scopeContext)),
        result(std::nullopt) {
    }

    [[nodiscard]]
    bool isReady() const override {
        return StateBase::isReady() || result.has_value();
    }
};
}