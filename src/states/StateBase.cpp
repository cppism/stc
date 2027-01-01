module cppism.stc;

namespace cppism::stc::states {
StateBase::StateBase(std::shared_ptr<ScopeContext> scopeContext) :
    scopeContext(std::move(scopeContext)),
    exception(nullptr),
    continuation(std::noop_coroutine()),
    isCompleted(false) {
}

StateBase::StateBase(const StateBase &other) = default;

StateBase::StateBase(StateBase &&other) noexcept = default;

StateBase &StateBase::operator=(const StateBase &other) = default;

StateBase &StateBase::operator=(StateBase &&other) noexcept = default;

StateBase::~StateBase() noexcept = default;

bool StateBase::isReady() const {
    return exception != nullptr;
}
}