module cppism.stc;

namespace cppism::stc::units {
UnitEngine::UnitEngine() :
    _isActive(true) {
}

UnitEngine::UnitEngine(const UnitEngine &other) = default;

UnitEngine::UnitEngine(UnitEngine &&other) noexcept = default;

UnitEngine &UnitEngine::operator=(const UnitEngine &other) = default;

UnitEngine &UnitEngine::operator=(UnitEngine &&other) noexcept = default;

UnitEngine::~UnitEngine() noexcept = default;

bool UnitEngine::isActive() const {
    return _isActive;
}

void UnitEngine::ensureActive() const {
    if (!_isActive)
        throw CancellationException();
}

void UnitEngine::close() {
    _isActive = false;
}
}