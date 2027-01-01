export module cppism.stc.test:TickCountUnit;

import std;
import cppism.stc;

namespace cppism::stc {
using stc::Task;
using units::Unit;

namespace test {
class TickCountUnit : public Unit {
  public:
    [[nodiscard]]
    virtual Task<std::uint8_t> getNext() = 0;
};
}
}