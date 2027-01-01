export module cppism.stc:TaskBase;
import :states.StateBase;

namespace cppism::stc {
using states::StateBase;

class TaskBase {
    std::shared_ptr<StateBase> _state;

  public:
    explicit TaskBase(std::shared_ptr<StateBase> state);

    [[nodiscard]]
    bool isCompleted() const;
};
}