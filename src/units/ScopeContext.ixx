export module cppism.stc:units.ScopeContext;
import :units.Unit;

namespace cppism::stc::units {
struct ScopeContext {
  private:
    static inline thread_local std::shared_ptr<ScopeContext> instance = nullptr;

  public:
    std::vector<std::shared_ptr<Unit>> units;

    ScopeContext();

    static std::shared_ptr<ScopeContext> getTlInstance();

    static void setTlInstance(std::shared_ptr<ScopeContext> value);
};
}