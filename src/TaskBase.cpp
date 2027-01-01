module cppism.stc;

namespace cppism::stc {
TaskBase::TaskBase(std::shared_ptr<StateBase> state) :
    _state(std::move(state)) {
}

bool TaskBase::isCompleted() const {
    return _state->isCompleted;
}
}