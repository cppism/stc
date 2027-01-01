export module cppism.stc:units.Unit;

import std;

namespace cppism::stc::units {
export class Unit {
  public:
    Unit();

    Unit(const Unit &other);

    Unit(Unit &&other) noexcept;

    Unit &operator=(const Unit &other);

    Unit &operator=(Unit &&other) noexcept;

    virtual ~Unit() noexcept;
};
}