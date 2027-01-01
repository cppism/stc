module cppism.stc;

namespace cppism::stc {
using units::Unit;

Scope::Scope() :
    Scope({}) {
}

Scope::Scope(const std::initializer_list<std::shared_ptr<UnitEngine>> units) :
    _units(units),
    _context(std::make_shared<ScopeContext>()),
    _tasks(),
    _isActive(true) {
    _context->units.reserve(_units.size());
    std::ranges::transform(
        _units,
        std::back_inserter(_context->units),
        [](const std::shared_ptr<UnitEngine> &engine) -> std::shared_ptr<Unit> {
            return std::dynamic_pointer_cast<Unit>(engine);
        }
    );
}

Scope::Scope(const Scope &other) = default;

Scope::Scope(Scope &&other) noexcept = default;

Scope &Scope::operator=(const Scope &other) = default;

Scope &Scope::operator=(Scope &&other) noexcept = default;

Scope::~Scope() noexcept = default;

bool Scope::tick() {
    bool inProgress(false);
    for (const std::shared_ptr<UnitEngine> &unit : _units)
        inProgress = unit->tick() || inProgress;
    std::erase_if(_tasks, [](const Task<> &task) -> bool {
        return task.isCompleted();
    });
    inProgress |= !_tasks.empty();
    return inProgress;
}

void Scope::wait() {
    bool inProgress(true);
    while (!_tasks.empty() || inProgress)
        inProgress = tick();
}

void Scope::close() {
    if (_isActive) {
        _isActive = false;
        for (const std::shared_ptr<UnitEngine> &unit : _units)
            unit->close();
    }
}

Task<> Scope::launch(
    const std::shared_ptr<ScopeContext> /*context*/,
    std::move_only_function<Task<>()> function
) {
    try {
        co_await function();
    } catch (const CancellationException &) { // NOLINT(*-empty-catch)
    } catch (...) {
        close();
    }
}
}