module cppism.stc;

namespace cppism::stc::units {
Unit::Unit() = default;

Unit::Unit(const Unit &other) = default;

Unit::Unit(Unit &&other) noexcept = default;

Unit &Unit::operator=(const Unit &other) = default;

Unit &Unit::operator=(Unit &&other) noexcept = default;

Unit::~Unit() noexcept = default;
}